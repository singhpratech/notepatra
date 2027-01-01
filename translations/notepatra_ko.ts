<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="ko" sourcelanguage="en">
<context>
    <name>AIPanel</name>
    <message>
        <location filename="../src/aipanel.cpp" line="+404"/>
        <source>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ Copy code&lt;/a&gt;&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;float:right;&apos;&gt;&lt;a href=&apos;copy-code://message/%1/block/%2&apos; style=&apos;color:#4EC9B0;font-size:10px;font-weight:600;text-decoration:none;padding:2px 8px;border-radius:8px;background:rgba(78,201,176,0.15);&apos;&gt;⧉ 코드 복사&lt;/a&gt;&lt;/div&gt;</translation>
    </message>
    <message>
        <location line="+330"/>
        <source>Expand the AI panel to take the full window. Click again to restore. (F11)</source>
        <translation>AI 패널을 창 전체로 확장합니다. 다시 클릭하면 복원됩니다. (F11)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Close the AI dock (session stays — press Reset to clear chat)</source>
        <translation>AI 도크 닫기 (세션은 유지됨 — 채팅을 지우려면 초기화를 누르세요)</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Local Ollama daemon · 11434</source>
        <translation>로컬 Ollama 데몬 · 11434</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hosted Ollama models · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</source>
        <translation>호스팅된 Ollama 모델 · gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Self-hosted GGUF · llama-server on 8080</source>
        <translation>자체 호스팅 GGUF · 8080의 llama-server</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>367 models routed across providers · paste OpenRouter key in Settings</source>
        <translation>여러 공급자에 걸친 367개 모델 · 설정에 OpenRouter 키를 붙여넣으세요</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>OpenAI direct · GPT-4o / GPT-5 / o-series</source>
        <translation>OpenAI 직접 연결 · GPT-4o / GPT-5 / o 시리즈</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI · enterprise Azure resource + deployment</source>
        <translation>Azure OpenAI · 엔터프라이즈 Azure 리소스 + 배포</translation>
    </message>
    <message>
        <location line="+129"/>
        <source>⚠ No %1 API key saved. Click &lt;b&gt;⚙ Settings&lt;/b&gt; next to the model dropdown to add one — both OpenRouter and OpenAI keys can be saved side by side.</source>
        <extracomment>%1 = AI provider name (OpenRouter, OpenAI, ...)</extracomment>
        <translation>⚠ 저장된 %1 API 키가 없습니다. 모델 드롭다운 옆의 &lt;b&gt;⚙ 설정&lt;/b&gt;을 클릭하여 추가하세요. OpenRouter 키와 OpenAI 키를 함께 저장할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>✓ %1 connected · key %2 · click &lt;b&gt;⚙&lt;/b&gt; to change or remove</source>
        <extracomment>%1 = AI provider name, %2 = masked API key</extracomment>
        <translation>✓ %1 연결됨 · 키 %2 · 변경하거나 제거하려면 &lt;b&gt;⚙&lt;/b&gt;을 클릭하세요</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>type to search (e.g. claude · xai · gpt · gemini)</source>
        <translation>입력하여 검색 (예: claude · xai · gpt · gemini)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Refresh model list from the selected backend</source>
        <translation>선택한 백엔드에서 모델 목록 새로 고침</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>⚙ Settings</source>
        <translation>⚙ 설정</translation>
    </message>
    <message>
        <source>AI Settings — manage OpenRouter / OpenAI keys</source>
        <translation type="vanished">AI 설정 — OpenRouter / OpenAI 키 관리</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Reset</source>
        <translation>초기화</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Reset the AI Assistant session</source>
        <translation>AI 어시스턴트 세션 초기화</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Chat</source>
        <comment>AI mode</comment>
        <translation>채팅</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>General chat assistant — explain code, brainstorm, ask anything. Default mode. No agentic file edits, no DB tools.</source>
        <translation>일반 채팅 어시스턴트 — 코드 설명, 아이디어 구상, 무엇이든 질문하세요. 기본 모드입니다. 에이전트 방식의 파일 편집이나 DB 도구는 사용하지 않습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Coding</source>
        <comment>AI mode</comment>
        <translation>코딩</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coding Agent — full agentic mode: read/write files, search workspace, apply diffs, run shell commands. Returns code, applies changes.</source>
        <translation>코딩 에이전트 — 완전한 에이전트 모드: 파일 읽기/쓰기, 작업 영역 검색, diff 적용, 셸 명령 실행. 코드를 반환하고 변경 사항을 적용합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data</source>
        <comment>AI mode</comment>
        <translation>데이터</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data Analyst — query CSVs and saved DB connections, generate charts inline. Best with capable models (banner appears if a smaller model is loaded).</source>
        <translation>데이터 분석가 — CSV와 저장된 DB 연결을 쿼리하고 차트를 인라인으로 생성합니다. 성능이 좋은 모델에서 가장 잘 동작합니다(작은 모델을 불러오면 배너가 표시됨).</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Think</source>
        <comment>checkbox: show the model&apos;s reasoning</comment>
        <translation>생각</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+91"/>
        <source>Show the model&apos;s reasoning blocks (Qwen3, DeepSeek-R1). Off = faster, cleaner answers. On = see how the model thinks.</source>
        <translation>모델의 추론 블록을 표시합니다(Qwen3, DeepSeek-R1). 끄기 = 더 빠르고 깔끔한 답변. 켜기 = 모델이 생각하는 과정을 볼 수 있음.</translation>
    </message>
    <message>
        <location line="-82"/>
        <location line="+12"/>
        <source>Auto-attach open file</source>
        <translation>열린 파일 자동 첨부</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>Auto-attaching open file</source>
        <translation>열린 파일 자동 첨부 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ON — the AI can see your currently-open file (path, language, and content) and any other open editor tabs. Click to revoke.</source>
        <translation>켜짐 — AI가 현재 열린 파일(경로, 언어, 내용)과 다른 열린 편집기 탭을 볼 수 있습니다. 클릭하면 해제됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OFF — your open file is not attached to your messages, and the AI is not told which file is open. With a workspace folder open and a model that supports tools, it can still read files in that folder with its read tools when it needs to. Click to attach the open file automatically.</source>
        <translation>꺼짐 — 열린 파일이 메시지에 첨부되지 않으며, AI에게 어떤 파일이 열려 있는지 알리지 않습니다. 작업 영역 폴더가 열려 있고 모델이 도구를 지원하면 필요할 때 읽기 도구로 해당 폴더의 파일을 읽을 수 있습니다. 클릭하면 열린 파일을 자동으로 첨부합니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Open file is now attached to AI messages</source>
        <translation>이제 열린 파일이 AI 메시지에 첨부됩니다</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file is no longer attached to AI messages</source>
        <translation>이제 열린 파일이 AI 메시지에 첨부되지 않습니다</translation>
    </message>
    <message>
        <location line="+41"/>
        <location line="+8337"/>
        <source>Coding Mode · e.g. Refactor this function / Add types / Translate to TypeScript</source>
        <translation>코딩 모드 · 예: 이 함수 리팩터링 / 타입 추가 / TypeScript로 변환</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Data Mode · e.g. summarize this CSV / show top 10 customers / chart revenue by month</source>
        <translation>데이터 모드 · 예: 이 CSV 요약 / 상위 10개 고객 표시 / 월별 매출 차트</translation>
    </message>
    <message>
        <location line="-8336"/>
        <location line="+8337"/>
        <source>Type a message and press Enter to send…</source>
        <translation>메시지를 입력하고 Enter 키를 눌러 보내세요…</translation>
    </message>
    <message>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with the [Apply] button paste. Switch to Chat or Data to use thinking mode.</source>
        <translation type="vanished">코딩 모드에서는 사용할 수 없습니다 — 코딩 모드는 코드만 출력하므로 추론 블록이 [적용] 버튼의 붙여넣기를 방해합니다. 생각 모드를 사용하려면 채팅 또는 데이터로 전환하세요.</translation>
    </message>
    <message>
        <location line="-8054"/>
        <source>Manage Connections…</source>
        <translation>연결 관리…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Add, edit, and test database connections for the query_sql tool. SQLite ships built-in; install Qt SQL plugins for Postgres/MySQL/SQL Server.</source>
        <translation>query_sql 도구에서 사용할 데이터베이스 연결을 추가, 편집, 테스트합니다. SQLite는 기본 제공되며, Postgres/MySQL/SQL Server는 Qt SQL 플러그인을 설치하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Browse Schemas…</source>
        <translation>스키마 찾아보기…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Lazy-load tables/columns from any saved DB connection. Right-click a table to pin its schema for the next AI question.</source>
        <translation>저장된 DB 연결에서 테이블/열을 필요할 때 불러옵니다. 테이블을 마우스 오른쪽 버튼으로 클릭하면 다음 AI 질문에 사용할 스키마를 고정합니다.</translation>
    </message>
    <message>
        <location line="+160"/>
        <location line="+128"/>
        <source>▸ Quick actions</source>
        <translation>▸ 빠른 작업</translation>
    </message>
    <message>
        <location line="-119"/>
        <source>Show/hide the 8 one-click prompt buttons (Explain · Find Bugs · Refactor · …) and the Insert / Replace / Copy apply row.</source>
        <translation>원클릭 프롬프트 버튼 8개(설명 · 버그 찾기 · 리팩터링 · …)와 삽입 / 바꾸기 / 복사 적용 행을 표시하거나 숨깁니다.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Explain</source>
        <translation>설명</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find Bugs</source>
        <translation>버그 찾기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refactor</source>
        <translation>리팩터링</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write Tests</source>
        <translation>테스트 작성</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add Comments</source>
        <translation>주석 추가</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Generate Docs</source>
        <translation>문서 생성</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optimize</source>
        <translation>최적화</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Translate</source>
        <comment>quick action: translate code to another language</comment>
        <translation>변환</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Fix JSON</source>
        <translation>JSON 수정</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix HTML</source>
        <translation>HTML 수정</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fix SQL</source>
        <translation>SQL 수정</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Strict minimal-change fix for the selection (or current file). Won&apos;t add fields, won&apos;t reformat, won&apos;t restructure.</source>
        <translation>선택 영역(또는 현재 파일)을 최소한으로만 엄격하게 수정합니다. 필드를 추가하거나 서식을 바꾸거나 구조를 변경하지 않습니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Tip: For larger or repeated fixes, open Tools → JSON Tools (or HTML / SQL) — dedicated panel with side-by-side diff, regex-first repair, AI fallback.</source>
        <translation>팁: 더 크거나 반복되는 수정은 도구 → JSON 도구(또는 HTML / SQL)를 여세요 — 나란히 보는 diff, 정규식 우선 복구, AI 대체 기능이 있는 전용 패널입니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Insert at Cursor</source>
        <translation>커서 위치에 삽입</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace Selection</source>
        <translation>선택 영역 바꾸기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>복사</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>▾ Quick actions</source>
        <translation>▾ 빠른 작업</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Context:</source>
        <translation>컨텍스트:</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1526"/>
        <source>none sent</source>
        <translation>보낸 내용 없음</translation>
    </message>
    <message>
        <location line="-1501"/>
        <source>Attach image, PDF, DOCX, PPTX, code, or any text file as context</source>
        <translation>이미지, PDF, DOCX, PPTX, 코드 또는 모든 텍스트 파일을 컨텍스트로 첨부</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Attach file</source>
        <translation>파일 첨부</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Speech to text</source>
        <translation>음성 인식</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Ask anything about your code, or paste a snippet…</source>
        <translation>코드에 대해 무엇이든 질문하거나 코드 조각을 붙여넣으세요…</translation>
    </message>
    <message>
        <location line="+138"/>
        <source>Send</source>
        <translation>보내기</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+8476"/>
        <source>Stop</source>
        <translation>중지</translation>
    </message>
    <message>
        <location line="-8410"/>
        <source>Ask</source>
        <comment>AI segment: read-only</comment>
        <translation>질문</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ask — read-only. The AI can read workspace files on demand but never writes to disk. Picks how the CURRENT conversation behaves; the Chat / Coding / Data buttons above pick the AI INTENT.</source>
        <translation>질문 — 읽기 전용. AI는 필요할 때 작업 영역 파일을 읽을 수 있지만 디스크에 쓰지 않습니다. 현재 대화의 동작 방식을 선택합니다. 위의 채팅 / 코딩 / 데이터 버튼은 AI의 용도를 선택합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compose</source>
        <comment>AI segment: review edits</comment>
        <translation>작성</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compose — tools enabled but write_file / apply_diff are forced to dry_run. Proposed edits land in the Edit Plan list (inline below the chat) for you to review + Apply.</source>
        <translation>작성 — 도구가 활성화되지만 write_file / apply_diff는 강제로 dry_run이 됩니다. 제안된 편집은 편집 계획 목록(채팅 아래 인라인)에 들어가며, 검토한 후 적용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Agent</source>
        <comment>AI segment: autonomous</comment>
        <translation>에이전트</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Agent — the model runs tools in a loop. Reads run on their own; each write shows an Approve card before it touches disk.</source>
        <translation>에이전트 — 모델이 루프로 도구를 실행합니다. 읽기는 자동으로 실행되고, 각 쓰기는 디스크에 반영되기 전에 승인 카드를 표시합니다.</translation>
    </message>
    <message>
        <location line="+204"/>
        <location line="+2850"/>
        <source>AI request failed.</source>
        <translation>AI 요청에 실패했습니다.</translation>
    </message>
    <message>
        <location line="-2816"/>
        <source>● Loaded: %1</source>
        <extracomment>%1 = model name currently loaded in llama-server</extracomment>
        <translation>● 불러옴: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>— llama-server installed but not running · pick a GGUF below —</source>
        <translation>— llama-server가 설치되었지만 실행 중이 아님 · 아래에서 GGUF를 선택하세요 —</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>— llama.cpp not installed · pick one to download a GGUF —</source>
        <translation>— llama.cpp가 설치되지 않음 · GGUF를 다운로드하려면 하나를 선택하세요 —</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Tiny code model — fast on CPU. ~1 GB. Great default.</source>
        <translation>작은 코드 모델 — CPU에서 빠름. 약 1 GB. 기본값으로 추천.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Best small-model coding choice. ~4.7 GB.</source>
        <translation>작은 모델 중 코딩에 가장 좋은 선택. 약 4.7 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Excellent code model — needs 16 GB+ RAM. ~8.4 GB.</source>
        <translation>뛰어난 코드 모델 — 16 GB 이상의 RAM 필요. 약 8.4 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>General-purpose chat model from Alibaba.</source>
        <translation>Alibaba의 범용 채팅 모델.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Small, fast Meta model. ~2 GB. Good for short chats.</source>
        <translation>작고 빠른 Meta 모델. 약 2 GB. 짧은 채팅에 적합.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Capable mid-size Meta model. ~4.9 GB.</source>
        <translation>성능 좋은 중간 크기 Meta 모델. 약 4.9 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Microsoft&apos;s smart compact model. ~9 GB.</source>
        <translation>Microsoft의 똑똑한 소형 모델. 약 9 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s smallest Gemma — great on weak hardware. ~1.6 GB.</source>
        <translation>Google의 가장 작은 Gemma — 저사양 하드웨어에 적합. 약 1.6 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Google&apos;s mid-size Gemma. ~5.8 GB.</source>
        <translation>Google의 중간 크기 Gemma. 약 5.8 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Mistral&apos;s classic 7B chat model. ~4.4 GB.</source>
        <translation>Mistral의 클래식 7B 채팅 모델. 약 4.4 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>MoE coding model — only 2.4B active params. ~10 GB.</source>
        <translation>MoE 코딩 모델 — 활성 매개변수 2.4B뿐. 약 10 GB.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact code completion model. ~2 GB.</source>
        <translation>소형 코드 완성 모델. 약 2 GB.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>%1 · %2 · %3 GB / RAM
%4

GGUF URL: %5</source>
        <extracomment>%1 = model, %2 = parameter count, %3 = RAM range, %4 = description, %5 = download URL</extracomment>
        <translation>%1 · %2 · RAM %3 GB
%4

GGUF URL: %5</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>llama.cpp · loaded %1 · plus %2 catalog options below</source>
        <translation>llama.cpp · %1 불러옴 · 아래에 카탈로그 옵션 %2개 추가</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>llama-server is installed but not running. Pick a GGUF below and run `llama-server -m &lt;file&gt;`, then click ↻.</source>
        <translation>llama-server가 설치되었지만 실행 중이 아닙니다. 아래에서 GGUF를 선택하고 `llama-server -m &lt;file&gt;`을 실행한 다음 ↻을 클릭하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>llama.cpp not installed. Install it (brew install llama.cpp · or build from github.com/ggml-org/llama.cpp), pick a GGUF below, and run `llama-server -m &lt;file&gt;`.</source>
        <translation>llama.cpp가 설치되지 않았습니다. 설치한 후(brew install llama.cpp · 또는 github.com/ggml-org/llama.cpp에서 빌드), 아래에서 GGUF를 선택하고 `llama-server -m &lt;file&gt;`을 실행하세요.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>(loading OpenRouter catalog…)</source>
        <extracomment>AI panel model box while the OpenRouter model list loads.</extracomment>
        <translation>(OpenRouter 카탈로그 불러오는 중…)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(loading OpenAI catalog…)</source>
        <translation>(OpenAI 카탈로그 불러오는 중…)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>(no models installed)</source>
        <extracomment>AI panel model box: Ollama runs but has no models.</extracomment>
        <translation>(설치된 모델 없음)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ollama running but no models. Pull a small one: ollama pull qwen2.5-coder:3b</source>
        <translation>Ollama가 실행 중이지만 모델이 없습니다. 작은 모델을 받으세요: ollama pull qwen2.5-coder:3b</translation>
    </message>
    <message numerus="yes">
        <location line="+29"/>
        <source>Ollama: %n model(s) detected · using %1</source>
        <extracomment>%n = number of models, %1 = selected model</extracomment>
        <translation>
            <numerusform>Ollama: 모델 %n개 감지됨 · %1 사용 중</numerusform>
        </translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Showing cached %1 catalog (%2 models, %3 h old). Click ↻ to refresh from %4 API.</source>
        <extracomment>%1 = provider, %2 = model count, %3 = age in hours, %4 = API host</extracomment>
        <translation>캐시된 %1 카탈로그를 표시합니다(모델 %2개, %3시간 전). %4 API에서 새로 고치려면 ↻을 클릭하세요.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>OpenRouter API unreachable — paste API key + click ↻, or type a custom model id (e.g. anthropic/claude-3.5-sonnet)</source>
        <translation>OpenRouter API에 연결할 수 없습니다 — API 키를 붙여넣고 ↻을 클릭하거나, 사용자 지정 모델 ID를 입력하세요(예: anthropic/claude-3.5-sonnet)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>OpenAI API unreachable — paste API key + click ↻, or type a custom model id (e.g. gpt-4o)</source>
        <translation>OpenAI API에 연결할 수 없습니다 — API 키를 붙여넣고 ↻을 클릭하거나, 사용자 지정 모델 ID를 입력하세요(예: gpt-4o)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>llama.cpp not running — pick a model below and run `llama-server -m &lt;file&gt;`</source>
        <translation>llama.cpp가 실행 중이 아닙니다 — 아래에서 모델을 선택하고 `llama-server -m &lt;file&gt;`을 실행하세요</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>(Ollama offline)</source>
        <extracomment>AI panel model box: the Ollama server does not answer.</extracomment>
        <translation>(Ollama 오프라인)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Run `ollama serve` (or start the Ollama app); then click ↻ to refresh</source>
        <translation>`ollama serve`를 실행(또는 Ollama 앱 시작)한 다음 ↻을 클릭하여 새로 고치세요</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>AI client not ready</source>
        <translation>AI 클라이언트가 준비되지 않았습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Detecting Ollama models...</source>
        <translation>Ollama 모델 감지 중...</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>could not open file</source>
        <translation>파일을 열 수 없습니다</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>image format not recognised by Qt</source>
        <translation>Qt가 인식하지 못하는 이미지 형식입니다</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>file is %1 KB — truncated to 100 KB</source>
        <translation>파일이 %1 KB입니다 — 100 KB로 잘렸습니다</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>pdftotext not installed (apt install poppler-utils)</source>
        <translation>pdftotext가 설치되지 않았습니다(apt install poppler-utils)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PDF text extraction returned empty (scanned PDF?)</source>
        <translation>PDF 텍스트 추출 결과가 비어 있습니다(스캔한 PDF인가요?)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>unzip not installed (apt install unzip)</source>
        <translation>unzip이 설치되지 않았습니다(apt install unzip)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>could not extract %1 from %2</source>
        <translation>%2에서 %1을(를) 추출할 수 없습니다</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>unsupported file kind: %1</source>
        <translation>지원하지 않는 파일 종류: %1</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Attachment removed</source>
        <translation>첨부 파일을 제거했습니다</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Speech-to-text is still transcribing the last recording</source>
        <translation>음성 인식이 아직 마지막 녹음을 텍스트로 변환하는 중입니다</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stopping microphone capture…</source>
        <translation>마이크 캡처를 중지하는 중…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>STT unavailable: arecord not installed on this system</source>
        <translation>STT 사용 불가: 이 시스템에 arecord가 설치되지 않았습니다</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+57"/>
        <source>STT unavailable: install local whisper CLI first</source>
        <translation>STT 사용 불가: 먼저 로컬 whisper CLI를 설치하세요</translation>
    </message>
    <message>
        <location line="-51"/>
        <source>STT unavailable: no writable temp directory</source>
        <translation>STT 사용 불가: 쓰기 가능한 임시 디렉터리가 없습니다</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>STT unavailable: could not start microphone recorder</source>
        <translation>STT 사용 불가: 마이크 녹음기를 시작할 수 없습니다</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Recording… click Stop to transcribe with local whisper</source>
        <translation>녹음 중… 로컬 whisper로 텍스트 변환하려면 중지를 클릭하세요</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>STT recording failed or was too short</source>
        <translation>STT 녹음이 실패했거나 너무 짧습니다</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Transcribing speech locally…</source>
        <translation>음성을 로컬에서 텍스트로 변환하는 중…</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>STT unavailable: could not start whisper CLI</source>
        <translation>STT 사용 불가: whisper CLI를 시작할 수 없습니다</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>STT transcription failed — whisper CLI did not return a transcript</source>
        <translation>STT 변환 실패 — whisper CLI가 변환 결과를 반환하지 않았습니다</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>STT transcription returned empty text</source>
        <translation>STT 변환 결과가 비어 있습니다</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>✓ Speech transcribed into the AI prompt box</source>
        <translation>✓ 음성을 AI 프롬프트 상자에 텍스트로 입력했습니다</translation>
    </message>
    <message>
        <location line="+96"/>
        <source>AI reads files on demand  ▸</source>
        <translation>AI가 필요할 때 파일을 읽음  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>In Coding mode the AI reads your workspace files as it needs them (read_file / search tools). Click to see what, if anything, is prepended to this message.</source>
        <translation>코딩 모드에서 AI는 필요할 때 작업 영역 파일을 읽습니다(read_file / 검색 도구). 이 메시지 앞에 무엇이 추가되는지(있는 경우) 보려면 클릭하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>workspace only  ▸</source>
        <translation>작업 영역만  ▸</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only the workspace location is shared; no file contents are prepended to this message.</source>
        <translation>작업 영역 위치만 공유되며, 이 메시지 앞에 파일 내용이 추가되지 않습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No workspace is open, so no codebase context is attached to this message.</source>
        <translation>열린 작업 영역이 없으므로 이 메시지에 코드베이스 컨텍스트가 첨부되지 않습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>this file</source>
        <translation>이 파일</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n tab(s)</source>
        <translation>
            <numerusform>탭 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>파일 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>workspace</source>
        <translation>작업 영역</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n redacted</source>
        <translation>
            <numerusform>%n개 가려짐</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click to see exactly what&apos;s sent to the model (and exclude parts).</source>
        <translation>모델에 정확히 무엇이 전송되는지 보려면 클릭하세요(일부 제외 가능).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Context sent to the model</source>
        <translation>모델에 보내는 컨텍스트</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Current file</source>
        <translation>현재 파일</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Other open tabs</source>
        <translation>다른 열린 탭</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Workspace file tree</source>
        <translation>작업 영역 파일 트리</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include:</source>
        <translation>포함:</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>No fixed context block is prepended to this message. In Coding mode the AI reads your workspace files on demand via the read_file / search tools (the Include toggles below apply when a block IS prepended, e.g. for Explain / Refactor actions).</source>
        <translation>이 메시지 앞에 고정 컨텍스트 블록이 추가되지 않습니다. 코딩 모드에서 AI는 read_file / 검색 도구로 필요할 때 작업 영역 파일을 읽습니다(아래 포함 토글은 설명 / 리팩터링 작업처럼 블록이 추가될 때 적용됩니다).</translation>
    </message>
    <message>
        <source>Nothing is prepended — the privacy gate is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation type="vanished">추가되는 내용이 없습니다 — 개인 정보 보호 게이트가 꺼져 있거나 이 메시지는 작업 영역 컨텍스트를 사용하지 않습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>~%1 KB · ~%2 tokens%3 prepended to your message.</source>
        <translation>메시지 앞에 추가됨: ~%1 KB · ~%2 토큰%3</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source> · %n credential(s) redacted</source>
        <translation>
            <numerusform> · 자격 증명 %n개 가려짐</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(no context attached)</source>
        <translation>(첨부된 컨텍스트 없음)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+277"/>
        <source>AI panel not ready — try again in a moment</source>
        <translation>AI 패널이 준비되지 않았습니다 — 잠시 후 다시 시도하세요</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>No Ollama model selected</source>
        <translation>선택된 Ollama 모델이 없습니다</translation>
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
        <translation>선택된 Ollama 모델이 없습니다.

1. Ollama 설치: https://ollama.com
2. 시작: ollama serve
3. 모델 받기. CPU 전용 / 16 GB RAM 노트북에서는 작은
   모델이 빠르고 스왑이 발생하지 않습니다. 하나를 선택하세요:

     ollama pull qwen2.5-coder:3b   (~2 GB, 코드에 최적)
     ollama pull qwen2.5:3b         (~2 GB, 범용)
     ollama pull gemma2:2b          (~1.6 GB, 가장 작음)
     ollama pull gemma3:4b          (~3 GB, 최신)
     ollama pull llama3.2:3b        (~2 GB, Meta)

4. 위의 새로 고침 버튼을 클릭하세요</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Coding Mode needs an open folder so I can read/edit your files. Open one via File → Open Folder as Workspace... (or drag a folder onto the window), then ask again. If you just want to chat about code in general (no file ops), switch to Chat mode.</source>
        <translation>코딩 모드에서 파일을 읽고 편집하려면 열린 폴더가 필요합니다. 파일 → 폴더를 작업 영역으로 열기...로 폴더를 연 다음(또는 폴더를 창으로 끌어 놓은 다음) 다시 질문하세요. 파일 작업 없이 코드에 대해 대화만 하려면 채팅 모드로 전환하세요.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Data Mode needs something to analyse. Open or attach a CSV / TSV file (paperclip button next to the input), or click Manage Connections… in the Data row above to add a database connection, then ask again.</source>
        <translation>데이터 모드에는 분석할 대상이 필요합니다. CSV / TSV 파일을 열거나 첨부하거나(입력란 옆 클립 버튼), 위의 데이터 행에서 연결 관리…를 클릭하여 데이터베이스 연결을 추가한 다음 다시 질문하세요.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Select the code you want this action to work on, then try again. The AI can&apos;t see the rest of your file unless you switch to Coding mode and turn on Auto-attach open file.</source>
        <translation>이 작업을 적용할 코드를 선택한 다음 다시 시도하세요. 코딩 모드로 전환하고 열린 파일 자동 첨부를 켜지 않으면 AI는 파일의 나머지 부분을 볼 수 없습니다.</translation>
    </message>
    <message>
        <location line="+267"/>
        <source>Explain this code:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Explain quick action; the code follows.</extracomment>
        <translation>다음 코드를 설명해 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find bugs in:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Find Bugs quick action; the code follows.</extracomment>
        <translation>다음 코드에서 버그를 찾아 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refactor:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Refactor quick action; the code follows.</extracomment>
        <translation>다음 코드를 리팩터링해 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write unit tests for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Write Tests quick action; the code follows.</extracomment>
        <translation>다음 코드의 단위 테스트를 작성해 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Add comments to:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Add Comments quick action; the code follows.</extracomment>
        <translation>다음 코드에 주석을 추가해 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Generate docs for:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Generate Docs quick action; the code follows.</extracomment>
        <translation>다음 코드의 문서를 생성해 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Optimize:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Optimize quick action; the code follows.</extracomment>
        <translation>다음 코드를 최적화해 주세요:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Translate Python ↔ JavaScript:</source>
        <extracomment>AI chat: the user&apos;s bubble for the Translate quick action; the code follows.</extracomment>
        <translation>Python ↔ JavaScript로 변환해 주세요:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Fix %1 (minimal change):</source>
        <extracomment>AI chat: the user&apos;s bubble for Fix JSON / HTML / SQL; %1 = JSON, HTML or SQL; the code follows.</extracomment>
        <translation>다음 %1을(를) 수정해 주세요(최소한으로 변경):</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>✗ attachment error: %1</source>
        <translation>✗ 첨부 오류: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+49"/>
        <source>⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets</source>
        <translation>
            <numerusform>⚠ 보내는 프롬프트에서 자격 증명 %n개를 가렸습니다 — 실제 비밀 정보는 교체하세요</numerusform>
        </translation>
    </message>
    <message>
        <location line="+356"/>
        <source>AI Assistant session reset (active mode only)</source>
        <translation>AI 어시스턴트 세션을 초기화했습니다(현재 모드만)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Stop recording and transcribe the captured speech locally</source>
        <translation>녹음을 중지하고 캡처한 음성을 로컬에서 텍스트로 변환</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Record speech and transcribe it locally with whisper CLI</source>
        <translation>음성을 녹음하고 whisper CLI로 로컬에서 텍스트로 변환</translation>
    </message>
    <message>
        <location line="+79"/>
        <location line="+83"/>
        <source>⧉ copy</source>
        <translation>⧉ 복사</translation>
    </message>
    <message>
        <location line="-80"/>
        <source>Copy this message to the clipboard</source>
        <translation>이 메시지를 클립보드에 복사</translation>
    </message>
    <message>
        <location line="+61"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 tok/s · %3 s</source>
        <translation>⏱ %1 토큰 · %2 토큰/초 · %3초</translation>
    </message>
    <message>
        <location line="-1246"/>
        <location line="+1251"/>
        <source>⏱ %1 tok · %2 s</source>
        <translation>⏱ %1 토큰 · %2초</translation>
    </message>
    <message>
        <location line="-1247"/>
        <source>⏱ %1 s</source>
        <translation>⏱ %1초</translation>
    </message>
    <message>
        <location line="+137"/>
        <source>⚠ Chart spec error: %1</source>
        <translation>⚠ 차트 사양 오류: %1</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>ERROR</source>
        <translation>오류</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>✓ Response copied to clipboard</source>
        <translation>✓ 응답을 클립보드에 복사했습니다</translation>
    </message>
    <message>
        <location line="-1362"/>
        <location line="+1583"/>
        <location line="+3253"/>
        <source>%1 %2 (%3 KB) — will be included as context. Click chip to remove.</source>
        <extracomment>%1 = file-type badge such as [pdf], %2 = file name, %3 = size in KB</extracomment>
        <translation>%1 %2 (%3 KB) — 컨텍스트로 포함됩니다. 제거하려면 칩을 클릭하세요.</translation>
    </message>
    <message>
        <location line="-7565"/>
        <source>(detecting…)</source>
        <extracomment>AI panel model box while the model list is being fetched.</extracomment>
        <translation>(감지 중…)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>AI Settings: the context limit and the OpenRouter and OpenAI keys</source>
        <translation>AI 설정: 컨텍스트 한도와 OpenRouter 및 OpenAI 키</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Settings: the context limit</source>
        <translation>AI 설정: 컨텍스트 한도</translation>
    </message>
    <message>
        <location line="+2483"/>
        <source>Not sent: you stopped it while it waited for the server; your question is back in the input.</source>
        <translation>전송되지 않았습니다: 서버를 기다리는 동안 중지했습니다. 질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+83"/>
        <location line="+139"/>
        <source>Asking the server about this model…</source>
        <translation>서버에 이 모델에 대해 묻는 중…</translation>
    </message>
    <message>
        <location line="-115"/>
        <source>%1 was not attached again: %2 is attached now.</source>
        <translation>%1은(는) 다시 첨부되지 않았습니다: 지금은 %2이(가) 첨부되어 있습니다.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Not sent: the mode changed while your question waited; it is back in the input.</source>
        <translation>전송되지 않았습니다: 질문이 대기하는 동안 모드가 바뀌었습니다. 질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Not sent: another model was picked while your question waited; it is back in the input.</source>
        <translation>전송되지 않았습니다: 질문이 대기하는 동안 다른 모델이 선택되었습니다. 질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Not sent: the backend changed while your question waited; it is back in the input.</source>
        <translation>전송되지 않았습니다: 질문이 대기하는 동안 백엔드가 바뀌었습니다. 질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+5811"/>
        <source>Not sent: the segment changed while your question waited; it is back in the input.</source>
        <translation>전송되지 않았습니다: 질문이 대기하는 동안 질문/작성/에이전트 선택이 바뀌었습니다. 질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="-5631"/>
        <source>The model changed while your question waited; nothing was sent. Your question is back in the input.</source>
        <translation>질문이 대기하는 동안 모델이 바뀌어 아무것도 전송되지 않았습니다. 질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+761"/>
        <source>AI Assistant session reset (active mode only).</source>
        <translation>AI 어시스턴트 세션을 초기화했습니다(현재 모드만).</translation>
    </message>
    <message>
        <location line="+629"/>
        <source>✓ Attached (drop): %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ 첨부됨(끌어 놓기): %1 (%2)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>No databases attached. Click &lt;b&gt;Manage Connections…&lt;/b&gt; to add one — the model only sees data sources listed here.</source>
        <translation>첨부된 데이터베이스가 없습니다. &lt;b&gt;연결 관리…&lt;/b&gt;를 클릭하여 추가하세요 — 모델은 여기에 표시된 데이터 원본만 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (%2 tables)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; (테이블 %2개)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;b&gt;%1&lt;/b&gt; (in use elsewhere in Notepatra just now)</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;(지금 Notepatra의 다른 곳에서 사용 중)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(can&apos;t connect)&lt;/span&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; &lt;span style=&apos;color:#c0392b&apos;&gt;(연결할 수 없음)&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Attached: %1 — visible to the model via &lt;code&gt;query_sql&lt;/code&gt;.</source>
        <translation>✓ 첨부됨: %1 — 모델이 &lt;code&gt;query_sql&lt;/code&gt;로 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>free</source>
        <comment>model price</comment>
        <translation>무료</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>$%1/$%2 per M</source>
        <extracomment>Price per million tokens: %1 = input, %2 = output</extracomment>
        <translation>$%1/$%2 (백만 토큰당)</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>── %1  (%2 models) ──</source>
        <translation>── %1  (모델 %2개) ──</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>%1

%2

Context: %3 tokens · Pricing: %4</source>
        <translation>%1

%2

컨텍스트: %3 토큰 · 가격: %4</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>%1 — %2 models from live API · grouped by provider · type a custom id to override</source>
        <translation>%1 — 실시간 API의 모델 %2개 · 공급자별로 그룹화 · 재정의하려면 사용자 지정 ID 입력</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Data Analyst Mode</source>
        <translation>데이터 분석가 모드</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+149"/>
        <source>Hide</source>
        <translation>숨기기</translation>
    </message>
    <message>
        <location line="-146"/>
        <location line="+149"/>
        <source>Don&apos;t show this card again — you can re-enable it from Preferences</source>
        <translation>이 카드를 다시 표시하지 않음 — 환경 설정에서 다시 켤 수 있습니다</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no connections&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;연결 없음&lt;/i&gt;</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;%n conn(s)&lt;/b&gt;</source>
        <translation>
            <numerusform>&lt;img src=&apos;:/icons/database.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;b&gt;연결 %n개&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+5"/>
        <location line="+130"/>
        <location line="+5"/>
        <source>(no model)</source>
        <translation>(모델 없음)</translation>
    </message>
    <message>
        <location line="-128"/>
        <source>Manage…</source>
        <translation>관리…</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&lt;i&gt;Model too small for multi-table SQL. Try &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; or a cloud model (Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3).&lt;/i&gt;</source>
        <translation>&lt;i&gt;여러 테이블 SQL에는 모델이 너무 작습니다. &lt;code&gt;ollama pull qwen2.5-coder:14b&lt;/code&gt; 또는 클라우드 모델(Claude Sonnet · GPT-5 · Gemini 2.5 Pro · DeepSeek-V3)을 사용해 보세요.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;i&gt;Tips: drop a CSV in editor · ask about saved DBs · charts render inline&lt;/i&gt;</source>
        <translation>&lt;i&gt;팁: 편집기에 CSV 끌어 놓기 · 저장된 DB에 대해 질문 · 차트가 인라인으로 표시됨&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Coding Mode</source>
        <translation>코딩 모드</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  모델:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/check.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  Model:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</source>
        <translation>&lt;img src=&apos;:/icons/bot.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  모델:  &lt;b&gt;%1&lt;/b&gt;  &lt;img src=&apos;:/icons/alert-triangle.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;</translation>
    </message>
    <message>
        <location line="+79"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(couldn&apos;t read git)&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;(git을 읽을 수 없음)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 modified</source>
        <translation>%1개 수정됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 ahead</source>
        <translation>%1개 앞섬</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 behind</source>
        <translation>%1개 뒤처짐</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>clean</source>
        <comment>git status: no changes</comment>
        <translation>변경 없음</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;no workspace&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;작업 영역 없음&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;not a repo&lt;/i&gt;</source>
        <translation>&lt;img src=&apos;:/icons/git-branch.svg&apos; width=&apos;13&apos; height=&apos;13&apos; style=&apos;vertical-align:middle;&apos;&gt;  &lt;i&gt;저장소 아님&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Initialize repo</source>
        <translation>저장소 초기화</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Initialize git repository?</source>
        <translation>Git 저장소를 초기화하시겠습니까?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run &lt;code&gt;git init&lt;/code&gt; in:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;This creates a &lt;code&gt;.git/&lt;/code&gt; folder so the AI can use git tools (log, diff, blame, status) on this workspace.</source>
        <translation>다음 위치에서 &lt;code&gt;git init&lt;/code&gt;을 실행합니다:&lt;br&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;&lt;code&gt;.git/&lt;/code&gt; 폴더를 만들어 AI가 이 작업 영역에서 git 도구(log, diff, blame, status)를 사용할 수 있게 합니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>git not installed (apt install git)</source>
        <translation>git이 설치되지 않았습니다(apt install git)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Initialized git repo in %1</source>
        <translation>✓ %1에 Git 저장소를 초기화했습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git init failed: %1</source>
        <translation>git init 실패: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>알 수 없는 오류</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;i&gt;For agentic git / file edits, use a tool-capable model: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</source>
        <translation>&lt;i&gt;에이전트 방식의 git / 파일 편집에는 도구를 지원하는 모델을 사용하세요: Claude Sonnet · GPT-4o / GPT-5 · Gemini 2.5 Pro · qwen2.5-coder.&lt;/i&gt;</translation>
    </message>
    <message>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Composer&lt;/b&gt; tab for multi-file edits&lt;/i&gt;</source>
        <translation type="vanished">&lt;i&gt;팁: 편집기에서 &lt;b&gt;Ctrl+I&lt;/b&gt; · &lt;b&gt;@path/to/file.py&lt;/b&gt; · 여러 파일 편집은 &lt;b&gt;작성&lt;/b&gt; 모드&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Assistant reply copied</source>
        <translation>어시스턴트 답변을 복사했습니다</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Code block copied</source>
        <translation>코드 블록을 복사했습니다</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Could not copy that code block</source>
        <translation>해당 코드 블록을 복사할 수 없습니다</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>⏱ generating…</source>
        <translation>⏱ 생성 중…</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>⏱ generating… %1 s</source>
        <translation>⏱ 생성 중… %1초</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>Connection lost mid-response</source>
        <translation>응답 도중 연결이 끊어졌습니다</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The model stopped unexpectedly</source>
        <translation>모델이 예기치 않게 중지되었습니다</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hit the model&apos;s output/context limit</source>
        <translation>모델의 출력/컨텍스트 한도에 도달했습니다</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Blocked by the provider&apos;s content filter</source>
        <translation>공급자의 콘텐츠 필터에 의해 차단되었습니다</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Response cut off</source>
        <translation>응답이 잘렸습니다</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Older tool results in this turn were replaced by a short note.</source>
        <translation>이번 턴의 오래된 도구 결과를 짧은 메모로 대체했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier steps of this turn were reduced to one line each.</source>
        <translation>이번 턴의 이전 단계를 각각 한 줄로 줄였습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Large tool results were cut.</source>
        <translation>큰 도구 결과를 잘랐습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Some results of the last step did not fit and were left out.</source>
        <translation>마지막 단계의 결과 일부가 들어가지 않아 제외했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Long arguments of the last step&apos;s tool calls were left out.</source>
        <translation>마지막 단계 도구 호출의 긴 인수를 제외했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Earlier messages of this chat were left out.</source>
        <translation>이 채팅의 이전 메시지를 제외했습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context shortened to fit the model&apos;s context window.</source>
        <translation>모델의 컨텍스트 창에 맞도록 컨텍스트를 줄였습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The turn grew too long to keep using tools, so the assistant was asked to answer with what it has.</source>
        <translation>턴이 너무 길어져 도구를 계속 사용할 수 없으므로, 어시스턴트에게 지금 가진 정보로 답하도록 요청했습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The assistant may need to read something again.</source>
        <translation>어시스턴트가 일부 내용을 다시 읽어야 할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Context truncated: a request filled the model&apos;s context window, so Ollama dropped its start and the model did not see all of it.</source>
        <translation>컨텍스트 잘림: 요청이 모델의 컨텍스트 창을 가득 채워 Ollama가 앞부분을 버렸으므로, 모델이 전체를 보지 못했습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.</source>
        <translation>새 채팅을 시작하거나, 컴퓨터 메모리가 충분하면 AI 설정에서 컨텍스트 한도를 높이세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start a new chat, or use a model with a larger context window.</source>
        <translation>새 채팅을 시작하거나, 컨텍스트 창이 더 큰 모델을 사용하세요.</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Response cut off — %1</source>
        <translation>응답이 잘렸습니다 — %1</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+40"/>
        <source>Retry</source>
        <translation>다시 시도</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>Your question is back in the input.</source>
        <extracomment>Under a request that was not sent because it does not fit the model&apos;s window; the question the user typed is back in the input box.</extracomment>
        <translation>질문이 입력란으로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>A question is waiting to be sent; Retry works once it is sent, or after Stop.</source>
        <translation>전송을 기다리는 질문이 있습니다. 다시 시도는 질문이 전송된 뒤나 중지한 뒤에 사용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Retry sends the same request to %1 on the server it went to; the backend or server has changed since. Send the question again instead.</source>
        <translation>다시 시도는 같은 요청을 처음 보냈던 서버의 %1(으)로 보냅니다. 그 뒤로 백엔드나 서버가 바뀌었습니다. 대신 질문을 다시 보내세요.</translation>
    </message>
    <message>
        <location line="+115"/>
        <source>Ask Notepatra</source>
        <translation>Notepatra에 질문</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>General assistant — it can&apos;t read your files or write to disk. Switch to Coding mode to work on the workspace.</source>
        <translation>일반 어시스턴트 — 파일을 읽거나 디스크에 쓸 수 없습니다. 작업 영역에서 작업하려면 코딩 모드로 전환하세요.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Try:</source>
        <translation>예시:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Explain this error message and how to fix it</source>
        <translation>이 오류 메시지와 해결 방법을 설명해 줘</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write a regular expression that matches an email address</source>
        <translation>이메일 주소와 일치하는 정규식을 작성해 줘</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Summarize the text I&apos;m about to paste</source>
        <translation>이제 붙여넣을 텍스트를 요약해 줘</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Click to put this prompt in the input</source>
        <translation>이 프롬프트를 입력란에 넣으려면 클릭하세요</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>(tool budget used up)</source>
        <translation>(도구 예산 소진)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>not run</source>
        <translation>실행되지 않음</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>(budget exhausted)</source>
        <translation>(예산 소진)</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>skipped</source>
        <translation>건너뜀</translation>
    </message>
    <message>
        <location line="+22"/>
        <location line="+11"/>
        <source>(repeated call)</source>
        <translation>(반복 호출)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>✗ already returned this output</source>
        <translation>✗ 이미 이 출력을 반환했습니다</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>(malformed args)</source>
        <translation>(잘못된 인수)</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>✗ denied (read-only mode)</source>
        <translation>✗ 거부됨(읽기 전용 모드)</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;modifies data&lt;/span&gt;</source>
        <extracomment>%1 = tool name, %3 = connection or CSV file; %2/%4 are colours</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt; &amp;nbsp; &lt;span style=&apos;color:%2;&apos;&gt;%3&lt;/span&gt; &amp;nbsp; &lt;span style=&apos;color:%4;&apos;&gt;데이터를 수정함&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+155"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Query failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ 쿼리 실패.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Write failed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ 쓰기 실패.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — query executed.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ 승인됨 — 쿼리를 실행했습니다.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✓ Approved — written to disk.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✓ 승인됨 — 디스크에 썼습니다.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>&lt;span style=&apos;color:%1;&apos;&gt;✗ Rejected — not run.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:%1;&apos;&gt;✗ 거절됨 — 실행하지 않았습니다.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+81"/>
        <location line="+3086"/>
        <source>Cancelled.</source>
        <translation>취소했습니다.</translation>
    </message>
    <message>
        <location line="-2967"/>
        <source>Waiting for %1…</source>
        <translation>%1을(를) 기다리는 중…</translation>
    </message>
    <message>
        <location line="+63"/>
        <source>A query waited for %1, and did not run.</source>
        <translation>쿼리가 %1을(를) 기다렸지만 실행되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+191"/>
        <source>Stopping… waiting for the database to report what happened.</source>
        <translation>중지하는 중… 데이터베이스가 결과를 알려 주기를 기다리고 있습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop requested, but this database cannot cancel a statement that is already running. The outcome will be shown here when it ends.</source>
        <translation>중지를 요청했지만 이 데이터베이스는 이미 실행 중인 문을 취소할 수 없습니다. 끝나면 결과가 여기에 표시됩니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Waiting for %1; it starts when that ends. Stop cancels it.</source>
        <translation>%1을(를) 기다리는 중입니다. 그것이 끝나면 시작됩니다. 중지하면 취소됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Still applying after you moved on. The outcome will be shown here when it ends.</source>
        <translation>다음으로 넘어간 뒤에도 적용 중입니다. 끝나면 결과가 여기에 표시됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Applying…</source>
        <translation>적용 중…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it; it still runs after you moved on, and the outcome will be shown here.</source>
        <translation>앞서 승인된 변경을 기다리는 중입니다. 다음으로 넘어간 뒤에도 실행되며, 결과는 여기에 표시됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waiting for the change approved before it…</source>
        <translation>앞서 승인된 변경을 기다리는 중…</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>not run: stopped before it started, nothing was changed</source>
        <translation>실행 안 됨: 시작 전에 중지되어 아무것도 변경되지 않음</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>not run: its connection was changed after you approved it; nothing was changed</source>
        <translation>실행 안 됨: 승인한 뒤 연결이 변경되어 아무것도 변경되지 않음</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>not run: no connection had this name when you approved it; nothing was changed</source>
        <translation>실행 안 됨: 승인할 때 이 이름의 연결이 없어 아무것도 변경되지 않음</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>still running when Notepatra closed; its outcome is not known</source>
        <translation>Notepatra가 종료될 때 아직 실행 중이었음. 결과를 알 수 없음</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>interrupted; the database rolled it back (it reports: %1)</source>
        <translation>중단됨. 데이터베이스가 롤백함(보고 내용: %1)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>failed; the database reports: %1</source>
        <translation>실패함. 데이터베이스 보고 내용: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>applied, %n row(s) changed</source>
        <translation>
            <numerusform>적용됨, %n개 행 변경됨</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>applied</source>
        <translation>적용됨</translation>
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
        <translation>승인된 문이 실행되지 않았습니다: 시작 전에 Notepatra가 종료 중이었습니다(%1). 아무것도 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement was still running when Notepatra closed (%1); its outcome is not known.</source>
        <translation>승인된 문이 Notepatra가 종료될 때 아직 실행 중이었습니다(%1). 결과를 알 수 없습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step was not run: Stop came before it started (%1). Nothing was changed.</source>
        <translation>이전 단계에서 승인된 문이 실행되지 않았습니다: 시작 전에 중지되었습니다(%1). 아무것도 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>An approved statement from an earlier step finished after you moved on: %1 : %2.</source>
        <translation>이전 단계에서 승인된 문이 다음으로 넘어간 뒤에 끝났습니다: %1 : %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>An approved change of a conversation in another mode has ended; its outcome is shown there.</source>
        <translation>다른 모드의 대화에서 승인된 변경이 끝났습니다. 결과는 해당 대화에 표시됩니다.</translation>
    </message>
    <message>
        <location line="+204"/>
        <source>AI client unavailable — tool-call results dropped.</source>
        <translation>AI 클라이언트를 사용할 수 없습니다 — 도구 호출 결과를 버렸습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The turn ended: the backend or model changed while it ran.</source>
        <translation>턴이 끝났습니다: 실행 중에 백엔드나 모델이 바뀌었습니다.</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Attach file as context</source>
        <translation>파일을 컨텍스트로 첨부</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All files (*);;Images (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;Documents (*.pdf *.docx *.pptx *.xlsx *.odt);;Text (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;Code (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</source>
        <extracomment>File-dialog filters: translate the names only, keep every (*.ext) pattern and ;; unchanged</extracomment>
        <translation>모든 파일 (*);;이미지 (*.png *.jpg *.jpeg *.webp *.gif *.bmp);;문서 (*.pdf *.docx *.pptx *.xlsx *.odt);;텍스트 (*.txt *.md *.json *.yaml *.toml *.csv *.xml *.html *.css);;코드 (*.py *.js *.ts *.cpp *.h *.c *.rs *.go *.java *.sql *.sh)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>✓ Attached: %1 (%2)</source>
        <extracomment>%2 = attachment kind keyword (image, pdf, docx, pptx, xlsx, text)</extracomment>
        <translation>✓ 첨부됨: %1 (%2)</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>  AI  ·  CODING  ·  AGENT</source>
        <translation>  AI  ·  코딩  ·  에이전트</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Agent mode — the AI writes files directly to disk.</source>
        <translation>에이전트 모드 — AI가 디스크에 파일을 직접 씁니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  COMPOSE</source>
        <translation>  AI  ·  코딩  ·  작성</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compose mode — edits are proposed for your review before any write.</source>
        <translation>작성 모드 — 편집 내용은 쓰기 전에 검토할 수 있도록 제안됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  CODING  ·  ASK</source>
        <translation>  AI  ·  코딩  ·  질문</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ask mode — read-only. Reads files on demand; no file edits.</source>
        <translation>질문 모드 — 읽기 전용. 필요할 때 파일을 읽으며, 파일을 편집하지 않습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>  AI  ·  DATA</source>
        <translation>  AI  ·  데이터</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data analyst — queries your CSV files / database connections.</source>
        <translation>데이터 분석가 — CSV 파일 / 데이터베이스 연결을 쿼리합니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chat — plain conversation; no file tools.</source>
        <translation>채팅 — 일반 대화. 파일 도구 없음.</translation>
    </message>
    <message>
        <location line="+362"/>
        <source>OpenRouter  ·  recommended for variety</source>
        <translation>OpenRouter  ·  다양한 모델에 추천</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>367+ models — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — one key</source>
        <translation>367개 이상의 모델 — Claude, GPT, Gemini, DeepSeek, Llama, Qwen — 키 하나로</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Direct OpenAI access — GPT-4o, GPT-5, o-series reasoning</source>
        <translation>OpenAI 직접 접근 — GPT-4o, GPT-5, o 시리즈 추론 모델</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama Cloud  ·  hosted big models</source>
        <translation>Ollama Cloud  ·  호스팅된 대형 모델</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Ollama Cloud key</source>
        <translation>Ollama Cloud 키</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — subscription based</source>
        <translation>gpt-oss:120b · qwen3-coder:480b · deepseek-v3.1:671b — 구독 기반</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Azure OpenAI  ·  enterprise</source>
        <translation>Azure OpenAI  ·  엔터프라이즈</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>your Azure OpenAI key</source>
        <translation>Azure OpenAI 키</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resource + deployment routing · uses api-key header (not Bearer)</source>
        <translation>리소스 + 배포 라우팅 · api-key 헤더 사용(Bearer 아님)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Get a key at &lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;, paste it below, then click &lt;b&gt;Test&lt;/b&gt; or &lt;b&gt;Save&lt;/b&gt;.</source>
        <translation>&lt;a href=&quot;%1&quot; style=&quot;color:#0B5BAF; text-decoration:none;&quot;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/a&gt;에서 키를 받아 아래에 붙여넣은 다음 &lt;b&gt;테스트&lt;/b&gt; 또는 &lt;b&gt;저장&lt;/b&gt;을 클릭하세요.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#777;&quot;&gt;Already ran &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;? Pick the &lt;b&gt;Ollama&lt;/b&gt; backend instead — your local daemon proxies &lt;code&gt;:cloud&lt;/code&gt; models automatically. This section is for using Ollama Cloud without the local CLI.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#777;&quot;&gt;이미 &lt;code style=&quot;background:#EFEDE3; padding:1px 4px; border-radius:2px;&quot;&gt;ollama signin&lt;/code&gt;을 실행했나요? 대신 &lt;b&gt;Ollama&lt;/b&gt; 백엔드를 선택하세요 — 로컬 데몬이 &lt;code&gt;:cloud&lt;/code&gt; 모델을 자동으로 프록시합니다. 이 섹션은 로컬 CLI 없이 Ollama Cloud를 사용하기 위한 것입니다.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Resource name:</source>
        <translation>리소스 이름:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. my-org-gpt</source>
        <translation>예: my-org-gpt</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deployment:</source>
        <translation>배포:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>e.g. gpt-4o-prod</source>
        <translation>예: gpt-4o-prod</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>API version:</source>
        <translation>API 버전:</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Paste your %1 key here</source>
        <translation>여기에 %1 키를 붙여넣으세요</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Test</source>
        <comment>verb: test the API key</comment>
        <translation>테스트</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Send a /v1/models probe with this key without saving it</source>
        <translation>이 키를 저장하지 않고 /v1/models 확인 요청 보내기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Validate, then save locally</source>
        <translation>유효성 검사 후 로컬에 저장</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Forget</source>
        <translation>삭제</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove this key from your local config</source>
        <translation>로컬 구성에서 이 키 제거</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i style=&quot;color:#888;&quot;&gt;No key saved yet.&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#888;&quot;&gt;아직 저장된 키가 없습니다.&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;i style=&quot;color:#666;&quot;&gt;Saved key: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</source>
        <translation>&lt;i style=&quot;color:#666;&quot;&gt;저장된 키: &lt;code&gt;%1&lt;/code&gt;&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>&lt;i&gt;(no key saved)&lt;/i&gt;</source>
        <translation>&lt;i&gt;(저장된 키 없음)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&lt;i&gt;Validating against the provider…&lt;/i&gt;</source>
        <translation>&lt;i&gt;공급자에서 유효성 검사 중…&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>✗ Resource name required</source>
        <translation>✗ 리소스 이름이 필요합니다</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>✓ Valid &amp;amp; saved · %1 models reachable</source>
        <translation>✓ 유효함 &amp;amp; 저장됨 · 모델 %1개에 연결 가능</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Test passed · %1 models reachable · click Save to persist</source>
        <translation>✓ 테스트 통과 · 모델 %1개에 연결 가능 · 유지하려면 저장을 클릭하세요</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Invalid key (HTTP 401)</source>
        <translation>잘못된 키(HTTP 401)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forbidden (HTTP 403)</source>
        <translation>금지됨(HTTP 403)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rate limited (HTTP 429)</source>
        <translation>요청 한도 초과(HTTP 429)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ %1 — key not saved</source>
        <translation>✗ %1 — 키를 저장하지 않았습니다</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>AI Settings — Cloud Providers</source>
        <translation>AI 설정 — 클라우드 공급자</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Configure cloud AI providers.&lt;/b&gt;&lt;br&gt;Both keys can be saved at once — Notepatra picks the right one based on which backend you select in the panel. Keys are stored locally only (in &lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) and never synced or transmitted except as the &lt;code&gt;Authorization: Bearer&lt;/code&gt; header on requests to the provider you chose.</source>
        <translation>&lt;b&gt;클라우드 AI 공급자를 구성합니다.&lt;/b&gt;&lt;br&gt;두 키를 함께 저장할 수 있습니다 — Notepatra는 패널에서 선택한 백엔드에 따라 알맞은 키를 사용합니다. 키는 로컬에만(&lt;code&gt;~/.config/notepatra/notepatra.conf&lt;/code&gt;) 저장되며, 선택한 공급자에 대한 요청의 &lt;code&gt;Authorization: Bearer&lt;/code&gt; 헤더로 보내는 경우 외에는 동기화되거나 전송되지 않습니다.</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>AI Settings</source>
        <translation>AI 설정</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Context limit (tokens):</source>
        <translation>컨텍스트 한도(토큰):</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Default (%1)</source>
        <translation>기본값(%1)</translation>
    </message>
    <message>
        <location line="+765"/>
        <source>Its output will be sent to the AI service at %1.</source>
        <extracomment>%1 = host name of the AI service, such as openrouter.ai</extracomment>
        <translation>그 출력은 %1의 AI 서비스로 전송됩니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Its output will be sent to Ollama&apos;s cloud service, where the model %1 runs.</source>
        <extracomment>%1 = model name</extracomment>
        <translation>그 출력은 모델 %1이(가) 실행되는 Ollama 클라우드 서비스로 전송됩니다.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>✗ not available in this mode</source>
        <translation>✗ 이 모드에서는 사용할 수 없음</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ already declined</source>
        <translation>✗ 이미 거부됨</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ already ran; nothing changed since</source>
        <translation>✗ 이미 실행됨. 그 이후 변경된 내용 없음</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ command limit for this turn</source>
        <translation>✗ 이번 턴의 명령 수 제한에 도달함</translation>
    </message>
    <message numerus="yes">
        <location line="+95"/>
        <source>%n min</source>
        <extracomment>Time limit of a project command, shown after &quot;time limit&quot;</extracomment>
        <translation>
            <numerusform>%n분</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n s</source>
        <translation>
            <numerusform>%n초</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>in %1 · time limit %2</source>
        <extracomment>Heading of a project-command card, after its title. %1 = folder name (the project&apos;s name for its top folder); %2 = time limit, such as &quot;2 min&quot;</extracomment>
        <translation>%1에서 · 시간 제한 %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run a command</source>
        <extracomment>Title of the card where the user approves a command the AI agent wants to run</extracomment>
        <translation>명령 실행</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The agent wants to run this command in your project. Check it, edit it if needed, then choose Run or Don&apos;t run.</source>
        <translation>에이전트가 프로젝트에서 이 명령을 실행하려고 합니다. 확인하고 필요하면 편집한 다음 [실행] 또는 [실행 안 함]을 선택하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ran without asking: you allowed this exact command again in this conversation.</source>
        <translation>묻지 않고 실행했습니다: 이 대화에서 이 명령을 그대로 다시 실행하도록 허용했습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You edited the command before it ran.</source>
        <translation>실행 전에 명령을 편집했습니다.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Runs with %1 in %2. It gets no keyboard input.</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh, cmd...); %2 = full folder path</extracomment>
        <translation>%2에서 %1(으)로 실행합니다. 키보드 입력은 받지 않습니다.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Allow this exact command again in this conversation</source>
        <translation>이 대화에서 이 명령을 그대로 다시 실행하도록 허용</translation>
    </message>
    <message>
        <location line="+28"/>
        <location line="+236"/>
        <source>[earlier output is not shown here; Open full output has all of it]</source>
        <translation>[이전 출력은 여기에 표시되지 않습니다. 전체 출력은 &quot;전체 출력 열기&quot;에서 볼 수 있습니다]</translation>
    </message>
    <message>
        <location line="-222"/>
        <source>Run</source>
        <translation>실행</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Don&apos;t run</source>
        <translation>실행 안 함</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Open full output</source>
        <translation>전체 출력 열기</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Look closely before running it: this command %1.</source>
        <extracomment>%1 = what the command may do, such as &quot;deletes files outside the project folder&quot; (several are separated by semicolons)</extracomment>
        <translation>실행하기 전에 잘 확인하세요. 이 명령은 다음을 수행합니다: %1.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Type a command to run.</source>
        <translation>실행할 명령을 입력하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stopping… (ending it and everything it started)</source>
        <translation>중지하는 중… (명령과 명령이 시작한 모든 항목을 종료)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Running… Stop ends it and everything it started.</source>
        <translation>실행 중… [중지]를 누르면 명령과 명령이 시작한 모든 항목이 종료됩니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>✗ Not run: you chose Don&apos;t run.</source>
        <translation>✗ 실행되지 않음: [실행 안 함]을 선택했습니다.</translation>
    </message>
    <message>
        <location line="+132"/>
        <source>✗ Could not start %1: %2</source>
        <extracomment>%1 = shell name, %2 = the system&apos;s reason</extracomment>
        <translation>✗ %1을(를) 시작할 수 없습니다: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>✗ Timed out after %n s; it was stopped with everything it started.</source>
        <translation>
            <numerusform>✗ %n초 후 시간이 초과되었습니다. 명령과 명령이 시작한 모든 항목을 중지했습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Stopped after %1 s: the AI panel was closed.</source>
        <translation>%1초 후 중지됨: AI 패널이 닫혔습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stopped after %1 s.</source>
        <translation>%1초 후 중지되었습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Ended abnormally after %1 s.</source>
        <translation>✗ %1초 후 비정상적으로 종료되었습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✓ Finished in %1 s (exit code 0).</source>
        <translation>✓ %1초 만에 완료되었습니다(종료 코드 0).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>✗ Exit code %1 after %2 s.</source>
        <translation>✗ %2초 후 종료 코드 %1(으)로 종료되었습니다.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The saved output could not be opened: %1</source>
        <translation>저장된 출력을 열 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Command output</source>
        <translation>명령 출력</translation>
    </message>
    <message>
        <source>Local Ollama models only. Default: %1 tokens (%2 for the first message of a plain Chat, which Ollama answers as a single prompt), or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation type="vanished">로컬 Ollama 모델에만 적용됩니다. 기본값: %1토큰(일반 채팅의 첫 메시지는 Ollama가 단일 프롬프트로 응답하므로 %2토큰), 또는 모델 자체의 학습된 창이 더 작으면 그 크기입니다. Modelfile의 num_ctx가 더 크면 그 값도 사용됩니다. 값을 설정하면 어시스턴트가 이 한도까지 모델의 창을 사용할 수 있습니다. 창이 클수록 모델이 더 많이 볼 수 있고 메모리를 더 많이 사용합니다. 기본값보다 작은 Modelfile num_ctx는 기본값을 낮추지 않으므로, 낮추려면 여기서 더 작은 한도를 설정하세요. 클라우드 및 기타 서버는 서버가 보고하는 창을 사용합니다.</translation>
    </message>
    <message>
        <location line="-1292"/>
        <source>Compose · proposed edits land in the Edit Plan for review</source>
        <translation>작성 · 제안된 편집은 검토를 위해 편집 계획에 들어갑니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Agent · autonomous loop · edits hit disk on the fly</source>
        <translation>에이전트 · 자율 루프 · 편집 내용이 즉시 디스크에 기록됩니다</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>(empty path)</source>
        <translation>(빈 경로)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 (refused: non-absolute path, %2)</source>
        <translation>%1 (거부됨: 절대 경로가 아님, %2)</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 (refused: protected path)</source>
        <translation>%1 (거부됨: 보호된 경로)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 (not written: the current file could not be read)</source>
        <translation>%1 (쓰지 않음: 현재 파일을 읽을 수 없음)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1 (not written: the new text has characters %2 cannot encode; the file was not changed)</source>
        <extracomment>%1 = file path, %2 = encoding name</extracomment>
        <translation>%1 (쓰지 않음: 새 텍스트에 %2(으)로 인코딩할 수 없는 문자가 있어 파일을 변경하지 않았습니다)</translation>
    </message>
    <message>
        <source>Composer Apply: %1 wrote, %2 failed:</source>
        <translation type="vanished">편집 계획 적용: %1개 기록, %2개 실패:</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>%1 (delete failed)</source>
        <translation>%1 (삭제 실패)</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Undo apply: %1 reverted, %2 failed:</source>
        <translation>적용 취소: %1개 되돌림, %2개 실패:</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine, or click ⚙ to add an API key for OpenRouter / OpenAI / Azure / Ollama Cloud.</source>
        <translation>채팅을 시작하려면 모델을 선택하세요. 위의 드롭다운에서 하나를 고르세요 — Ollama는 컴퓨터에서 로컬로 실행되며, ⚙을 클릭하여 OpenRouter / OpenAI / Azure / Ollama Cloud의 API 키를 추가할 수도 있습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Please select a model to start chatting. Pick one from the dropdown above — Ollama runs locally on your machine.</source>
        <translation>채팅을 시작하려면 모델을 선택하세요. 위의 드롭다운에서 하나를 고르세요 — Ollama는 컴퓨터에서 로컬로 실행됩니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Ollama is offline. Open a terminal and run `ollama serve`, then click ↻ Refresh above. Alternatively, switch the backend dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a different runner.</source>
        <translation>Ollama가 오프라인입니다. 터미널을 열어 `ollama serve`를 실행한 다음 위의 ↻ 새로 고침을 클릭하세요. 또는 백엔드 드롭다운을 llama.cpp / OpenRouter / OpenAI / Azure로 바꿔 다른 실행기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ollama is running but has no models installed yet. Run `ollama pull qwen2.5-coder:7b` for code work (~5 GB), or `ollama pull llama3.2:3b` for a lightweight chat model (~2 GB). Then click ↻ Refresh above.</source>
        <translation>Ollama가 실행 중이지만 아직 설치된 모델이 없습니다. 코드 작업에는 `ollama pull qwen2.5-coder:7b`(~5 GB), 가벼운 채팅 모델은 `ollama pull llama3.2:3b`(~2 GB)를 실행하세요. 그런 다음 위의 ↻ 새로 고침을 클릭하세요.</translation>
    </message>
    <message>
        <source>This backend needs an API key. Click ⚙ Settings (top of the AI dock) to paste your key for OpenRouter / OpenAI / Azure / Ollama Cloud, save, and pick a model from the dropdown.</source>
        <translation type="vanished">이 백엔드에는 API 키가 필요합니다. ⚙ 설정(AI 도크 상단)을 클릭하여 OpenRouter / OpenAI / Azure / Ollama Cloud 키를 붙여넣고 저장한 다음 드롭다운에서 모델을 선택하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Detecting available models… If this hangs, click ↻ Refresh or switch the backend dropdown.</source>
        <translation>사용 가능한 모델을 감지하는 중… 멈춘 것 같으면 ↻ 새로 고침을 클릭하거나 백엔드 드롭다운을 바꾸세요.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Pick a model first — see the dropdown above</source>
        <translation>먼저 모델을 선택하세요 — 위의 드롭다운을 참고하세요</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>⚠ Chart error: %1</source>
        <translation>⚠ 차트 오류: %1</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>On Windows: download &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt; (or the &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;) from the Releases page below and run it in place of your current install.</source>
        <translation>Windows: 아래 릴리스 페이지에서 &lt;code&gt;notepatra-windows-x64-full.zip&lt;/code&gt;(또는 &lt;code&gt;notepatra-full-*.msi&lt;/code&gt;)을 다운로드하여 현재 설치된 버전 대신 실행하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Inline Vega-Lite charts aren&apos;t available on macOS.&lt;/b&gt; Homebrew&apos;s &lt;code&gt;qt@5&lt;/code&gt; no longer ships QtWebEngine and there is no Apple-Silicon Qt5 WebEngine, so the macOS Full build is DuckDB-only. You can still copy this chart&apos;s spec with &lt;b&gt;View JSON instead&lt;/b&gt;, and the model&apos;s fenced &lt;code&gt;```chart&lt;/code&gt; blocks already render inline natively (QtCharts) on macOS.</source>
        <translation>&lt;b&gt;macOS에서는 인라인 Vega-Lite 차트를 사용할 수 없습니다.&lt;/b&gt; Homebrew의 &lt;code&gt;qt@5&lt;/code&gt;는 더 이상 QtWebEngine을 제공하지 않고 Apple Silicon용 Qt5 WebEngine도 없으므로 macOS Full 빌드는 DuckDB만 포함합니다. &lt;b&gt;대신 JSON 보기&lt;/b&gt;로 이 차트의 사양을 복사할 수 있으며, 모델의 &lt;code&gt;```chart&lt;/code&gt; 블록은 macOS에서도 이미 네이티브(QtCharts)로 인라인 표시됩니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>On Linux: download the file named &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt; (or &lt;code&gt;-linux-arm64-full&lt;/code&gt; for ARM), make it executable, and replace your existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;).</source>
        <translation>Linux: &lt;code&gt;notepatra-linux-x64-full&lt;/code&gt;(ARM은 &lt;code&gt;-linux-arm64-full&lt;/code&gt;) 파일을 다운로드하고 실행 권한을 준 다음 기존 &lt;code&gt;notepatra&lt;/code&gt; 바이너리(보통 &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; 또는 &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;)를 교체하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Install Charts Pack</source>
        <translation>차트 팩 설치</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&lt;p&gt;&lt;b&gt;Inline Vega-Lite charts ship in the &quot;full&quot; build flavor (Linux and Windows).&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra ships two binaries per release:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — what you&apos;re running now. The native &lt;code&gt;chart&lt;/code&gt; renderer (QtCharts) works everywhere; inline Vega-Lite (&lt;code&gt;generate_chart&lt;/code&gt;) charts do not.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — bundles the DuckDB engine on every platform, plus QtWebEngine for inline Vega-Lite charts on &lt;b&gt;Linux and Windows&lt;/b&gt; (macOS Full is DuckDB-only).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;Your settings, chat history, and connections are preserved when you swap binaries — they live in your config folder, not the binary itself.&lt;/p&gt;</source>
        <extracomment>%1 = platform-specific install instruction</extracomment>
        <translation>&lt;p&gt;&lt;b&gt;인라인 Vega-Lite 차트는 &quot;full&quot; 빌드(Linux 및 Windows)에 포함됩니다.&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Notepatra는 릴리스마다 두 가지 바이너리를 제공합니다:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Lite&lt;/b&gt; — 지금 실행 중인 빌드입니다. 네이티브 &lt;code&gt;chart&lt;/code&gt; 렌더러(QtCharts)는 어디서나 동작하지만, 인라인 Vega-Lite(&lt;code&gt;generate_chart&lt;/code&gt;) 차트는 동작하지 않습니다.&lt;/li&gt;&lt;li&gt;&lt;b&gt;Full&lt;/b&gt; — 모든 플랫폼에서 DuckDB 엔진을 포함하며, &lt;b&gt;Linux 및 Windows&lt;/b&gt;에서는 인라인 Vega-Lite 차트를 위한 QtWebEngine도 포함합니다(macOS Full은 DuckDB만 포함).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;%1&lt;/p&gt;&lt;p&gt;바이너리를 바꿔도 설정, 채팅 기록, 연결은 유지됩니다 — 바이너리가 아니라 구성 폴더에 저장되기 때문입니다.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Open Releases Page</source>
        <translation>릴리스 페이지 열기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="-2913"/>
        <source>This query changes data. Review the SQL before it runs.</source>
        <translation>이 쿼리는 데이터를 변경합니다. 실행하기 전에 SQL을 검토하세요.</translation>
    </message>
    <message>
        <location line="-6045"/>
        <source>Disabled while Coding Mode is on — Coding Mode forces code-only output, so reasoning blocks would interfere with Insert at Cursor / Replace Selection. Switch to Chat or Data to use thinking mode.</source>
        <translation>코딩 모드에서는 사용할 수 없습니다 — 코딩 모드는 코드만 출력하므로 추론 블록이 커서 위치에 삽입 / 선택 영역 바꾸기를 방해합니다. 생각 모드를 사용하려면 채팅 또는 데이터로 전환하세요.</translation>
    </message>
    <message>
        <location line="+2240"/>
        <source>Nothing is prepended — Auto-attach open file is off, or this message doesn&apos;t trigger workspace context.</source>
        <translation>추가되는 내용이 없습니다 — 열린 파일 자동 첨부가 꺼져 있거나 이 메시지는 작업 영역 컨텍스트를 사용하지 않습니다.</translation>
    </message>
    <message>
        <location line="+2468"/>
        <source>&lt;i&gt;Tips: &lt;b&gt;Ctrl+I&lt;/b&gt; in editor · &lt;b&gt;@path/to/file.py&lt;/b&gt; · &lt;b&gt;Compose&lt;/b&gt; (Coding mode) for multi-file edits&lt;/i&gt;</source>
        <translation>&lt;i&gt;팁: 편집기에서 &lt;b&gt;Ctrl+I&lt;/b&gt; · &lt;b&gt;@path/to/file.py&lt;/b&gt; · 여러 파일 편집은 &lt;b&gt;작성&lt;/b&gt;(코딩 모드)&lt;/i&gt;</translation>
    </message>
    <message>
        <location line="+1338"/>
        <source>Agent wants to write this file. Review before it hits disk.</source>
        <translation>에이전트가 이 파일을 쓰려고 합니다. 디스크에 기록되기 전에 검토하세요.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>✓ Run query</source>
        <translation>✓ 쿼리 실행</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>✓ Approve</source>
        <translation>✓ 승인</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Approve all writes this turn</source>
        <translation>이번 턴의 모든 쓰기 승인</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reject</source>
        <translation>거절</translation>
    </message>
    <message>
        <location line="+2164"/>
        <source>Local Ollama models only. Default: %1 tokens, or the model&apos;s own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model&apos;s window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.</source>
        <translation>로컬 Ollama 모델에만 적용됩니다. 기본값: %1토큰, 또는 모델 자체의 학습된 창이 더 작으면 그 크기입니다. Modelfile의 num_ctx가 더 크면 그 값도 사용됩니다. 값을 설정하면 어시스턴트가 이 한도까지 모델의 창을 사용할 수 있습니다. 창이 클수록 모델이 더 많이 볼 수 있고 메모리를 더 많이 사용합니다. 기본값보다 작은 Modelfile num_ctx는 기본값을 낮추지 않으므로, 낮추려면 여기서 더 작은 한도를 설정하세요. 클라우드 및 기타 서버는 서버가 보고하는 창을 사용합니다.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Compose Apply: %1 wrote, %2 failed:</source>
        <translation>작성 적용: %1개 기록, %2개 실패:</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>Undo apply — files changed since apply</source>
        <translation>적용 취소 — 적용 후 변경된 파일</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>These files changed since you applied them. Reverting will discard those changes:%1</source>
        <translation>다음 파일은 적용한 후 변경되었습니다. 되돌리면 해당 변경 내용이 버려집니다:%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert them anyway, or skip them and revert only the unchanged files?</source>
        <translation>그래도 되돌리시겠습니까, 아니면 변경된 파일은 건너뛰고 변경되지 않은 파일만 되돌리시겠습니까?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Revert anyway</source>
        <translation>그래도 되돌리기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Skip changed files</source>
        <translation>변경된 파일 건너뛰기</translation>
    </message>
</context>
<context>
    <name>AgentCommand</name>
    <message>
        <location filename="../src/agent_command.cpp" line="+450"/>
        <source>asks for administrator (root) rights</source>
        <translation>관리자(root) 권한을 요청함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes files outside the project folder</source>
        <translation>프로젝트 폴더 밖의 파일을 삭제함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>deletes everything in the project folder</source>
        <translation>프로젝트 폴더의 모든 항목을 삭제함</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deletes a path built from a variable, which may expand to something unexpected</source>
        <translation>변수로 만든 경로를 삭제함(예상치 못한 경로로 확장될 수 있음)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>runs a script downloaded from the internet</source>
        <translation>인터넷에서 내려받은 스크립트를 실행함</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>force-pushes or deletes branches on a remote repository</source>
        <translation>원격 저장소에 강제 푸시하거나 브랜치를 삭제함</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>throws away uncommitted changes or git history</source>
        <translation>커밋되지 않은 변경 내용이나 git 기록을 버림</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>can erase or reformat a disk</source>
        <translation>디스크를 지우거나 포맷할 수 있음</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>shuts down or restarts the computer</source>
        <translation>컴퓨터를 종료하거나 다시 시작함</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>changes file permissions broadly or outside the project folder</source>
        <translation>파일 권한을 광범위하게 또는 프로젝트 폴더 밖에서 변경함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ends other programs running on this computer</source>
        <translation>이 컴퓨터에서 실행 중인 다른 프로그램을 종료함</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>starts processes without limit and can freeze the computer</source>
        <translation>프로세스를 제한 없이 시작하여 컴퓨터가 멈출 수 있음</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>writes files outside the project folder</source>
        <translation>프로젝트 폴더 밖에 파일을 씀</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reads or uses a credentials file</source>
        <translation>자격 증명 파일을 읽거나 사용함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>publishes to a public registry or release page</source>
        <translation>공개 레지스트리나 릴리스 페이지에 게시함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>reaches the network (downloads or uploads)</source>
        <translation>네트워크에 접속함(다운로드 또는 업로드)</translation>
    </message>
    <message numerus="yes">
        <location line="+1032"/>
        <source>[%n characters of output were not shown here; Open full output has everything]</source>
        <translation>
            <numerusform>[출력 중 %n자는 여기에 표시되지 않았습니다. 전체 출력은 &quot;전체 출력 열기&quot;에서 볼 수 있습니다]</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>AiLogDialog</name>
    <message>
        <location filename="../src/ai_log_dialog.cpp" line="+53"/>
        <source>AI Interaction Log</source>
        <translation>AI 상호 작용 로그</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Backend:</source>
        <translation>백엔드:</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>(all)</source>
        <translation>(전체)</translation>
    </message>
    <message>
        <location line="-2"/>
        <source>Mode:</source>
        <translation>모드:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Model:</source>
        <translation>모델:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>substring match — empty = all</source>
        <translation>부분 문자열 일치 — 비우면 전체</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Refresh</source>
        <translation>새로 고침</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Export JSON…</source>
        <translation>JSON 내보내기…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prune now</source>
        <translation>지금 정리</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Log AI interactions (7-day rotation)</source>
        <translation>AI 상호 작용 기록(7일 순환)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>When ON, every request/response sent to any cloud or local LLM is recorded into ~/.config/notepatra/ai-logs/interactions.db. Rows older than 7 days are auto-pruned. Total DB size capped at 50 MB. Credentials are scrubbed before write.</source>
        <translation>켜면 클라우드 또는 로컬 LLM에 보낸 모든 요청/응답이 ~/.config/notepatra/ai-logs/interactions.db에 기록됩니다. 7일이 지난 행은 자동으로 정리됩니다. 전체 DB 크기는 50 MB로 제한됩니다. 자격 증명은 기록 전에 제거됩니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>When</source>
        <translation>시각</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Backend</source>
        <translation>백엔드</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Model</source>
        <translation>모델</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Mode</source>
        <translation>모드</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role</source>
        <translation>역할</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Preview</source>
        <translation>미리 보기</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Tokens/Time</source>
        <translation>토큰/시간</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select a row to view the full content.</source>
        <translation>전체 내용을 보려면 행을 선택하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>%1 tok</source>
        <translation>%1 토큰</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 ms</source>
        <translation>%1ms</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>When        : </source>
        <extracomment>Field labels in the detail pane, padded so the colons line up.</extracomment>
        <translation>시각        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Session     : </source>
        <translation>세션        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Backend     : </source>
        <translation>백엔드      : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Model       : </source>
        <translation>모델        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mode        : </source>
        <translation>모드        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Role        : </source>
        <translation>역할        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Prompt tok  : </source>
        <translation>입력 토큰   : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Eval tok    : </source>
        <translation>출력 토큰   : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Elapsed ms  : </source>
        <translation>소요 ms     : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool        : </source>
        <translation>도구        : </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool args   :
</source>
        <translation>도구 인수   :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tool result :
</source>
        <translation>도구 결과   :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Content     :
</source>
        <translation>내용        :
</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Error       :
</source>
        <translation>오류        :
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Export AI interaction log</source>
        <translation>AI 상호 작용 로그 내보내기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON files (*.json);;All files (*)</source>
        <translation>JSON 파일 (*.json);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Export failed</source>
        <translation>내보내기 실패</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open %1 for writing</source>
        <translation>%1을(를) 쓰기용으로 열 수 없습니다</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export complete</source>
        <translation>내보내기 완료</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Wrote %1 events to %2</source>
        <translation>이벤트 %1개를 %2에 기록했습니다</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pruned</source>
        <translation>정리됨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Rows older than 7 days dropped. DB size now %1 KB.</source>
        <translation>7일이 지난 행을 삭제했습니다. 현재 DB 크기는 %1 KB입니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Logging disabled</source>
        <translation>기록 꺼짐</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable it with this toggle.</source>
        <translation>AI 상호 작용 기록이 꺼졌습니다. 기존 행은 보존되지만 이 토글로 다시 켤 때까지 새 이벤트는 기록되지 않습니다.</translation>
    </message>
    <message>
        <source>AI interaction recording is now OFF. Existing rows are preserved but no new events will be written until you re-enable from this toggle or Settings → Privacy.</source>
        <translation type="vanished">AI 상호 작용 기록이 꺼졌습니다. 기존 행은 보존되지만 이 토글이나 설정 → 개인 정보에서 다시 켤 때까지 새 이벤트는 기록되지 않습니다.</translation>
    </message>
</context>
<context>
    <name>ChartModalDialog</name>
    <message>
        <location filename="../src/chart_modal.cpp" line="+32"/>
        <source>Chart Viewer</source>
        <translation>차트 뷰어</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Could not render chart: %1</source>
        <translation>차트를 렌더링할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>unknown error</source>
        <translation>알 수 없는 오류</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Copy image</source>
        <translation>이미지 복사</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Export…</source>
        <translation>내보내기…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>PNG · 1x (screen size)</source>
        <translation>PNG · 1x (화면 크기)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 2x (high-DPI)</source>
        <translation>PNG · 2x (고해상도)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>PNG · 4x (poster)</source>
        <translation>PNG · 4x (포스터)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>SVG · vector — interactive in browser</source>
        <translation>SVG · 벡터 — 브라우저에서 대화형</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · fully interactive (hover/zoom)</source>
        <translation>HTML · 완전한 대화형(마우스 오버/확대/축소)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Spec JSON — paste into vega-editor</source>
        <translation>사양 JSON — vega-editor에 붙여넣기</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SVG · Full build only (Linux/Windows)</source>
        <translation>SVG · Full 빌드 전용(Linux/Windows)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML · Full build only (Linux/Windows)</source>
        <translation>HTML · Full 빌드 전용(Linux/Windows)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Save failed</source>
        <translation>저장 실패</translation>
    </message>
    <message>
        <location line="-162"/>
        <location line="+59"/>
        <location line="+38"/>
        <location line="+29"/>
        <location line="+23"/>
        <location line="+14"/>
        <source>Could not write %1</source>
        <translation>%1을(를) 쓸 수 없습니다</translation>
    </message>
    <message>
        <location line="-160"/>
        <location line="+59"/>
        <location line="+90"/>
        <location line="+15"/>
        <source>Saved → %1</source>
        <translation>저장됨 → %1</translation>
    </message>
    <message>
        <location line="-150"/>
        <source>Copy failed — chart not ready.</source>
        <translation>복사 실패 — 차트가 준비되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+13"/>
        <source>Image copied to clipboard</source>
        <translation>이미지를 클립보드에 복사했습니다</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save chart as PNG</source>
        <translation>차트를 PNG로 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PNG Image (*.png)</source>
        <translation>PNG 이미지 (*.png)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rendering %1× PNG…</source>
        <translation>%1× PNG 렌더링 중…</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+38"/>
        <source>Export failed</source>
        <translation>내보내기 실패</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+38"/>
        <source>Vega-Lite chart did not finish rendering.</source>
        <translation>Vega-Lite 차트 렌더링이 완료되지 않았습니다.</translation>
    </message>
    <message>
        <location line="-14"/>
        <location line="+26"/>
        <source>SVG export</source>
        <translation>SVG 내보내기</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>SVG export requires the Charts Pack (Vega-Lite renderer).</source>
        <translation>SVG로 내보내려면 차트 팩(Vega-Lite 렌더러)이 필요합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save chart as SVG</source>
        <translation>차트를 SVG로 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SVG Image (*.svg)</source>
        <translation>SVG 이미지 (*.svg)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rendering SVG…</source>
        <translation>SVG 렌더링 중…</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved → %1 (open in a browser to interact)</source>
        <translation>저장됨 → %1 (브라우저에서 열면 대화형으로 사용 가능)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SVG export requires the Charts Pack.</source>
        <translation>SVG로 내보내려면 차트 팩이 필요합니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+20"/>
        <source>HTML export</source>
        <translation>HTML 내보내기</translation>
    </message>
    <message>
        <location line="-19"/>
        <location line="+20"/>
        <source>Interactive HTML export requires the Charts Pack.</source>
        <translation>대화형 HTML로 내보내려면 차트 팩이 필요합니다.</translation>
    </message>
    <message>
        <location line="-16"/>
        <source>Save chart as interactive HTML</source>
        <translation>차트를 대화형 HTML로 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML Document (*.html)</source>
        <translation>HTML 문서 (*.html)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved → %1 (full hover/zoom in a browser)</source>
        <translation>저장됨 → %1 (브라우저에서 마우스 오버/확대/축소 가능)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Save chart spec as JSON</source>
        <translation>차트 사양을 JSON으로 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>JSON spec (*.json)</source>
        <translation>JSON 사양 (*.json)</translation>
    </message>
</context>
<context>
    <name>ChartRender</name>
    <message>
        <location filename="../src/chartrender.cpp" line="+260"/>
        <source>line/scatter spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>line/scatter 사양에는 &apos;x&apos;와 &apos;y&apos; 열 이름이 필요합니다.</translation>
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
        <translation>data 배열이 비어 있습니다.</translation>
    </message>
    <message>
        <location line="-497"/>
        <source>bar spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>bar 사양에는 &apos;x&apos;와 &apos;y&apos; 열 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>no usable rows for bar chart.</source>
        <translation>막대 차트에 사용할 수 있는 행이 없습니다.</translation>
    </message>
    <message>
        <location line="+108"/>
        <source>pie spec needs &apos;label&apos; + &apos;value&apos; (or &apos;x&apos; + &apos;y&apos;) column names.</source>
        <translation>pie 사양에는 &apos;label&apos; + &apos;value&apos;(또는 &apos;x&apos; + &apos;y&apos;) 열 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no usable rows for pie chart.</source>
        <translation>원형 차트에 사용할 수 있는 행이 없습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>area spec needs &apos;x&apos; and &apos;y&apos; column names.</source>
        <translation>area 사양에는 &apos;x&apos;와 &apos;y&apos; 열 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>horizontal-bar spec needs &apos;x&apos; (category) and &apos;y&apos; (value) column names.</source>
        <translation>horizontal-bar 사양에는 &apos;x&apos;(범주)와 &apos;y&apos;(값) 열 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>no usable rows for horizontal-bar chart.</source>
        <translation>가로 막대 차트에 사용할 수 있는 행이 없습니다.</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>multi-bar spec needs &apos;x&apos; (category) column name.</source>
        <translation>multi-bar 사양에는 &apos;x&apos;(범주) 열 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>multi-bar spec needs &apos;y&apos; = array of value column names.</source>
        <translation>multi-bar 사양에는 &apos;y&apos; = 값 열 이름 배열이 필요합니다.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>value</source>
        <extracomment>Value-axis title when a chart plots several value columns.</extracomment>
        <translation>값</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>histogram spec needs &apos;x&apos; (numeric column) name.</source>
        <translation>histogram 사양에는 &apos;x&apos;(숫자 열) 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>no numeric values in column &apos;%1&apos;.</source>
        <translation>&apos;%1&apos; 열에 숫자 값이 없습니다.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>freq(%1)</source>
        <extracomment>Histogram bar-set name; %1 is the column name.</extracomment>
        <translation>빈도(%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Distribution of %1</source>
        <extracomment>Default histogram title; %1 is the column name.</extracomment>
        <translation>%1 분포</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>frequency</source>
        <translation>빈도</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>boxplot spec needs &apos;x&apos; (category) and &apos;y&apos; (numeric) column names.</source>
        <translation>boxplot 사양에는 &apos;x&apos;(범주)와 &apos;y&apos;(숫자) 열 이름이 필요합니다.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>no usable rows for boxplot.</source>
        <translation>상자 그림에 사용할 수 있는 행이 없습니다.</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>&lt;br&gt;%1% of %2 total</source>
        <extracomment>Bar hover; %1 is a percentage, %2 the category total.</extracomment>
        <translation>&lt;br&gt;전체 %2 중 %1%</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;min %2 · Q1 %3&lt;br&gt;med %4&lt;br&gt;Q3 %5 · max %6</source>
        <extracomment>Box-plot hover: minimum, first quartile, median, third quartile, maximum.</extracomment>
        <translation>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;최소 %2 · Q1 %3&lt;br&gt;중앙값 %4&lt;br&gt;Q3 %5 · 최대 %6</translation>
    </message>
    <message>
        <location line="+111"/>
        <source>View larger · export PNG/SVG/HTML/Spec</source>
        <translation>크게 보기 · PNG/SVG/HTML/사양 내보내기</translation>
    </message>
    <message>
        <location line="+81"/>
        <source>%1 charts need the WebEngine-backed Vega renderer, which isn&apos;t available on macOS. Use a bar / line / scatter ```chart block instead.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>%1 차트에는 WebEngine 기반 Vega 렌더러가 필요하지만 macOS에서는 사용할 수 없습니다. 대신 bar / line / scatter ```chart 블록을 사용하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 charts need the Full build (Linux/Windows) for the WebEngine-backed Vega renderer; the native ```chart types render in any build.</source>
        <extracomment>%1 is a chart type keyword such as heatmap (not translated).</extracomment>
        <translation>%1 차트에는 WebEngine 기반 Vega 렌더러를 위해 Full 빌드(Linux/Windows)가 필요합니다. 네이티브 ```chart 유형은 모든 빌드에서 표시됩니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unsupported chart type: %1</source>
        <translation>지원하지 않는 차트 유형: %1</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>View larger · save as PNG · copy</source>
        <translation>크게 보기 · PNG로 저장 · 복사</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Chart spec JSON parse error: %1</source>
        <translation>차트 사양 JSON 구문 분석 오류: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Chart spec must be a JSON object.</source>
        <translation>차트 사양은 JSON 개체여야 합니다.</translation>
    </message>
</context>
<context>
    <name>CompareDialog</name>
    <message>
        <location filename="../src/compare.cpp" line="+1555"/>
        <source>Compare — %1 ↔ %2</source>
        <translation>비교 — %1 ↔ %2</translation>
    </message>
</context>
<context>
    <name>CompareWidget</name>
    <message>
        <location line="-872"/>
        <source>Lock Editing</source>
        <translation>편집 잠금</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Editing is unlocked. Lock to freeze the panes and recompare.</source>
        <translation>편집이 잠금 해제되었습니다. 잠그면 창이 고정되고 다시 비교합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+34"/>
        <source>Unlock Editing</source>
        <translation>편집 잠금 해제</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>Locked by default. Unlock to edit the compare panes directly.</source>
        <translation>기본적으로 잠겨 있습니다. 비교 창을 직접 편집하려면 잠금을 해제하세요.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>&lt; Prev</source>
        <translation>&lt; 이전</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Next &gt;</source>
        <translation>다음 &gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Recompare</source>
        <translation>다시 비교</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close the compare view</source>
        <translation>비교 보기 닫기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ignore spaces</source>
        <translation>공백 무시</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ignore case</source>
        <translation>대/소문자 무시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Ignore empty lines</source>
        <translation>빈 줄 무시</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff only</source>
        <translation>차이만</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>ON (default): show only Added / Deleted / Changed rows. Untick to see the full files with matching lines included. Original line numbers are preserved in the gutter either way.</source>
        <translation>켜짐(기본값): 추가 / 삭제 / 변경된 행만 표시합니다. 일치하는 줄을 포함한 전체 파일을 보려면 선택을 해제하세요. 어느 경우든 원래 줄 번호는 여백에 유지됩니다.</translation>
    </message>
    <message>
        <location line="+86"/>
        <source>Left file</source>
        <translation>왼쪽 파일</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right file</source>
        <translation>오른쪽 파일</translation>
    </message>
    <message>
        <location line="+182"/>
        <source>These files differ too much to compare line by line quickly; the changes shown may not be the smallest set.</source>
        <translation>이 파일들은 차이가 너무 커서 줄 단위로 빠르게 비교할 수 없습니다. 표시된 변경 사항이 가장 작은 집합이 아닐 수 있습니다.</translation>
    </message>
    <message>
        <location line="+266"/>
        <source>✓ Files are identical — %1 lines</source>
        <translation>✓ 파일이 동일합니다 — %1줄</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>+%1 added   -%2 removed   %3 diffs   %4 lines</source>
        <translation>+%1 추가   -%2 삭제   차이 %3개   %4줄</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Notepatra — Compare</source>
        <translation>Notepatra — 비교</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The two files are identical.

No differences found.</source>
        <translation>두 파일이 동일합니다.

차이점이 없습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Close comparison</source>
        <translation>비교 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Keep open</source>
        <translation>열어 두기</translation>
    </message>
    <message>
        <location line="+47"/>
        <location line="+13"/>
        <source>Diff %1/%2</source>
        <translation>차이 %1/%2</translation>
    </message>
    <message>
        <location line="+146"/>
        <source>Hunk %1/%2  ·  rows %3–%4</source>
        <translation>헝크 %1/%2  ·  행 %3–%4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Jump →</source>
        <translation>이동 →</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Scroll the diff to this hunk</source>
        <translation>diff를 이 헝크로 스크롤</translation>
    </message>
</context>
<context>
    <name>CurlConvert</name>
    <message>
        <location filename="../src/curl_convert.cpp" line="+152"/>
        <source>Unterminated &apos; quote.</source>
        <translation>&apos; 따옴표가 닫히지 않았습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Unterminated $&apos; quote.</source>
        <translation>$&apos; 따옴표가 닫히지 않았습니다.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Unterminated &quot; quote.</source>
        <translation>&quot; 따옴표가 닫히지 않았습니다.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Not a curl command (it must start with curl).</source>
        <translation>curl 명령이 아닙니다(curl로 시작해야 합니다).</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Ignored -H &apos;%1&apos; (curl uses it to remove a header).</source>
        <translation>-H &apos;%1&apos;을(를) 무시했습니다(curl은 이것을 헤더 제거에 사용합니다).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Ignored malformed header: %1</source>
        <translation>잘못된 헤더를 무시했습니다: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Body from file %1 was not read; paste the body into the Body tab.</source>
        <translation>파일 %1의 본문을 읽지 않았습니다. 본문을 본문 탭에 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--data-urlencode %1 reads a file; it was not read.</source>
        <translation>--data-urlencode %1은(는) 파일을 읽습니다. 읽지 않았습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>--json %1 reads a file; it was not read.</source>
        <translation>--json %1은(는) 파일을 읽습니다. 읽지 않았습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>-u without a password: the Authorization header uses an empty password.</source>
        <translation>비밀번호 없는 -u: Authorization 헤더에 빈 비밀번호를 사용합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cookie file %1 was not read.</source>
        <translation>쿠키 파일 %1을(를) 읽지 않았습니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>-k ignored: TLS certificate checks stay on.</source>
        <translation>-k 무시됨: TLS 인증서 검사는 계속 켜져 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-L noted: the REST client shows redirects instead of following them.</source>
        <translation>-L 확인됨: REST 클라이언트는 리디렉션을 따라가지 않고 표시합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>-F (multipart form) is not supported; that part was skipped.</source>
        <translation>-F(multipart 양식)는 지원하지 않습니다. 해당 부분은 건너뛰었습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Ignored extra URL: %1</source>
        <translation>추가 URL을 무시했습니다: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Option %1 needs a value.</source>
        <translation>%1 옵션에는 값이 필요합니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Option -%1 needs a value.</source>
        <translation>-%1 옵션에는 값이 필요합니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>No URL found in the curl command.</source>
        <translation>curl 명령에서 URL을 찾을 수 없습니다.</translation>
    </message>
</context>
<context>
    <name>DbConnectionsDialog</name>
    <message>
        <location filename="../src/dbconnections.cpp" line="+2717"/>
        <source>Database Connections</source>
        <translation>데이터베이스 연결</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>+ New</source>
        <translation>+ 새로 만들기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete</source>
        <translation>삭제</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>(custom — pick a driver below)</source>
        <translation>(사용자 지정 — 아래에서 드라이버 선택)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (localhost, ODBC)</source>
        <translation>SQL Server (로컬, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server (Notepatra local Docker, port 14330)</source>
        <translation>SQL Server (Notepatra 로컬 Docker, 포트 14330)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL Server Express (named instance, ODBC)</source>
        <translation>SQL Server Express (명명된 인스턴스, ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Azure SQL Database (ODBC)</source>
        <translation>Azure SQL 데이터베이스 (ODBC)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>PostgreSQL (localhost)</source>
        <translation>PostgreSQL (로컬)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>MySQL / MariaDB (localhost)</source>
        <translation>MySQL / MariaDB (로컬)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQLite (file on disk)</source>
        <translation>SQLite (디스크의 파일)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DuckDB (file or :memory:)</source>
        <translation>DuckDB (파일 또는 :memory:)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>default</source>
        <translation>기본값</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Browse...</source>
        <translation>찾아보기...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Preset:</source>
        <translation>프리셋:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name:</source>
        <translation>이름:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Driver:</source>
        <translation>드라이버:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Host:</source>
        <translation>호스트:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Port:</source>
        <translation>포트:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Database:</source>
        <translation>데이터베이스:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Username:</source>
        <translation>사용자 이름:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Password:</source>
        <translation>비밀번호:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Options:</source>
        <translation>옵션:</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Save Changes</source>
        <translation>변경 내용 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Test</source>
        <translation>테스트</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Drivers not installed on this system: %1.</source>
        <translation>이 시스템에 설치되지 않은 드라이버: %1.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>All drivers available.</source>
        <translation>모든 드라이버를 사용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>All sources (*.duckdb *.db *.csv *.parquet *.json);;DuckDB files (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;All files (*)</source>
        <translation>모든 원본 (*.duckdb *.db *.csv *.parquet *.json);;DuckDB 파일 (*.duckdb *.db);;CSV (*.csv);;Parquet (*.parquet);;JSON (*.json *.ndjson);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQLite databases (*.db *.sqlite *.sqlite3);;All files (*)</source>
        <translation>SQLite 데이터베이스 (*.db *.sqlite *.sqlite3);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Select database file</source>
        <translation>데이터베이스 파일 선택</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unnamed)</source>
        <translation>(이름 없음)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>New connection %1</source>
        <extracomment>Default name of a newly added database connection; %1 is its number.</extracomment>
        <translation>새 연결 %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Delete connection?</source>
        <translation>연결을 삭제하시겠습니까?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Delete &apos;%1&apos;? This cannot be undone.</source>
        <translation>&apos;%1&apos;을(를) 삭제하시겠습니까? 이 작업은 되돌릴 수 없습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Saved changes (not yet written to disk — click OK to commit).</source>
        <translation>변경 내용을 저장했습니다(아직 디스크에 기록되지 않음 — 확정하려면 확인을 클릭하세요).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>✓ Connected successfully.</source>
        <translation>✓ 연결에 성공했습니다.</translation>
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
            <numerusform>저장된 데이터베이스 연결 &lt;b&gt;%n개 전체&lt;/b&gt;를 삭제하려고 합니다. 저장된 연결 파일이 지워집니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>You are about to remove &lt;b&gt;%n&lt;/b&gt; saved database connection(s) (was %1, now %2). The change writes immediately to disk.</source>
        <extracomment>%n = connections removed, %1 = count before, %2 = count after</extracomment>
        <translation>
            <numerusform>저장된 데이터베이스 연결 &lt;b&gt;%n개&lt;/b&gt;를 제거하려고 합니다(이전 %1개, 이후 %2개). 변경 내용은 즉시 디스크에 기록됩니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Confirm deletion</source>
        <translation>삭제 확인</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;b&gt;This cannot be undone.&lt;/b&gt; Continue?</source>
        <translation>&lt;b&gt;이 작업은 되돌릴 수 없습니다.&lt;/b&gt; 계속하시겠습니까?</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save failed</source>
        <translation>저장 실패</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not write %1</source>
        <translation>%1을(를) 쓸 수 없습니다</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>/path/to/your.db</source>
        <translation>/경로/데이터베이스.db</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Optional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc.</source>
        <translation>선택 사항: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000 등</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>:memory:    or    /path/to/file.duckdb    or    /path/to/file.csv    or    /path/to/file.parquet    or    s3://bucket/key</source>
        <translation>:memory:    또는    /경로/파일.duckdb    또는    /경로/파일.csv    또는    /경로/파일.parquet    또는    s3://bucket/key</translation>
    </message>
    <message>
        <source>:memory:    or    /path/to.duckdb    or    /path/to.csv    or    /path/to.parquet    or    s3://bucket/key</source>
        <translation type="vanished">:memory:    또는    /경로/파일.duckdb    또는    /경로/파일.csv    또는    /경로/파일.parquet    또는    s3://bucket/key</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>S3 only: region;access_key_id;secret;session_token  (leave empty for non-S3)</source>
        <translation>S3 전용: region;access_key_id;secret;session_token  (S3가 아니면 비워 두기)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>e.g. master, NotepatraTest, tempdb</source>
        <translation>예: master, NotepatraTest, tempdb</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>127.0.0.1   (or SERVER\INSTANCE for named instances)</source>
        <translation>127.0.0.1   (명명된 인스턴스는 SERVER\INSTANCE)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>sa   (leave empty for Windows Auth)</source>
        <translation>sa   (Windows 인증은 비워 두기)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (add Trusted_Connection=yes for Windows Auth)</source>
        <translation>DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   (Windows 인증은 Trusted_Connection=yes 추가)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. postgres, myapp_dev</source>
        <translation>예: postgres, myapp_dev</translation>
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
        <translation>예: postgres</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: sslmode=disable;connect_timeout=10  (use sslmode=require for production / managed PG)</source>
        <translation>선택 사항: sslmode=disable;connect_timeout=10  (프로덕션 / 관리형 PG에는 sslmode=require 사용)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>e.g. mysql, myapp_dev</source>
        <translation>예: mysql, myapp_dev</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>root</source>
        <translation>예: root</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Optional: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</source>
        <translation>선택 사항: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>paste from MSSQL_SA_PASSWORD in docker/sql-server-local.yml</source>
        <translation>docker/sql-server-local.yml의 MSSQL_SA_PASSWORD 값을 붙여넣기</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&lt;b&gt;SQL Server / ODBC driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; install Qt&apos;s ODBC plugin &lt;i&gt;and&lt;/i&gt; Microsoft&apos;s ODBC driver:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;SQL Server / ODBC 드라이버가 없습니다.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux (Debian/Ubuntu):&lt;/b&gt; Qt의 ODBC 플러그인&lt;i&gt;과&lt;/i&gt; Microsoft의 ODBC 드라이버를 설치하세요:&lt;br&gt;&lt;code&gt;sudo apt-get install libqt5sql5-odbc unixodbc-dev&lt;/code&gt;&lt;br&gt;&lt;code&gt;curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg&lt;/code&gt;&lt;br&gt;&lt;code&gt;sudo ACCEPT_EULA=Y apt-get install msodbcsql18&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew tap microsoft/mssql-release &amp;amp;&amp;amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; Qt에 이미 포함되어 있습니다 — Notepatra를 다시 시작하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;PostgreSQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;PostgreSQL 드라이버가 없습니다.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-psql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew install qt@5&lt;/code&gt;에 이미 포함되어 있습니다&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; Qt에 이미 포함되어 있습니다 — Notepatra를 다시 시작하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;MySQL driver is missing.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; already bundled with &lt;code&gt;brew install qt@5&lt;/code&gt;&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; already bundled with Qt — restart Notepatra.</source>
        <translation>&lt;b&gt;MySQL 드라이버가 없습니다.&lt;/b&gt;&lt;br&gt;&lt;b&gt;Linux:&lt;/b&gt; &lt;code&gt;sudo apt-get install libqt5sql5-mysql&lt;/code&gt;&lt;br&gt;&lt;b&gt;macOS:&lt;/b&gt; &lt;code&gt;brew install qt@5&lt;/code&gt;에 이미 포함되어 있습니다&lt;br&gt;&lt;b&gt;Windows:&lt;/b&gt; Qt에 이미 포함되어 있습니다 — Notepatra를 다시 시작하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;DuckDB isn&apos;t in this Lite build.&lt;/b&gt; Download the &lt;b&gt;Full&lt;/b&gt; release — Linux, macOS and Windows Full all bundle the DuckDB v1.1.3 engine next to the binary. (Developers can also build the Full flavor from source with &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;.)</source>
        <translation>&lt;b&gt;이 Lite 빌드에는 DuckDB가 없습니다.&lt;/b&gt; &lt;b&gt;Full&lt;/b&gt; 릴리스를 다운로드하세요 — Linux, macOS, Windows Full 빌드는 모두 바이너리 옆에 DuckDB v1.1.3 엔진을 포함합니다. (개발자는 &lt;code&gt;-DNOTEPATRA_FULL=ON&lt;/code&gt;으로 소스에서 Full 빌드를 만들 수도 있습니다.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;%1 plugin is not available on this system.&lt;/b&gt;</source>
        <translation>&lt;b&gt;이 시스템에서 %1 플러그인을 사용할 수 없습니다.&lt;/b&gt;</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for a local SQL Server, run &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt; to spin up a Docker container + seed a sample DB. Named instances (&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;) use the SQL Browser service — leave Port at &lt;i&gt;default&lt;/i&gt;. Windows Auth: clear Username + add &lt;code&gt;Trusted_Connection=yes&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;팁:&lt;/b&gt; 로컬 SQL Server의 경우 &lt;code&gt;bash scripts/sql-server-local-setup.sh&lt;/code&gt;를 실행하면 Docker 컨테이너를 띄우고 샘플 DB를 채웁니다. 명명된 인스턴스(&lt;code&gt;SERVER\SQLEXPRESS&lt;/code&gt;)는 SQL Browser 서비스를 사용하므로 포트를 &lt;i&gt;기본값&lt;/i&gt;으로 두세요. Windows 인증: 사용자 이름을 비우고 옵션에 &lt;code&gt;Trusted_Connection=yes&lt;/code&gt;를 추가하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for managed Postgres (RDS, Cloud SQL, Neon), add &lt;code&gt;sslmode=require&lt;/code&gt; in Options. For Unix-socket connections, leave Host empty and put the socket dir in Options as &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;.</source>
        <translation>&lt;b&gt;팁:&lt;/b&gt; 관리형 Postgres(RDS, Cloud SQL, Neon)는 옵션에 &lt;code&gt;sslmode=require&lt;/code&gt;를 추가하세요. Unix 소켓 연결은 호스트를 비우고 옵션에 소켓 디렉터리를 &lt;code&gt;host=/var/run/postgresql&lt;/code&gt;로 입력하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; for TLS-required servers (RDS, PlanetScale), add &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt; in Options. For Unix sockets, set Host to an empty string and add &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt; in Options.</source>
        <translation>&lt;b&gt;팁:&lt;/b&gt; TLS가 필요한 서버(RDS, PlanetScale)는 옵션에 &lt;code&gt;SSL_CA=/path/to/ca.pem&lt;/code&gt;을 추가하세요. Unix 소켓은 호스트를 빈 문자열로 두고 옵션에 &lt;code&gt;UNIX_SOCKET=/var/run/mysqld/mysqld.sock&lt;/code&gt;을 추가하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; SQLite is file-based — no host / port / credentials. Use &lt;b&gt;Browse…&lt;/b&gt; to pick the .db file. The file is created if it doesn&apos;t exist on first connect.</source>
        <translation>&lt;b&gt;팁:&lt;/b&gt; SQLite는 파일 기반입니다 — 호스트 / 포트 / 자격 증명이 없습니다. &lt;b&gt;찾아보기…&lt;/b&gt;로 .db 파일을 선택하세요. 파일이 없으면 처음 연결할 때 만들어집니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Tip:&lt;/b&gt; the Database field accepts &lt;code&gt;:memory:&lt;/code&gt;, a .duckdb file, or a path to CSV / Parquet / JSON / S3 — DuckDB reads them all directly. For S3 sources, fill Options with &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;.</source>
        <translation>&lt;b&gt;팁:&lt;/b&gt; 데이터베이스 필드에는 &lt;code&gt;:memory:&lt;/code&gt;, .duckdb 파일, 또는 CSV / Parquet / JSON / S3 경로를 입력할 수 있습니다 — DuckDB가 모두 직접 읽습니다. S3 원본은 옵션에 &lt;code&gt;region;access_key_id;secret;session_token&lt;/code&gt;을 입력하세요.</translation>
    </message>
</context>
<context>
    <name>DbTreeDialog</name>
    <message>
        <location filename="../src/dbtree.cpp" line="+282"/>
        <source>Database Browser</source>
        <translation>데이터베이스 브라우저</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Browse your saved database connections. Click a connection to load its tables (lazy — only fetched on click). Right-click a table for schema export, sampling, or quick queries.</source>
        <translation>저장된 데이터베이스 연결을 찾아봅니다. 연결을 클릭하면 테이블을 불러옵니다(지연 로드 — 클릭할 때만 가져옴). 테이블을 마우스 오른쪽 버튼으로 클릭하면 스키마 내보내기, 샘플링, 빠른 쿼리를 사용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Connection:</source>
        <translation>연결:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(no connections saved)</source>
        <translation>(저장된 연결 없음)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↻ Refresh</source>
        <translation>↻ 새로 고침</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Re-introspect the selected connection</source>
        <translation>선택한 연결을 다시 조회</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Filter:</source>
        <translation>필터:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>type to filter tables / columns</source>
        <translation>입력하여 테이블 / 열 필터링</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Object</source>
        <translation>개체</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Type</source>
        <translation>유형</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Detail</source>
        <translation>세부 정보</translation>
    </message>
    <message>
        <source>No DB connections saved. Add one in Tools → Database Connections.</source>
        <translation type="vanished">저장된 DB 연결이 없습니다. 도구 → 데이터베이스 연결에서 추가하세요.</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Click a connection to load its schema.</source>
        <translation>스키마를 불러오려면 연결을 클릭하세요.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+36"/>
        <source>(click to load)</source>
        <translation>(클릭하여 불러오기)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>✗ Connection &apos;%1&apos; not found</source>
        <translation>✗ &apos;%1&apos; 연결을 찾을 수 없습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Loading schema for %1 …</source>
        <translation>%1의 스키마를 불러오는 중 …</translation>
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
        <translation>(기본값)</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n tables</source>
        <translation>
            <numerusform>테이블 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>%n cols</source>
        <translation>
            <numerusform>열 %n개</numerusform>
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
        <translation>저장된 DB 연결이 없습니다. AI 패널의 데이터 행에 있는 연결 관리…에서 추가하세요.</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>(no tables)</source>
        <translation>(테이블 없음)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 connected — 0 tables</source>
        <translation>%1 연결됨 — 테이블 0개</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>%1 connected — %2 tables across %3 schemas</source>
        <translation>%1 연결됨 — 스키마 %3개에 테이블 %2개</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send schema to AI</source>
        <translation>스키마를 AI에 보내기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sample 10 rows (clipboard)</source>
        <translation>10개 행 샘플(클립보드)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy SELECT * (clipboard)</source>
        <translation>SELECT * 복사(클립보드)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ Schema for %1 pinned for next AI prompt</source>
        <translation>✓ %1의 스키마를 다음 AI 프롬프트용으로 고정했습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT … LIMIT 10 copied to clipboard</source>
        <translation>✓ SELECT … LIMIT 10을 클립보드에 복사했습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✓ SELECT * copied to clipboard</source>
        <translation>✓ SELECT *를 클립보드에 복사했습니다</translation>
    </message>
</context>
<context>
    <name>DiagramAiDialog</name>
    <message>
        <location filename="../src/diagram/diagram_ai_dialog.cpp" line="+66"/>
        <source>Generate diagram with AI</source>
        <translation>AI로 다이어그램 생성</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Model:</source>
        <translation>모델:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Describe the diagram you want:</source>
        <translation>원하는 다이어그램을 설명하세요:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>e.g. A user-login flow: enter credentials, validate, go to the dashboard on success or show an error and retry. Users are stored in a database.</source>
        <translation>예: 사용자 로그인 흐름: 자격 증명 입력, 유효성 검사, 성공하면 대시보드로 이동하고 실패하면 오류를 표시한 후 다시 시도. 사용자는 데이터베이스에 저장됩니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+47"/>
        <source>Generate</source>
        <translation>생성</translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Review — edit freely before inserting:</source>
        <translation>검토 — 삽입하기 전에 자유롭게 편집하세요:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generated .npd appears here for review.</source>
        <translation>생성된 .npd가 여기에 검토용으로 표시됩니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Insert</source>
        <translation>삽입</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Generating…</source>
        <translation>생성 중…</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Type a description first.</source>
        <translation>먼저 설명을 입력하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generating with the local model…</source>
        <translation>로컬 모델로 생성 중…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Generating with %1…</source>
        <translation>%1(으)로 생성 중…</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Review the .npd above, then Insert (or Generate again).</source>
        <translation>위의 .npd를 검토한 다음 삽입(또는 다시 생성)하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Generation failed: %1</source>
        <translation>생성 실패: %1</translation>
    </message>
</context>
<context>
    <name>DiagramEditor</name>
    <message>
        <location filename="../src/diagram/diagram_editor.cpp" line="+49"/>
        <source>New</source>
        <comment>menu button: new diagram from a template</comment>
        <translation>새로 만들기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Start a new diagram from a template</source>
        <translation>템플릿에서 새 다이어그램 시작</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Flow chart</source>
        <translation>순서도</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>ER diagram</source>
        <translation>ER 다이어그램</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>System design</source>
        <translation>시스템 설계</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Open</source>
        <comment>verb: open a diagram file</comment>
        <translation>열기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open a .npd diagram file</source>
        <translation>.npd 다이어그램 파일 열기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save the .npd source</source>
        <translation>.npd 소스 저장</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>AI Generate</source>
        <translation>AI 생성</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Describe a diagram in words; review the generated .npd before inserting</source>
        <translation>다이어그램을 말로 설명하세요. 삽입하기 전에 생성된 .npd를 검토할 수 있습니다</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+222"/>
        <source>Import Mermaid</source>
        <translation>Mermaid 가져오기</translation>
    </message>
    <message>
        <location line="-220"/>
        <source>Paste a Mermaid flowchart and convert it to .npd</source>
        <translation>Mermaid 순서도를 붙여넣어 .npd로 변환</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Export</source>
        <translation>내보내기</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Export the rendered diagram</source>
        <translation>렌더링된 다이어그램 내보내기</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fit</source>
        <comment>button: fit the diagram to the view</comment>
        <translation>맞춤</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fit the diagram to the view</source>
        <translation>다이어그램을 보기에 맞춤</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Help</source>
        <translation>도움말</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>How to create a diagram + .npd syntax (shapes, icons, arrows)</source>
        <translation>다이어그램 만드는 방법 + .npd 구문(도형, 아이콘, 화살표)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>New diagram</source>
        <translation>새 다이어그램</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Write .npd here — or pick New ▾ for a template.

node a (Start)
node b [Process]
a -&gt; b : go</source>
        <extracomment>The lines after the blank line are .npd source code: keep them unchanged.</extracomment>
        <translation>여기에 .npd를 작성하세요 — 또는 템플릿을 사용하려면 새로 만들기 ▾를 선택하세요.

node a (Start)
node b [Process]
a -&gt; b : go</translation>
    </message>
    <message>
        <location line="+73"/>
        <source>%1 · %2 · parsed clean</source>
        <extracomment>%1 = &quot;N node(s)&quot;, %2 = &quot;N edge(s)&quot;</extracomment>
        <translation>%1 · %2 · 구문 분석 오류 없음</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n node(s)</source>
        <translation>
            <numerusform>노드 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n edge(s)</source>
        <translation>
            <numerusform>연결선 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%1 · (%n node(s))</source>
        <extracomment>%1 is a .npd parse error (English; it is shared with the AI and MCP tools).</extracomment>
        <translation>
            <numerusform>%1 · (노드 %n개)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+4"/>
        <source>Open diagram</source>
        <translation>다이어그램 열기</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Notepatra diagram (*.npd);;All files (*)</source>
        <translation>Notepatra 다이어그램 (*.npd);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Could not read:
%1</source>
        <translation>읽을 수 없습니다:
%1</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+18"/>
        <source>Save diagram</source>
        <translation>다이어그램 저장</translation>
    </message>
    <message>
        <location line="-17"/>
        <source>Notepatra diagram (*.npd)</source>
        <translation>Notepatra 다이어그램 (*.npd)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Could not write:
%1</source>
        <translation>쓸 수 없습니다:
%1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write:
%1

%2</source>
        <translation>쓸 수 없습니다:
%1

%2</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Export diagram</source>
        <translation>다이어그램 내보내기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 (*.%2);;All files (*)</source>
        <extracomment>File-dialog filter; %1 is a format name such as PNG, %2 its extension.</extracomment>
        <translation>%1 (*.%2);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exported %1</source>
        <translation>%1(으)로 내보냈습니다</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a Mermaid flowchart, then Import:</source>
        <translation>Mermaid 순서도를 붙여넣은 다음 가져오기를 클릭하세요:</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Import</source>
        <translation>가져오기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to import.</source>
        <translation>가져올 내용이 없습니다.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Diagrams — how to create one</source>
        <translation>다이어그램 — 만드는 방법</translation>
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
&lt;h2&gt;다이어그램을 만드는 세 가지 방법&lt;/h2&gt;
&lt;ol&gt;
&lt;li&gt;&lt;b&gt;AI 생성&lt;/b&gt; — 클릭한 다음 원하는 내용을 평범한 문장으로 설명하고
    (&quot;유효성 검사가 있는 로그인 흐름, 사용자는 데이터베이스에 저장&quot;), 생성된
    다이어그램을 검토한 후 삽입하세요. &lt;i&gt;구문을 배울 필요가 없습니다.&lt;/i&gt;&lt;/li&gt;
&lt;li&gt;&lt;b&gt;새로 만들기&lt;/b&gt; — 순서도, ER 또는 시스템 템플릿에서 시작하여 수정하세요.&lt;/li&gt;
&lt;li&gt;왼쪽 창에 &lt;b&gt;.npd 작성&lt;/b&gt; — 입력하는 동안 오른쪽 캔버스가 업데이트됩니다.
    (이미 Mermaid 순서도가 있다면 &lt;b&gt;Mermaid 가져오기&lt;/b&gt;를 사용하세요.)&lt;/li&gt;
&lt;/ol&gt;

&lt;h3&gt;도형 — 노드를 둘러싼 외곽선&lt;/h3&gt;
&lt;pre&gt;node a (Start)          알약형 — 시작 / 끝
node b [Process]        상자 — 기본값
node c {Valid?}         마름모 — 판단
node d ([Users])        원통형 — 데이터베이스&lt;/pre&gt;

&lt;h3&gt;아이콘 — 풍부한 그림 기호&lt;/h3&gt;
&lt;pre&gt;icon db :database &quot;Users DB&quot;&lt;/pre&gt;
&lt;p&gt;아이콘 이름: &lt;code&gt;database, server, user, patient, hospital, document,
cloud, gear, table, process, decision, chart&lt;/code&gt;.&lt;/p&gt;

&lt;h3&gt;화살표 &amp;amp; 연결&lt;/h3&gt;
&lt;pre&gt;a -&amp;gt; b                  a에서 b로 가는 화살표
a -&amp;gt; b : yes            레이블이 있는 화살표(콜론 앞에 공백)
a &amp;lt;-&amp;gt; b : sync          양방향(레이블은 선택 사항)
a -.-&amp;gt; b                점선 — 비동기 / 선택 사항 / 최선 노력
a &amp;lt;.-&amp;gt; b                양방향 점선
a -&amp;gt; b -&amp;gt; c : ok        연결 — a에서 b, 그다음 b에서 c로. 레이블은 마지막 구간에 표시&lt;/pre&gt;
&lt;p&gt;색상은 연결 줄이 아니라 &lt;b&gt;node&lt;/b&gt; 줄에 지정합니다(아래 참조).&lt;/p&gt;

&lt;h3&gt;도형은 깔끔하게 — 세부 정보는 마우스 오버로&lt;/h3&gt;
&lt;pre&gt;node dash [Dashboard] :: &quot;Loads the saved session and open tabs&quot;&lt;/pre&gt;
&lt;p&gt;짧은 텍스트는 도형 안에 표시되고, 노드에 마우스를 올리면 전체 텍스트가 표시됩니다.&lt;/p&gt;

&lt;h3&gt;개별 기호에 색상 지정(선택 사항)&lt;/h3&gt;
&lt;pre&gt;node start (Start) green
node proc  [Process] #1565c0
node check {Valid?} orange
node err   [Error] red&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;도형 뒤에&lt;/b&gt; 색상을 추가하세요 — &lt;code&gt;#hex&lt;/code&gt; 값(&lt;code&gt;#1565c0&lt;/code&gt;)
또는 일반적인 이름(green, blue, orange, red, teal, purple…)을 사용할 수 있습니다. &lt;b&gt;밝은&lt;/b&gt; 팔레트
(paper, slate)에서는 노드가 &lt;b&gt;옅게 착색&lt;/b&gt;됩니다: 색상의 연한 바탕, 원래 강도의
테두리, 일반적인 어두운 텍스트. &lt;b&gt;어두운&lt;/b&gt; 팔레트에서는 노드가 단색으로 채워지고
텍스트 대비가 자동으로 조정됩니다. 어느 쪽이든 읽기 쉽게 유지됩니다. 색상이 없는 노드는
다이어그램 &lt;b&gt;팔레트&lt;/b&gt;를 따르므로, 모두 색상 없이 두면 깔끔한 단색 모양이 됩니다.&lt;/p&gt;
&lt;p&gt;색상은 &lt;b&gt;모든 노드 유형과 모든 다이어그램&lt;/b&gt;에서 동작합니다 — 상자, 알약형, 판단,
데이터베이스 원통형(&lt;code&gt;node t ([Table]) green&lt;/code&gt;)과 아이콘
(&lt;code&gt;icon db :database &quot;DB&quot; #1565c0&lt;/code&gt;) 모두 순서도, ER &lt;em&gt;및&lt;/em&gt; 시스템 다이어그램에서 똑같이 사용할 수 있습니다.
색상은 도형 뒤, &lt;code&gt;::&lt;/code&gt; 마우스 오버 텍스트 앞에 씁니다.&lt;/p&gt;

&lt;h3&gt;그룹, 주석, 설명&lt;/h3&gt;
&lt;pre&gt;group &quot;Edge tier&quot; : cdn api      해당 노드 뒤에 레이블이 있는 컨테이너를 그림
note api &quot;Rate-limited to 100 rps&quot;   노드 옆에 고정된 작은 카드
legend dashed &quot;async&quot;            범례 행 — 점선 견본
legend #cc785c &quot;hot path&quot;        범례 행 — 색상 견본&lt;/pre&gt;
&lt;p&gt;&lt;code&gt;group&lt;/code&gt;의 모든 ID는 실제 노드여야 하며, 노드는
&lt;b&gt;하나의&lt;/b&gt; 그룹에만 속할 수 있습니다. 범례 상자는 &lt;code&gt;legend&lt;/code&gt; 줄을
하나 이상 작성한 경우에만 표시됩니다.&lt;/p&gt;

&lt;h3&gt;제목, 방향, 팔레트, 캡션&lt;/h3&gt;
&lt;pre&gt;diagram flow            flow | er | system
title &quot;User Login&quot;
direction LR            TB (위에서 아래, 기본값) | LR (왼쪽에서 오른쪽)
palette auto            auto | paper | slate | clay | ocean | forest | mono | default
textbox &quot;A caption shown under the diagram.&quot;&lt;/pre&gt;
&lt;p&gt;&lt;b&gt;auto&lt;/b&gt;(팔레트 줄을 쓰지 않을 때의 기본값)는 앱 테마를 따릅니다:
밝은 테마에서는 밝은 &lt;b&gt;paper&lt;/b&gt; 팔레트, 어두운 테마에서는 어두운 &lt;b&gt;default&lt;/b&gt; 팔레트를
사용합니다. &lt;b&gt;paper&lt;/b&gt;와 &lt;b&gt;slate&lt;/b&gt;는 밝은 팔레트이고 나머지는 어두운 팔레트입니다.&lt;/p&gt;

&lt;h3&gt;캔버스 &amp;amp; 내보내기&lt;/h3&gt;
&lt;p&gt;끌어서 이동하고, 스크롤하여 확대/축소하고, 두 번 클릭하여 맞춥니다. 렌더링된 다이어그램은
&lt;b&gt;내보내기&lt;/b&gt; 버튼으로 내보냅니다 — 모든 빌드에서 &lt;b&gt;PNG, JPEG, PDF&lt;/b&gt;를 지원하며,
Qt에 Svg 모듈 / WebP 이미지 플러그인이 있으면 &lt;b&gt;SVG, HTML, WebP&lt;/b&gt;도 지원합니다.
메뉴에는 이 빌드에서 실제로 쓸 수 있는 형식만 표시됩니다.&lt;/p&gt;

&lt;h3&gt;전체 예제&lt;/h3&gt;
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
        <translation>다이어그램 미리 보기 — 왼쪽에 .npd를 입력하세요</translation>
    </message>
</context>
<context>
    <name>DuckDb</name>
    <message>
        <location filename="../src/ai_tools.cpp" line="+2032"/>
        <source>an approved change from the AI assistant</source>
        <translation>AI 어시스턴트의 승인된 변경</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>a query from the AI assistant</source>
        <translation>AI 어시스턴트의 쿼리</translation>
    </message>
    <message>
        <location filename="../src/dbconnections.cpp" line="-894"/>
        <source>a table listing</source>
        <translation>테이블 목록 조회</translation>
    </message>
    <message>
        <location filename="../src/dbtree.cpp" line="-343"/>
        <source>the database tree</source>
        <translation>데이터베이스 트리</translation>
    </message>
    <message>
        <location filename="../src/duckdb_client.cpp" line="+97"/>
        <source>DuckDB, which %1 is using to run statements with writes allowed</source>
        <translation>%1이(가) 쓰기가 허용된 문을 실행하는 데 사용 중인 DuckDB</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>DuckDB, which %1 is using</source>
        <translation>%1이(가) 사용 중인 DuckDB</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>DuckDB, which %1 is waiting to use for statements with writes allowed</source>
        <translation>%1이(가) 쓰기가 허용된 문을 위해 사용하려고 기다리는 DuckDB</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+144"/>
        <location line="+149"/>
        <source>another query</source>
        <translation>다른 쿼리</translation>
    </message>
    <message>
        <location line="-158"/>
        <source>the database file, which %1 is using</source>
        <translation>%1이(가) 사용 중인 데이터베이스 파일</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>the database file, which %1 is waiting to write to</source>
        <translation>%1이(가) 쓰려고 기다리는 데이터베이스 파일</translation>
    </message>
    <message>
        <location filename="../src/mcp_host_control.cpp" line="+755"/>
        <location line="+81"/>
        <location line="+36"/>
        <location line="+36"/>
        <location line="+224"/>
        <source>a query from an MCP client</source>
        <translation>MCP 클라이언트의 쿼리</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>a change approved for an MCP client</source>
        <translation>MCP 클라이언트를 위해 승인된 변경</translation>
    </message>
    <message>
        <location filename="../src/sql_notebook.cpp" line="+587"/>
        <source>the SQL notebook</source>
        <translation>SQL 노트북</translation>
    </message>
</context>
<context>
    <name>EditPlanList</name>
    <message>
        <location filename="../src/edit_plan.cpp" line="+375"/>
        <source>Apply All</source>
        <translation>모두 적용</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write every file in the plan to disk</source>
        <translation>계획의 모든 파일을 디스크에 쓰기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Apply Selected</source>
        <translation>선택 항목 적용</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write only checked files</source>
        <translation>선택한 파일만 쓰기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reject All</source>
        <translation>모두 거절</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard the plan without writing any files</source>
        <translation>파일을 쓰지 않고 계획 버리기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>↶ Undo apply</source>
        <translation>↶ 적용 취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Restore the files from the last Apply to their previous content</source>
        <translation>마지막 적용으로 변경된 파일을 이전 내용으로 복원</translation>
    </message>
</context>
<context>
    <name>EditPlanRow</name>
    <message>
        <location line="-190"/>
        <source>Include in Apply Selected</source>
        <translation>선택 항목 적용에 포함</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>✓ applied</source>
        <translation>✓ 적용됨</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Diff</source>
        <translation>차이</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show before/after preview</source>
        <translation>변경 전/후 미리 보기 표시</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove this edit from the plan</source>
        <translation>계획에서 이 편집 제거</translation>
    </message>
</context>
<context>
    <name>Editor</name>
    <message>
        <location filename="../src/editor.cpp" line="+338"/>
        <source>%1 px, %2 px</source>
        <extracomment>Crosshair readout: %1 = x, %2 = y position in pixels</extracomment>
        <translation>%1px, %2px</translation>
    </message>
    <message numerus="yes">
        <location line="+530"/>
        <source>%1 cannot store %n character(s) in this document, starting on line %2: %3. Saving in %1 would replace them with &apos;?&apos;. Keep the file in UTF-8 instead (Encoding &gt; Convert to &gt; UTF-8).</source>
        <extracomment>%1 = encoding name, %2 = line number, %3 = the characters with their code points.</extracomment>
        <translation>
            <numerusform>%1 인코딩으로는 이 문서의 문자 %n개(%2번째 줄부터)를 저장할 수 없습니다: %3. %1(으)로 저장하면 이 문자들이 &apos;?&apos;로 바뀝니다. 대신 파일을 UTF-8로 유지하세요(인코딩 &gt; 다음으로 변환 &gt; UTF-8).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+888"/>
        <source>Select a hex code such as 1F525, or one character.</source>
        <translation>1F525 같은 16진수 코드나 문자 하나를 선택하세요.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type a hex code such as 1F525 before the caret first.</source>
        <translation>먼저 커서 앞에 1F525 같은 16진수 코드를 입력하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a surrogate code point, not a character.</source>
        <translation>%1은(는) 서로게이트 코드 포인트이며 문자가 아닙니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a noncharacter and cannot be inserted.</source>
        <translation>%1은(는) 비문자이므로 삽입할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>U+0000 (NUL) cannot be inserted.</source>
        <translation>U+0000(NUL)은 삽입할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is a control character and is not inserted this way.</source>
        <translation>%1은(는) 제어 문자이므로 이 방법으로는 삽입되지 않습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unicode ends at U+10FFFF.</source>
        <translation>Unicode는 U+10FFFF까지입니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is not an assigned character.</source>
        <translation>%1에는 할당된 문자가 없습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The document is read-only.</source>
        <translation>문서가 읽기 전용입니다.</translation>
    </message>
    <message>
        <location line="+533"/>
        <source>&quot;%1&quot; was not opened: %2 GB exceeds your %3 GB memory limit. Raise it in Preferences → Editing → Large files, then open the file again.</source>
        <translation>&quot;%1&quot;을(를) 열지 않았습니다: %2 GB가 메모리 한도 %3 GB를 초과합니다. 환경 설정 → 편집 → 대용량 파일에서 한도를 높인 다음 파일을 다시 여세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+22"/>
        <source>Large file</source>
        <translation>대용량 파일</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>&quot;%1&quot; is %2 GB, larger than your %3 GB memory limit.

Notepatra can open it, but loading needs roughly that much free RAM and may be slow or fail on a low-memory system. You can raise the limit in Preferences → Editing → Large files.

Open it anyway?</source>
        <translation>&quot;%1&quot;은(는) %2 GB로, 메모리 한도 %3 GB보다 큽니다.

Notepatra에서 열 수 있지만, 불러오려면 그만큼의 여유 RAM이 필요하며 메모리가 적은 시스템에서는 느리거나 실패할 수 있습니다. 환경 설정 → 편집 → 대용량 파일에서 한도를 높일 수 있습니다.

그래도 여시겠습니까?</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>&quot;%1&quot;: %2</source>
        <translation>&quot;%1&quot;: %2</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Error</source>
        <translation>오류</translation>
    </message>
    <message>
        <location line="+669"/>
        <source>Unknown encoding</source>
        <translation>알 수 없는 인코딩</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not find a codec for %1. Falling back to UTF-8.</source>
        <translation>%1의 코덱을 찾을 수 없습니다. UTF-8로 대체합니다.</translation>
    </message>
    <message>
        <location line="+198"/>
        <source>Pixel rulers</source>
        <translation>픽셀 눈금자</translation>
    </message>
    <message>
        <location line="+614"/>
        <source>&amp;Undo</source>
        <translation>실행 취소(&amp;U)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Redo</source>
        <translation>다시 실행(&amp;R)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cu&amp;t</source>
        <translation>잘라내기(&amp;T)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>복사(&amp;C)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Paste</source>
        <translation>붙여넣기(&amp;P)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Emoji &amp;&amp; &amp;Symbols...</source>
        <translation>이모지 &amp;&amp; 기호(&amp;S)...</translation>
    </message>
    <message>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation type="vanished">이모지 &amp;&amp; 기호(&amp;S)...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select &amp;All</source>
        <translation>모두 선택(&amp;A)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Toggle &amp;Line Comment  (no syntax for %1)</source>
        <translation>줄 주석 전환(&amp;L)  (%1에 대한 구문 없음)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment  (%1)</source>
        <translation>줄 주석 전환(&amp;L)  (%1)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Toggle &amp;Block Comment  (no syntax for %1)</source>
        <translation>블록 주석 전환(&amp;B)  (%1에 대한 구문 없음)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Block Comment  (%1 %2)</source>
        <translation>블록 주석 전환(&amp;B)  (%1 %2)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Comm&amp;ent Line</source>
        <translation>줄 주석 처리(&amp;E)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>U&amp;ncomment Line</source>
        <translation>줄 주석 해제(&amp;N)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>블록 주석 해제(&amp;O)</translation>
    </message>
    <message>
        <source>&amp;Comment Line</source>
        <translation type="vanished">줄 주석 처리(&amp;C)</translation>
    </message>
    <message>
        <source>&amp;Uncomment Line</source>
        <translation type="vanished">줄 주석 해제(&amp;U)</translation>
    </message>
    <message>
        <location line="-4"/>
        <source>Co&amp;mment Block</source>
        <translation>블록 주석 처리(&amp;M)</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">블록 주석 해제(&amp;C)</translation>
    </message>
    <message>
        <location line="-1574"/>
        <source>Opening &quot;%1&quot; takes about %2 of memory, and %3 is free right now. The system may slow down or close other programs.

Open it anyway?</source>
        <translation>&quot;%1&quot;을(를) 열려면 약 %2의 메모리가 필요하지만 지금 사용 가능한 메모리는 %3입니다. 시스템이 느려지거나 다른 프로그램이 종료될 수 있습니다.

그래도 여시겠습니까?</translation>
    </message>
    <message>
        <location line="+505"/>
        <source>Format JSON</source>
        <translation>JSON 서식 지정</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pretty-print the JSON into short, editable lines. The file changes only when you save.</source>
        <translation>JSON을 짧고 편집 가능한 줄로 서식을 지정합니다. 파일은 저장할 때만 바뀝니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Edit anyway</source>
        <translation>그래도 편집</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the long lines whole and allow editing. The editor may stop responding for a long time.</source>
        <translation>긴 줄을 자르지 않고 표시하고 편집을 허용합니다. 편집기가 오랫동안 응답하지 않을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Formatting the JSON...</source>
        <translation>JSON 서식 지정 중...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The JSON was not formatted: %1</source>
        <translation>JSON 서식을 지정하지 못했습니다: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This file has a %1 line. Editing it would be very slow, so it is shown read-only, cut into short lines.</source>
        <translation>이 파일에는 %1 크기의 줄이 있습니다. 편집하면 매우 느려지므로 읽기 전용으로, 짧은 줄로 나누어 표시합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The cuts are only on screen: saving and copying keep the file&apos;s own text. Search does not find text that runs across a cut.</source>
        <translation>나눔은 화면에만 있습니다. 저장하거나 복사하면 파일 원래의 텍스트가 유지됩니다. 나눔을 가로지르는 텍스트는 검색되지 않습니다.</translation>
    </message>
</context>
<context>
    <name>EmojiPicker</name>
    <message>
        <location filename="../src/emoji_picker.cpp" line="+320"/>
        <source>Recent</source>
        <translation>최근 사용</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Smileys</source>
        <translation>스마일리</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>People</source>
        <translation>사람</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Animals &amp; Nature</source>
        <translation>동물 및 자연</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Food &amp; Drink</source>
        <translation>음식 및 음료</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Travel &amp; Places</source>
        <translation>여행 및 장소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activities</source>
        <translation>활동</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Objects</source>
        <translation>사물</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Symbols</source>
        <translation>기호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Flags</source>
        <translation>깃발</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+20"/>
        <source>Characters</source>
        <translation>문자</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Punctuation</source>
        <translation>문장 부호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Spaces and joiners</source>
        <translation>공백 및 결합자</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Arrows</source>
        <translation>화살표</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Math</source>
        <translation>수학</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Currency</source>
        <translation>통화</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Devanagari</source>
        <translation>데바나가리</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Box drawing</source>
        <translation>괘선</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Shapes and marks</source>
        <translation>도형 및 표시</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+1"/>
        <source>Search emoji and symbols</source>
        <translation>이모지 및 기호 검색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Categories</source>
        <translation>범주</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>No skin tone</source>
        <translation>피부톤 없음</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Light skin tone</source>
        <translation>밝은 피부톤</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-light skin tone</source>
        <translation>약간 밝은 피부톤</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Medium skin tone</source>
        <translation>중간 피부톤</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Medium-dark skin tone</source>
        <translation>약간 어두운 피부톤</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dark skin tone</source>
        <translation>어두운 피부톤</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Enter or click: insert. Shift+Enter or Shift+click: insert and stay open. Ctrl+PgDn / Ctrl+PgUp: next or previous category.</source>
        <translation>Enter 또는 클릭: 삽입. Shift+Enter 또는 Shift+click: 삽입하고 열어 둠. Ctrl+PgDn / Ctrl+PgUp: 다음 또는 이전 범주.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Install a colour emoji font to see these in colour.</source>
        <translation>컬러로 보려면 컬러 이모지 글꼴을 설치하세요.</translation>
    </message>
    <message>
        <location line="+178"/>
        <source>No matches</source>
        <translation>일치 항목 없음</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing inserted yet</source>
        <translation>아직 삽입한 항목 없음</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>The editor this was opened for is closed.</source>
        <translation>삽입 대상 편집기가 닫혔습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The document is read-only.</source>
        <translation>문서가 읽기 전용입니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This field is read-only.</source>
        <translation>이 필드는 읽기 전용입니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This does not fit in the field.</source>
        <translation>필드에 들어가지 않습니다.</translation>
    </message>
</context>
<context>
    <name>FileExplorer</name>
    <message>
        <location filename="../src/fileexplorer.cpp" line="+197"/>
        <source>Hide &quot;%1&quot;</source>
        <translation>&quot;%1&quot; 숨기기</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Show hidden (%1)</source>
        <translation>숨김 항목 표시(%1)</translation>
    </message>
</context>
<context>
    <name>FindReplaceDialog</name>
    <message>
        <location filename="../src/findreplace.cpp" line="+271"/>
        <source>Find / Replace</source>
        <translation>찾기 / 바꾸기</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Find</source>
        <translation>찾기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>바꾸기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files</source>
        <translation>파일에서 찾기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Mark</source>
        <translation>표시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to</source>
        <translation>이동</translation>
    </message>
    <message>
        <location line="+33"/>
        <location line="+108"/>
        <location line="+98"/>
        <location line="+68"/>
        <source>Find what:</source>
        <translation>찾을 내용:</translation>
    </message>
    <message>
        <location line="-260"/>
        <location line="+113"/>
        <source>Match &amp;case</source>
        <translation>대/소문자 구분(&amp;C)</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Match &amp;whole word only</source>
        <translation>단어 단위로(&amp;W)</translation>
    </message>
    <message>
        <location line="-112"/>
        <location line="+113"/>
        <source>Wra&amp;p around</source>
        <translation>순환 검색(&amp;P)</translation>
    </message>
    <message>
        <location line="-105"/>
        <location line="+113"/>
        <source>Search Mode</source>
        <translation>검색 모드</translation>
    </message>
    <message>
        <source>&amp;Normal</source>
        <translation type="vanished">일반(&amp;N)</translation>
    </message>
    <message>
        <location line="-109"/>
        <source>E&amp;xtended (\n, \r, \t, \0, \x...)</source>
        <translation>확장(&amp;X) (\n, \r, \t, \0, \x...)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Regular &amp;expression</source>
        <translation>정규식(&amp;E)</translation>
    </message>
    <message>
        <source>. matches &amp;newline</source>
        <translation type="vanished">. 이 줄 바꿈과 일치(&amp;N)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Direction</source>
        <translation>방향</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Up</source>
        <translation>위로(&amp;U)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Down</source>
        <translation>아래로(&amp;D)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>In se&amp;lection</source>
        <translation>선택 영역에서(&amp;L)</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+88"/>
        <source>Find &amp;Next</source>
        <translation>다음 찾기(&amp;N)</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Find Pre&amp;vious</source>
        <translation>이전 찾기(&amp;V)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Coun&amp;t</source>
        <translation>개수 세기(&amp;T)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in Current</source>
        <translation>현재 문서에서 모두 찾기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find All in All &amp;Opened</source>
        <translation>열린 모든 문서에서 모두 찾기(&amp;O)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+87"/>
        <location line="+92"/>
        <location line="+47"/>
        <location line="+47"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="-230"/>
        <source>Replace with:</source>
        <translation>바꿀 내용:</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Normal</source>
        <translation>일반</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Extended</source>
        <translation>확장</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+94"/>
        <location line="+48"/>
        <source>Regex</source>
        <translation>정규식</translation>
    </message>
    <message>
        <location line="-136"/>
        <source>In selection</source>
        <translation>선택 영역에서</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Replace</source>
        <translation>바꾸기(&amp;R)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace &amp;All</source>
        <translation>모두 바꾸기(&amp;A)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace All in All &amp;Opened</source>
        <translation>열린 모든 문서에서 모두 바꾸기(&amp;O)</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Directory:</source>
        <translation>디렉터리:</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Filters:</source>
        <translation>필터:</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+48"/>
        <source>Match case</source>
        <translation>대/소문자 구분</translation>
    </message>
    <message>
        <location line="-47"/>
        <location line="+48"/>
        <source>Whole word</source>
        <translation>단어 단위로</translation>
    </message>
    <message>
        <location line="-46"/>
        <source>In all sub-folders</source>
        <translation>모든 하위 폴더에서</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hidden folders</source>
        <translation>숨김 폴더</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Find All</source>
        <translation>모두 찾기</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Select Directory</source>
        <translation>디렉터리 선택</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Purge for each search</source>
        <translation>검색할 때마다 지우기</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Mark All</source>
        <translation>모두 표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clear All Marks</source>
        <translation>모든 표시 지우기</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>All marks cleared</source>
        <translation>모든 표시를 지웠습니다</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Line</source>
        <translation>줄</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Offset</source>
        <translation>오프셋</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Enter line number or byte offset...</source>
        <translation>줄 번호 또는 바이트 오프셋 입력...</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Go</source>
        <translation>이동</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Enter a whole number of 1 or more</source>
        <translation>1 이상의 정수를 입력하세요</translation>
    </message>
    <message>
        <location line="+62"/>
        <location line="+194"/>
        <source>No editor tab active</source>
        <translation>활성 편집기 탭이 없습니다</translation>
    </message>
    <message>
        <location line="-189"/>
        <source>Type something to find</source>
        <translation>찾을 내용을 입력하세요</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Found: &quot;%1&quot;</source>
        <translation>찾음: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Reached end of document — &quot;%1&quot; not found further</source>
        <translation>문서 끝에 도달했습니다 — 더 이상 &quot;%1&quot;을(를) 찾을 수 없습니다</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — &quot;%1&quot; not found further</source>
        <translation>문서 처음에 도달했습니다 — 더 이상 &quot;%1&quot;을(를) 찾을 수 없습니다</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Reached end of document — press Find Next again to wrap to top</source>
        <translation>문서 끝에 도달했습니다 — 처음부터 계속하려면 다음 찾기를 다시 누르세요</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reached start of document — press Find Previous again to wrap to bottom</source>
        <translation>문서 처음에 도달했습니다 — 끝에서부터 계속하려면 이전 찾기를 다시 누르세요</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Search wrapped — resumed from top: &quot;%1&quot;</source>
        <translation>검색 순환 — 처음부터 다시 시작: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Search wrapped — resumed from bottom: &quot;%1&quot;</source>
        <translation>검색 순환 — 끝에서부터 다시 시작: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Not found anywhere: &quot;%1&quot;</source>
        <translation>어디에서도 찾을 수 없음: &quot;%1&quot;</translation>
    </message>
    <message numerus="yes">
        <location line="+456"/>
        <source>Marked first %1 of %n occurrence(s) — capped for performance on large files</source>
        <translation>
            <numerusform>%n개 항목 중 처음 %1개를 표시했습니다 — 대용량 파일의 성능을 위해 제한됨</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>Marked %n occurrence(s)</source>
        <translation>
            <numerusform>%n개 항목을 표시했습니다</numerusform>
        </translation>
    </message>
    <message>
        <source>Count: %1 match(es) for &quot;%2&quot;</source>
        <translation type="vanished">개수: &quot;%2&quot;에 대해 %1개 일치</translation>
    </message>
    <message>
        <location line="-418"/>
        <source>Untitled</source>
        <translation>제목 없음</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>Find All in Current Document: %n hit(s)</source>
        <translation>
            <numerusform>현재 문서에서 모두 찾기: %n개 발견</numerusform>
        </translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Find All in All Opened: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>열린 모든 문서에서 모두 찾기: %2에서 %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <location line="+290"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n개 발견</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-289"/>
        <location line="+195"/>
        <location line="+95"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>파일 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="-97"/>
        <source>Replace All in Opened: %1 across %2</source>
        <comment>%1 = N occurrence(s), %2 = M file(s)</comment>
        <translation>열린 문서에서 모두 바꾸기: %2에서 %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n occurrence(s)</source>
        <translation>
            <numerusform>%n개 항목</numerusform>
        </translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Find in Files: %1 in %2</source>
        <comment>%1 = N hit(s), %2 = M file(s)</comment>
        <translation>파일에서 찾기: %2에서 %1</translation>
    </message>
    <message>
        <location line="-205"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — next match selected</source>
        <translation>1개 항목을 바꿨습니다 — 다음 일치 항목을 선택했습니다</translation>
    </message>
    <message>
        <location line="-704"/>
        <source>No&amp;rmal</source>
        <translation>일반(&amp;R)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>. matches newl&amp;ine</source>
        <translation>. 문자가 줄 바꿈과 일치(&amp;I)</translation>
    </message>
    <message numerus="yes">
        <location line="+489"/>
        <source>Count: %n match(es) for &quot;%1&quot;</source>
        <translation>
            <numerusform>개수: &quot;%1&quot;에 대해 %n개 일치</numerusform>
        </translation>
    </message>
    <message>
        <location line="+161"/>
        <source>This match depends on the text around it and cannot be replaced on its own; use Replace All</source>
        <translation>이 일치 항목은 주변 텍스트에 따라 달라지므로 단독으로 바꿀 수 없습니다. 모두 바꾸기를 사용하세요</translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+31"/>
        <source>Replaced 1 occurrence — no further matches</source>
        <translation>1개 항목을 바꿨습니다 — 더 이상 일치 항목이 없습니다</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Next match selected — press Replace again to replace it</source>
        <translation>다음 일치 항목을 선택했습니다 — 바꾸려면 바꾸기를 다시 누르세요</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+31"/>
        <source>Not found: &quot;%1&quot;</source>
        <translation>찾을 수 없음: &quot;%1&quot;</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Replace All: 0 occurrences replaced</source>
        <translation>모두 바꾸기: 0개 항목을 바꿨습니다</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Replace All: %n occurrence(s) replaced</source>
        <translation>
            <numerusform>모두 바꾸기: %n개 항목을 바꿨습니다</numerusform>
        </translation>
    </message>
    <message>
        <location line="+131"/>
        <source>Find in Files: 0 hits for &quot;%1&quot;</source>
        <translation>파일에서 찾기: &quot;%1&quot;에 대해 0개 발견</translation>
    </message>
    <message>
        <source>Marked first %1 of %2 occurrence(s) — capped for performance on large files</source>
        <translation type="vanished">%2개 항목 중 처음 %1개를 표시했습니다 — 대용량 파일의 성능을 위해 제한됨</translation>
    </message>
    <message>
        <source>Marked %1 occurrence(s)</source>
        <translation type="vanished">%1개 항목을 표시했습니다</translation>
    </message>
</context>
<context>
    <name>FontPackDialog</name>
    <message>
        <location filename="../src/fontpack_dialog.cpp" line="+23"/>
        <source>Code · Monospace</source>
        <translation>코드 · 고정 폭</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>UI · Sans-serif</source>
        <translation>UI · 산세리프</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Serif · Prose</source>
        <translation>세리프 · 본문</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Display · Distinctive</source>
        <translation>디스플레이 · 개성 있는</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Regular</source>
        <translation>보통</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bold</source>
        <translation>굵게</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Italic</source>
        <translation>기울임꼴</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Manage Fonts</source>
        <translation>글꼴 관리</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;b&gt;Notepatra Font Pack&lt;/b&gt; — install premium open-source fonts on demand. Files are downloaded to &lt;code&gt;%1&lt;/code&gt; and registered with Qt immediately (no restart needed). All fonts are SIL OFL 1.1, Apache 2.0, or MIT — redistributable and royalty-free.</source>
        <translation>&lt;b&gt;Notepatra 글꼴 팩&lt;/b&gt; — 고급 오픈 소스 글꼴을 필요할 때 설치합니다. 파일은 &lt;code&gt;%1&lt;/code&gt;에 다운로드되고 즉시 Qt에 등록됩니다(다시 시작할 필요 없음). 모든 글꼴은 SIL OFL 1.1, Apache 2.0 또는 MIT 라이선스로, 재배포 가능하며 로열티가 없습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Font</source>
        <translation>글꼴</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Variant</source>
        <translation>변형</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Size</source>
        <translation>크기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>License</source>
        <translation>라이선스</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Origin</source>
        <translation>출처</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>상태</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Select all</source>
        <translation>모두 선택</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select none</source>
        <translation>선택 해제</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Remove selected</source>
        <translation>선택 항목 제거</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Install selected</source>
        <translation>선택 항목 설치</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+58"/>
        <source>Installed</source>
        <translation>설치됨</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Not installed</source>
        <translation>설치 안 됨</translation>
    </message>
    <message>
        <location line="+44"/>
        <location line="+26"/>
        <source>No fonts selected</source>
        <translation>선택한 글꼴 없음</translation>
    </message>
    <message>
        <location line="-25"/>
        <source>Tick the fonts you want to install, then click Install.</source>
        <translation>설치할 글꼴을 선택한 다음 설치를 클릭하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Selected fonts are already installed.</source>
        <translation>선택한 글꼴이 이미 설치되어 있습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Downloading %n font(s)…</source>
        <translation>
            <numerusform>글꼴 %n개 다운로드 중…</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+19"/>
        <source>Removed %n font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation>
            <numerusform>글꼴 %n개를 제거했습니다. 현재 표시된 텍스트는 Notepatra를 다시 시작할 때까지 이전 글꼴을 유지합니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+33"/>
        <source>Done — installed %n font(s).</source>
        <translation>
            <numerusform>완료 — 글꼴 %n개를 설치했습니다.</numerusform>
        </translation>
    </message>
    <message>
        <source>Downloading %1 font(s)…</source>
        <translation type="vanished">글꼴 %1개 다운로드 중…</translation>
    </message>
    <message>
        <location line="-44"/>
        <source>Tick the fonts you want to remove, then click Remove.</source>
        <translation>제거할 글꼴을 선택한 다음 제거를 클릭하세요.</translation>
    </message>
    <message>
        <source>Removed %1 font(s). Currently-rendered text keeps the previous family until you restart Notepatra.</source>
        <translation type="vanished">글꼴 %1개를 제거했습니다. 현재 표시된 텍스트는 Notepatra를 다시 시작할 때까지 이전 글꼴을 유지합니다.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Downloading %1 %2 — %3 / %4</source>
        <translation>%1 %2 다운로드 중 — %3 / %4</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Failed: %1 %2 — %3</source>
        <translation>실패: %1 %2 — %3</translation>
    </message>
    <message>
        <source>Done — installed %1 font(s).</source>
        <translation type="vanished">완료 — 글꼴 %1개를 설치했습니다.</translation>
    </message>
</context>
<context>
    <name>FormatterPanel</name>
    <message>
        <location filename="../src/fmtpanel.cpp" line="+149"/>
        <source>Show Diff</source>
        <translation>차이 보기</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Open a side-by-side compare of the last action&apos;s input vs output</source>
        <translation>마지막 작업의 입력과 출력을 나란히 비교</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No transformation recorded yet — click Format / Fix / AI Fix first</source>
        <translation>아직 기록된 변환이 없습니다 — 먼저 서식 / 수정 / AI 수정을 클릭하세요</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Diff: %1</source>
        <translation>차이: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy Output</source>
        <translation>출력 복사</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>복사할 내용이 없습니다 — 패널이 비어 있습니다</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copied %1 chars to clipboard</source>
        <translation>%1자를 클립보드에 복사했습니다</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Paste content into the panel below, then click a button above</source>
        <translation>아래 패널에 내용을 붙여넣은 다음 위의 버튼을 클릭하세요</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Session log</source>
        <translation>세션 로그</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>Loaded %1 chars, %2 lines — click a button to transform</source>
        <translation>%1자, %2줄을 불러왔습니다 — 변환하려면 버튼을 클릭하세요</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Empty input — paste content into the panel below first</source>
        <translation>입력이 비어 있습니다 — 먼저 아래 패널에 내용을 붙여넣으세요</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Running %1 on %2 chars...</source>
        <extracomment>%1 is the action (button) name, %2 a character count.</extracomment>
        <translation>%2자에 %1 실행 중...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Failed: %1 — %2</source>
        <translation>실패: %1 — %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Failed: %1 (unknown error)</source>
        <translation>실패: %1(알 수 없는 오류)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Not changed: %1 — %2</source>
        <translation>변경 없음: %1 — %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>not changed: %1</source>
        <translation>변경 없음: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Failed: %1 returned empty output</source>
        <translation>실패: %1이(가) 빈 출력을 반환했습니다</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Done: %1 — %2</source>
        <translation>완료: %1 — %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Done: %1 — %2 chars, %3 lines (%4). Click Show Diff to see changes.</source>
        <extracomment>%1 action name, %2 chars, %3 lines, %4 a short list of changes.</extracomment>
        <translation>완료: %1 — %2자, %3줄(%4). 변경 내용을 보려면 차이 보기를 클릭하세요.</translation>
    </message>
    <message numerus="yes">
        <location line="+32"/>
        <source>%n comma(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>쉼표 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n brace(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>중괄호 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n bracket(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>대괄호 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n quote(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>따옴표 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>−%1 single→double</source>
        <extracomment>%1 is a count of single quotes turned into double quotes.</extracomment>
        <translation>작은따옴표→큰따옴표 −%1</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>+%n single quote(s)</source>
        <translation>
            <numerusform>작은따옴표 +%n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>%n colon(s)</source>
        <extracomment>Change summary; a + or − sign is put directly before it.</extracomment>
        <translation>
            <numerusform>콜론 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1%2 lines</source>
        <extracomment>%1 is + or −, %2 a count of lines.</extracomment>
        <translation>%1%2줄</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no structural changes</source>
        <translation>구조 변경 없음</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>[%1] %2: %3 → %4 chars (%5)</source>
        <extracomment>Session-log entry: [time] action: before → after chars (delta).</extracomment>
        <translation>[%1] %2: %3 → %4자 (%5)</translation>
    </message>
</context>
<context>
    <name>FormatterTools</name>
    <message>
        <location filename="../src/formatter_tools.cpp" line="+60"/>
        <source>no mis-nested or stray tags found; re-indented with 2 spaces (whitespace only)</source>
        <translation>잘못 중첩되거나 짝이 없는 태그가 없습니다. 공백 2칸으로 다시 들여쓰기했습니다(공백만 변경)</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format (2 spaces)</source>
        <translation>서식 지정(공백 2칸)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format (4 spaces)</source>
        <translation>서식 지정(공백 4칸)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+16"/>
        <source>Minify</source>
        <translation>압축</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>Check + Format</source>
        <translation>검사 + 서식 지정</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Format</source>
        <translation>서식 지정</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fix + Format</source>
        <translation>수정 + 서식 지정</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check</source>
        <translation>검사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Auto-Fix</source>
        <translation>자동 수정</translation>
    </message>
</context>
<context>
    <name>FunctionList</name>
    <message>
        <location filename="../src/functionlist.cpp" line="+15"/>
        <source>  Function List</source>
        <translation>  함수 목록</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Classes</source>
        <translation>클래스</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Functions</source>
        <translation>함수</translation>
    </message>
</context>
<context>
    <name>GitConfirmDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+718"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="-15"/>
        <source>delete</source>
        <translation>삭제</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>계속하려면 %1을(를) 입력하세요:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>계속하려면 %1을(를) 입력하세요</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This cannot be taken back with one click, so it asks for a word first.</source>
        <translation>클릭 한 번으로 되돌릴 수 없는 작업이므로 먼저 확인 단어를 입력해야 합니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Type %1 above first.</source>
        <translation>먼저 위에 %1을(를) 입력하세요.</translation>
    </message>
</context>
<context>
    <name>GitConnectDialog</name>
    <message>
        <location line="+670"/>
        <source>Clone a repository</source>
        <translation>저장소 복제</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect to a server</source>
        <translation>서버에 연결</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copies a repository from a server, or from another folder, onto this computer with its whole history. Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>서버나 다른 폴더에서 저장소를 전체 기록과 함께 이 컴퓨터로 복사합니다. 호스트의 Code 또는 Clone 버튼에 나오는 주소를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A remote is the copy of this repository on a server (GitHub, GitLab, your company&apos;s server). Paste the address from the host&apos;s Code or Clone button.</source>
        <translation>원격은 서버(GitHub, GitLab, 회사 서버)에 있는 이 저장소의 사본입니다. 호스트의 Code 또는 Clone 버튼에 나오는 주소를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>A short name for this server. &quot;origin&quot; is the usual name for the main one.</source>
        <translation>이 서버의 짧은 이름입니다. 주 서버에는 보통 &quot;origin&quot;을 씁니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name:</source>
        <translation>이름:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Repository address</source>
        <translation>저장소 주소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Address:</source>
        <translation>주소:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Sign in with:</source>
        <translation>로그인 방법:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTTPS (user name + token)</source>
        <translation>HTTPS(사용자 이름 + 토큰)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Works everywhere. Git asks for your password or access token the first time.</source>
        <translation>어디서나 작동합니다. 처음에 Git이 비밀번호나 액세스 토큰을 묻습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SSH (key)</source>
        <translation>SSH(키)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uses a key on this computer; no password to type once the key is added to your account.</source>
        <translation>이 컴퓨터의 키를 사용합니다. 키를 계정에 추가하면 비밀번호를 입력할 필요가 없습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+299"/>
        <source>optional</source>
        <translation>선택 사항</translation>
    </message>
    <message>
        <location line="-298"/>
        <source>Your account user name, or leave blank when using a personal access token (GitLab uses oauth2, GitHub uses x-access-token).</source>
        <translation>계정 사용자 이름이며, 개인 액세스 토큰을 사용할 때는 비워 두어도 됩니다(GitLab은 oauth2, GitHub는 x-access-token).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>User name:</source>
        <translation>사용자 이름:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token</source>
        <translation>액세스 토큰</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>optional (access token)</source>
        <translation>선택 사항 (액세스 토큰)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token for private GitLab, GitHub or other HTTPS repositories. Never written to the remote URL or git config.</source>
        <translation>비공개 GitLab, GitHub 및 기타 HTTPS 저장소용 개인 액세스 토큰입니다. 원격 URL이나 git 설정에는 절대 기록되지 않습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the access token as you type it.</source>
        <translation>입력하는 동안 액세스 토큰을 표시합니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Access token:</source>
        <translation>액세스 토큰:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remember me on this computer</source>
        <translation>이 컴퓨터에서 로그인 정보 기억</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saves your sign-in to your system&apos;s git credential manager after it succeeds. Notepatra never stores tokens on disk itself.</source>
        <translation>로그인 성공 후 시스템의 git 자격 증명 관리자에 저장합니다. Notepatra는 토큰을 디스크에 직접 저장하지 않습니다.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Paste a personal access token above for private repositories, or leave it blank and Notepatra will ask when needed. Tokens are kept in memory only unless Remember me is ticked.</source>
        <translation>비공개 저장소라면 위에 개인 액세스 토큰을 붙여넣고, 비워 두면 필요할 때 Notepatra가 물어봅니다. 로그인 유지에 체크하지 않으면 토큰은 메모리에만 보관됩니다.</translation>
    </message>
    <message>
        <source>Turns on your system&apos;s git credential manager, which keeps the password or token after the first use. Notepatra never stores it.</source>
        <translation type="vanished">시스템의 git 자격 증명 관리자를 켭니다. 처음 사용한 뒤에는 관리자가 비밀번호나 토큰을 보관합니다. Notepatra는 이를 저장하지 않습니다.</translation>
    </message>
    <message>
        <source>Most hosts want an access token instead of your password. Git asks for it the first time you fetch or push; Notepatra never sees or stores it.</source>
        <translation type="vanished">대부분의 호스트는 비밀번호 대신 액세스 토큰을 요구합니다. 처음 페치하거나 푸시할 때 Git이 묻습니다. Notepatra는 이를 보거나 저장하지 않습니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Create a key with Key Gen</source>
        <translation>비밀번호 생성기로 키 만들기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Opens Notepatra&apos;s Key Gen on its SSH key page.</source>
        <translation>Notepatra의 비밀번호 생성기를 SSH 키 페이지로 엽니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy public key</source>
        <translation>공개 키 복사</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the public half of the key, to paste into your host&apos;s settings.</source>
        <translation>호스트 설정에 붙여넣을 수 있도록 키의 공개 부분을 복사합니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Public key copied. Paste it into your host&apos;s SSH key settings.</source>
        <translation>공개 키를 복사했습니다. 호스트의 SSH 키 설정에 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save in:</source>
        <translation>저장 위치:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Browse...</source>
        <translation>찾아보기...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose the folder to clone into.</source>
        <translation>복제할 폴더를 선택하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clone into</source>
        <translation>복제 위치</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Test connection</source>
        <translation>연결 테스트</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Checks that the address works and that you can sign in, without changing anything.</source>
        <translation>아무것도 변경하지 않고 주소가 작동하는지, 로그인할 수 있는지 확인합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+189"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="-187"/>
        <location line="+189"/>
        <source>Close without changing anything.</source>
        <translation>아무것도 변경하지 않고 닫습니다.</translation>
    </message>
    <message>
        <location line="-188"/>
        <source>Clone</source>
        <translation>복제</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Connect</source>
        <translation>연결</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copies the repository and opens the folder.</source>
        <translation>저장소를 복사하고 폴더를 엽니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Adds the server as a remote of this repository.</source>
        <translation>서버를 이 저장소의 원격으로 추가합니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Paste the repository&apos;s address first.</source>
        <translation>먼저 저장소 주소를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Give the remote a name, for example origin.</source>
        <translation>원격의 이름을 지정하세요(예: origin).</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Paste an https:// or git@ address.</source>
        <translation>https:// 또는 git@ 주소를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A repository in a folder on this computer: no sign-in needed.</source>
        <translation>이 컴퓨터의 폴더에 있는 저장소입니다. 로그인할 필요가 없습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Host: %1 · Protocol: %2</source>
        <translation>호스트: %1 · 프로토콜: %2</translation>
    </message>
    <message>
        <source>No SSH key found in %1. Create one with Key Gen, then add its public half to your account.</source>
        <translation type="vanished">%1에서 SSH 키를 찾을 수 없습니다. 비밀번호 생성기로 키를 만든 다음 공개 부분을 계정에 추가하세요.</translation>
    </message>
    <message>
        <source>Key in use: %1</source>
        <translation type="vanished">사용 중인 키: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Open %1&apos;s Add SSH key page</source>
        <translation>%1의 SSH 키 추가 페이지 열기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>%1의 액세스 토큰 페이지 열기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>optional (%1)</source>
        <translation>선택 사항 (%1)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Stop</source>
        <translation>중지</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stop the check or the download now.</source>
        <translation>확인 또는 다운로드를 지금 중지합니다.</translation>
    </message>
</context>
<context>
    <name>GitDialogs</name>
    <message>
        <source>Cancel</source>
        <translation type="obsolete">취소</translation>
    </message>
    <message>
        <location line="-1138"/>
        <source>Close this without changing anything.</source>
        <translation>아무것도 변경하지 않고 닫습니다.</translation>
    </message>
</context>
<context>
    <name>GitEngine</name>
    <message>
        <location filename="../src/git_engine.cpp" line="+155"/>
        <source>The address has a password in it, and Notepatra keeps no copy of passwords, so this can&apos;t be undone here. Change the address in the server settings if you need to.</source>
        <translation>주소에 비밀번호가 들어 있고 Notepatra는 비밀번호 사본을 보관하지 않으므로 여기서는 실행 취소할 수 없습니다. 필요하면 서버 설정에서 주소를 변경하세요.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Another git program is working in this repository right now (it holds a lock file). Wait for it to finish, then try again. If no git program is running, the lock was left behind by a crash: delete %1, then try again.</source>
        <translation>다른 git 프로그램이 지금 이 저장소에서 작업 중입니다(잠금 파일을 갖고 있음). 끝날 때까지 기다린 다음 다시 시도하세요. 실행 중인 git 프로그램이 없다면 비정상 종료로 잠금이 남은 것입니다. %1을(를) 삭제한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>the .lock file git names</source>
        <translation>git이 알려 주는 .lock 파일</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>ssh won&apos;t use the key %1: other people on this computer can read the file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh가 키 %1을(를) 사용하지 않습니다: 이 컴퓨터의 다른 사용자가 파일을 읽을 수 있습니다. [SSH 키]에서 키를 선택하고 [비공개로 설정]을 누른(또는 chmod 600을 실행한) 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The passphrase for your SSH key wasn&apos;t given, so the server couldn&apos;t sign you in. Try again and type the key&apos;s passphrase.</source>
        <translation>SSH 키의 암호 문구가 입력되지 않아 서버에 로그인할 수 없었습니다. 다시 시도하고 키의 암호 문구를 입력하세요.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The server&apos;s SSH key isn&apos;t trusted on this computer yet. Connect once from the terminal (ssh -T) to accept it, then try again.</source>
        <translation>서버의 SSH 키를 이 컴퓨터에서 아직 신뢰하지 않습니다. 터미널에서 한 번 연결하여(ssh -T) 키를 수락한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The server didn&apos;t accept your SSH key. Add the key&apos;s public half to your account on the server (Copy public key), or choose the key that is there, then try again.</source>
        <translation>서버가 SSH 키를 수락하지 않았습니다. 키의 공개 부분을 서버의 계정에 추가하거나([공개 키 복사]) 서버에 등록된 키를 선택한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server needs you to sign in. Set up an SSH key, or turn on &quot;Remember me&quot; so git&apos;s credential manager can ask you once, then try again.</source>
        <translation>서버에 로그인해야 합니다. SSH 키를 설정하거나, git 자격 증명 관리자가 한 번 물어볼 수 있도록 &quot;이 컴퓨터에서 로그인 정보 기억&quot;을 켠 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Couldn&apos;t reach the server. Check the address and your connection, then try again.</source>
        <translation>서버에 연결할 수 없습니다. 주소와 네트워크 연결을 확인한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git couldn&apos;t find that repository, branch or file. Check the name or address.</source>
        <translation>Git이 해당 저장소, 브랜치 또는 파일을 찾을 수 없습니다. 이름이나 주소를 확인하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files have conflicts. Pick a side for each file (or edit it), mark it resolved, then Continue. Or Abort to go back.</source>
        <translation>일부 파일에 충돌이 있습니다. 파일마다 한쪽을 선택(또는 편집)하고 해결됨으로 표시한 다음 [계속]을 누르세요. 되돌아가려면 [중단]을 누르세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Some files still have conflicts. Resolve or discard them first, then try again.</source>
        <translation>아직 충돌이 남아 있는 파일이 있습니다. 먼저 해결하거나 버린 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Your unsaved changes to some files would be overwritten. Commit (Save version), stash or discard them first.</source>
        <translation>일부 파일의 저장되지 않은 변경 내용을 덮어쓰게 됩니다. 먼저 커밋(버전 저장)하거나 스태시하거나 버리세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The server has newer commits than you. Pull (Get latest) first, then push again.</source>
        <translation>서버에 내 저장소보다 새로운 커밋이 있습니다. 먼저 풀(최신 가져오기)한 다음 다시 푸시하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The server branch changed since Notepatra last looked, so nothing was changed there. Fetch, check what changed, then decide again.</source>
        <translation>Notepatra가 마지막으로 확인한 뒤 서버 브랜치가 바뀌어 서버에서는 아무것도 변경하지 않았습니다. 페치하여 바뀐 내용을 확인한 다음 다시 결정하세요.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH. Install git, then restart Notepatra.</source>
        <translation>Git이 설치되지 않았거나 PATH에 없습니다. git을 설치한 다음 Notepatra를 다시 시작하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 was cancelled.</source>
        <translation>%1이(가) 취소되었습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 took too long and was stopped.</source>
        <translation>%1에 시간이 너무 오래 걸려 중지했습니다.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>%1 failed: %2</source>
        <translation>%1 실패: %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <location filename="../src/git_engine_undo.cpp" line="+281"/>
        <source>Git said: %1</source>
        <translation>Git 메시지: %1</translation>
    </message>
    <message>
        <location line="+149"/>
        <source>git could not be started</source>
        <translation>git을 시작할 수 없음</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(stopped: took too long)</source>
        <translation>(중지됨: 시간이 너무 오래 걸림)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(cancelled)</source>
        <translation>(취소됨)</translation>
    </message>
    <message>
        <location line="+228"/>
        <source>it stopped with status %1</source>
        <translation>상태 %1(으)로 종료됨</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Patches are being applied (git am) in this repository. Finish with git am --continue, or stop with git am --abort, then try again.</source>
        <translation>이 저장소에서 패치를 적용하는 중입니다(git am). git am --continue로 마치거나 git am --abort로 중지한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A merge is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>병합이 진행 중입니다. 먼저 완료([계속])하거나 중단한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A rebase or history rewrite is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>리베이스 또는 기록 다시 쓰기가 진행 중입니다. 먼저 완료([계속])하거나 중단한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A cherry-pick is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>체리픽이 진행 중입니다. 먼저 완료([계속])하거나 중단한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A revert is in progress. Finish it (Continue) or abort it first, then try again.</source>
        <translation>되돌리기가 진행 중입니다. 먼저 완료([계속])하거나 중단한 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A bisect is in progress (git bisect). End it with git bisect reset first, then try again.</source>
        <translation>이진 탐색(git bisect)이 진행 중입니다. 먼저 git bisect reset으로 끝낸 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+185"/>
        <source>the saved versions are no longer in the repository (a clean-up such as git gc removed them), so nothing was changed</source>
        <translation>저장된 버전이 더 이상 저장소에 없으므로(git gc 같은 정리 작업으로 삭제됨) 아무것도 변경하지 않았습니다</translation>
    </message>
    <message>
        <location line="+515"/>
        <source>%1 is a folder now (it was a file). Move it out of the way first; nothing was changed.</source>
        <translation>%1은(는) 이제 폴더입니다(원래 파일이었음). 먼저 다른 곳으로 옮기세요. 아무것도 변경하지 않았습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 is a file now (it was a folder). Move it out of the way first; nothing was changed.</source>
        <translation>%1은(는) 이제 파일입니다(원래 폴더였음). 먼저 다른 곳으로 옮기세요. 아무것도 변경하지 않았습니다.</translation>
    </message>
    <message>
        <location line="+246"/>
        <source>both deleted</source>
        <translation>양쪽에서 삭제됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by us</source>
        <translation>우리 쪽에서 추가됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by them</source>
        <translation>상대 쪽에서 삭제됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>added by them</source>
        <translation>상대 쪽에서 추가됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>deleted by us</source>
        <translation>우리 쪽에서 삭제됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>both added</source>
        <translation>양쪽에서 추가됨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>both modified</source>
        <translation>양쪽에서 수정됨</translation>
    </message>
    <message>
        <location line="+169"/>
        <source>The folder doesn&apos;t exist.</source>
        <translation>폴더가 없습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location filename="../src/mcp_bridge_git.cpp" line="+553"/>
        <source>Git isn&apos;t installed or isn&apos;t on the PATH.</source>
        <translation>Git이 설치되지 않았거나 PATH에 없습니다.</translation>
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
        <translation>이 폴더는 git 저장소가 아닙니다.</translation>
    </message>
    <message>
        <source>The %1 it started is still in progress: Continue or Abort it.</source>
        <translation type="vanished">이 작업이 시작한 %1이(가) 아직 진행 중입니다. [계속]하거나 [중단]하세요.</translation>
    </message>
    <message>
        <location line="-2778"/>
        <source>git&apos;s lock file %1 is still there. If no git program is running, delete it, then go on.</source>
        <translation>git 잠금 파일 %1이(가) 아직 남아 있습니다. 실행 중인 git 프로그램이 없다면 삭제한 다음 계속하세요.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra stopped while this was running (it was closed or crashed).</source>
        <translation>이 작업이 실행되는 동안 Notepatra가 멈췄습니다(닫혔거나 비정상 종료됨).</translation>
    </message>
    <message>
        <location line="+160"/>
        <source>Once it is done, Undo again finishes the job.</source>
        <translation>그 작업이 끝난 뒤 [실행 취소]를 다시 누르면 마무리됩니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your post-checkout hook reported a problem afterwards (what was done stands): %1</source>
        <translation>이후 post-checkout 후크에서 문제를 보고했습니다(이미 수행된 작업은 유지됨): %1</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Nothing changed, so there is nothing to undo.</source>
        <translation>변경된 내용이 없으므로 실행 취소할 것이 없습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The action failed, so there is nothing to undo.</source>
        <translation>작업이 실패했으므로 실행 취소할 것이 없습니다.</translation>
    </message>
    <message>
        <location line="+74"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>That activity entry no longer exists.</source>
        <translation>해당 활동 항목이 더 이상 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_undo.cpp" line="+2"/>
        <source>This was already undone.</source>
        <translation>이미 실행 취소되었습니다.</translation>
    </message>
    <message>
        <location line="+252"/>
        <source>Test the connection</source>
        <translation>연결 테스트</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter a server address.</source>
        <translation>서버 주소를 입력하세요.</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>The server didn&apos;t answer within %n second(s). Check the address and your network, then try again.</source>
        <translation>
            <numerusform>서버가 %n초 안에 응답하지 않았습니다. 주소와 네트워크를 확인한 다음 다시 시도하세요.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Connection test</source>
        <translation>연결 테스트</translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Connected. The server has %n branch(es).</source>
        <translation>
            <numerusform>연결되었습니다. 서버에 브랜치가 %n개 있습니다.</numerusform>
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
        <translation>알 수 없는 커밋 %1입니다.</translation>
    </message>
    <message>
        <location line="-1433"/>
        <source>Choose a file inside the repository.</source>
        <translation>저장소 안의 파일을 선택하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 doesn&apos;t exist in your files.</source>
        <translation>%1이(가) 내 파일에 없습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+22"/>
        <source>%1 is too big to show here.</source>
        <translation>%1은(는) 너무 커서 여기에 표시할 수 없습니다.</translation>
    </message>
    <message>
        <location line="-11"/>
        <source>Unknown revision %1.</source>
        <translation>알 수 없는 리비전 %1입니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t in that version.</source>
        <translation>%1은(는) 해당 버전에 없습니다.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Switch to %1 (checkout)</source>
        <translation>%1(으)로 전환(checkout)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There is no branch, tag or commit named &quot;%1&quot;.</source>
        <translation>이름이 &quot;%1&quot;인 브랜치, 태그 또는 커밋이 없습니다.</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Switching to %1</source>
        <translation>%1(으)로 전환하는 중</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>You&apos;re now on branch %1. Your files show that branch&apos;s version.</source>
        <translation>이제 %1 브랜치에 있습니다. 파일에 해당 브랜치의 버전이 표시됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>You&apos;re now looking at %1 directly (no branch). Create a branch here if you want to keep new commits.</source>
        <translation>지금 %1을(를) 직접 보고 있습니다(브랜치 없음). 새 커밋을 유지하려면 여기에서 브랜치를 만드세요.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Switch back to %1.</source>
        <translation>%1(으)로 다시 전환합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Create branch %1</source>
        <translation>%1 브랜치 만들기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a branch name. Use letters, numbers, - and /, without spaces.</source>
        <translation>&quot;%1&quot;은(는) 브랜치 이름으로 쓸 수 없습니다. 공백 없이 문자, 숫자, -, /를 사용하세요.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>A branch named %1 already exists.</source>
        <translation>이름이 %1인 브랜치가 이미 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown starting point.</source>
        <translation>알 수 없는 시작 지점입니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Creating branch %1</source>
        <translation>%1 브랜치를 만드는 중</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Made a new branch %1 and switched to it. New commits go there.</source>
        <translation>새 브랜치 %1을(를) 만들고 전환했습니다. 새 커밋은 이 브랜치에 추가됩니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new branch %1 at %2.</source>
        <translation>%2에 새 브랜치 %1을(를) 만들었습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete branch %1 again.</source>
        <translation>%1 브랜치를 다시 삭제합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename branch %1 to %2</source>
        <translation>%1 브랜치 이름을 %2(으)로 바꾸기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&quot;%1&quot; can&apos;t be a branch name.</source>
        <translation>&quot;%1&quot;은(는) 브랜치 이름으로 쓸 수 없습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming branch %1</source>
        <translation>%1 브랜치 이름을 바꾸는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is now called %2.</source>
        <translation>%1 브랜치의 이름이 이제 %2입니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename %1 back to %2.</source>
        <translation>%1의 이름을 다시 %2(으)로 바꿉니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete branch %1</source>
        <translation>%1 브랜치 삭제</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+108"/>
        <source>There is no local branch named %1.</source>
        <translation>이름이 %1인 로컬 브랜치가 없습니다.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Branch %1 has commits that no other branch has. Delete it anyway? (Undo can bring it back.)</source>
        <translation>%1 브랜치에는 다른 브랜치에 없는 커밋이 있습니다. 그래도 삭제하시겠습니까? ([실행 취소]로 되살릴 수 있습니다.)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="-839"/>
        <source>Deleting branch %1</source>
        <translation>%1 브랜치를 삭제하는 중</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted branch %1 (it was at %2). Its commits are kept for Undo.</source>
        <translation>%1 브랜치를 삭제했습니다(%2에 있었음). 실행 취소할 수 있도록 커밋은 보관됩니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring branch %1 back at %2.</source>
        <translation>%1 브랜치를 %2 위치에 되살립니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Track %1 as %2</source>
        <translation>%1을(를) %2(으)로 추적</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no server branch %1. Fetch first.</source>
        <translation>서버 브랜치 %1이(가) 없습니다. 먼저 페치하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Can&apos;t use %1 as the local branch name (it is taken or invalid).</source>
        <translation>%1은(는) 로컬 브랜치 이름으로 쓸 수 없습니다(이미 사용 중이거나 잘못됨).</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Tracking %1</source>
        <translation>%1 추적 중</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Made local branch %1 that follows %2 on the server.</source>
        <translation>서버의 %2을(를) 따르는 로컬 브랜치 %1을(를) 만들었습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete local branch %1 again.</source>
        <translation>로컬 브랜치 %1을(를) 다시 삭제합니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Link %1 to %2</source>
        <translation>%1을(를) %2에 연결</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Linking %1</source>
        <translation>%1 연결 중</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 no longer follows a server branch.</source>
        <translation>%1이(가) 더 이상 서버 브랜치를 따르지 않습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 now follows %2: Pull and Push use it.</source>
        <translation>%1이(가) 이제 %2을(를) 따릅니다. 풀과 푸시에서 이를 사용합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back %1&apos;s previous link.</source>
        <translation>%1의 이전 연결을 복원합니다.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Stage %1</source>
        <translation>%1 스테이징</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Stage %n file(s)</source>
        <translation>
            <numerusform>파일 %n개 스테이징</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+63"/>
        <location line="+83"/>
        <location line="+857"/>
        <source>No files were chosen.</source>
        <translation>선택된 파일이 없습니다.</translation>
    </message>
    <message>
        <location line="-990"/>
        <location line="+28"/>
        <source>Staging</source>
        <translation>스테이징하는 중</translation>
    </message>
    <message numerus="yes">
        <location line="-24"/>
        <source>Marked %n file(s) to go into the next commit.</source>
        <translation>
            <numerusform>파일 %n개를 다음 커밋에 포함하도록 표시했습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+28"/>
        <source>Unstage them again.</source>
        <translation>다시 스테이징을 취소합니다.</translation>
    </message>
    <message>
        <location line="-21"/>
        <source>Stage all changes</source>
        <translation>모든 변경 내용 스테이징</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There are no changes to stage.</source>
        <translation>스테이징할 변경 내용이 없습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+11"/>
        <source>Marked all changes (%n file(s)) to go into the next commit.</source>
        <translation>
            <numerusform>모든 변경 내용(파일 %n개)을 다음 커밋에 포함하도록 표시했습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Unstage %1</source>
        <translation>%1 스테이징 취소</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Unstage %n file(s)</source>
        <translation>
            <numerusform>파일 %n개 스테이징 취소</numerusform>
        </translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+40"/>
        <source>Unstaging</source>
        <translation>스테이징 취소하는 중</translation>
    </message>
    <message numerus="yes">
        <location line="-37"/>
        <source>Took %n file(s) out of the next commit. The files keep your changes.</source>
        <translation>
            <numerusform>파일 %n개를 다음 커밋에서 뺐습니다. 파일의 변경 내용은 그대로 남습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+38"/>
        <source>Stage them again.</source>
        <translation>다시 스테이징합니다.</translation>
    </message>
    <message>
        <location line="-31"/>
        <source>Unstage everything</source>
        <translation>모두 스테이징 취소</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Nothing is staged.</source>
        <translation>스테이징된 항목이 없습니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Nothing is staged now. The files keep your changes.</source>
        <translation>이제 스테이징된 항목이 없습니다. 파일의 변경 내용은 그대로 남습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Discard changes to %1</source>
        <translation>%1의 변경 내용 버리기</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>Discard changes to %n file(s)</source>
        <translation>
            <numerusform>파일 %n개의 변경 내용 버리기</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Those files have no changes to discard.</source>
        <translation>해당 파일에는 버릴 변경 내용이 없습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+111"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was discarded: %1</source>
        <translation>먼저 안전 사본을 저장할 수 없어서 아무것도 버리지 않았습니다: %1</translation>
    </message>
    <message>
        <location line="-86"/>
        <source>Bring the discarded changes back from the safety copy.</source>
        <translation>버린 변경 내용을 안전 사본에서 되살립니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+121"/>
        <source>Part of it was done before git stopped; Undo brings it all back from the safety copy.</source>
        <translation>git이 멈추기 전에 일부가 수행되었습니다. [실행 취소]로 안전 사본에서 모두 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="-109"/>
        <location line="+103"/>
        <source>Discarding</source>
        <translation>버리는 중</translation>
    </message>
    <message>
        <location line="-76"/>
        <source>Deleting new files</source>
        <translation>새 파일을 삭제하는 중</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Threw away the changes to %n file(s); they match the last commit again. A safety copy is kept, so Undo brings the changes back.</source>
        <translation>
            <numerusform>파일 %n개의 변경 내용을 버렸습니다. 파일이 다시 마지막 커밋과 같아졌습니다. 안전 사본이 보관되므로 [실행 취소]로 변경 내용을 되살릴 수 있습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>There were no changes to keep a copy of.</source>
        <translation>사본을 보관할 변경 내용이 없었습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Discard all changes</source>
        <translation>모든 변경 내용 버리기</translation>
    </message>
    <message>
        <source>Finish or abort the %1 in progress first.</source>
        <translation type="vanished">먼저 진행 중인 %1을(를) 완료하거나 중단하세요.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There are no changes to discard.</source>
        <translation>버릴 변경 내용이 없습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Bring every discarded change back from the safety copy.</source>
        <translation>버린 모든 변경 내용을 안전 사본에서 되살립니다.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Threw away every change, new files too. A safety copy is kept, so Undo brings it all back.</source>
        <translation>새 파일을 포함해 모든 변경 내용을 버렸습니다. 안전 사본이 보관되므로 [실행 취소]로 모두 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Threw away every change to tracked files. A safety copy is kept, so Undo brings it all back.</source>
        <translation>추적 중인 파일의 모든 변경 내용을 버렸습니다. 안전 사본이 보관되므로 [실행 취소]로 모두 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Reset to %1 (%2)</source>
        <translation>%1(으)로 리셋(%2)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown reset mode %1.</source>
        <translation>알 수 없는 리셋 모드 %1입니다.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Couldn&apos;t save a safety copy first, so nothing was reset: %1</source>
        <translation>먼저 안전 사본을 저장할 수 없어서 아무것도 리셋하지 않았습니다: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reset</source>
        <translation>리셋</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved the branch back to %1. Undo moves it forward again.</source>
        <translation>브랜치를 %1(으)로 되돌렸습니다. [실행 취소]로 다시 앞으로 옮길 수 있습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Move the branch back to %1.</source>
        <translation>브랜치를 %1(으)로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Amend the last commit</source>
        <translation>마지막 커밋 수정</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit (Save version)</source>
        <translation>커밋(버전 저장)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Write a short note saying what changed.</source>
        <translation>무엇이 바뀌었는지 짧은 메모를 적으세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>There is no commit to amend yet.</source>
        <translation>아직 수정할 커밋이 없습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+86"/>
        <source>Couldn&apos;t write the commit message: %1</source>
        <translation>커밋 메시지를 쓸 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="-71"/>
        <source>Nothing is staged. Stage the files to save first.</source>
        <translation>스테이징된 항목이 없습니다. 먼저 저장할 파일을 스테이징하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+78"/>
        <source>Git needs your name and email before the first commit. Set them in the Identity step.</source>
        <translation>첫 커밋 전에 Git에 이름과 이메일이 필요합니다. [가이드]의 이름과 이메일 단계에서 설정하세요.</translation>
    </message>
    <message>
        <location line="-74"/>
        <source>Commit</source>
        <translation>커밋</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Replaced the last commit with %1 (new note and staged files).</source>
        <translation>마지막 커밋을 %1(으)로 바꿨습니다(새 메모와 스테이징된 파일).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Saved a version %1 on %2 with your note. It is only on this computer until you Push.</source>
        <translation>메모와 함께 버전 %1을(를) %2에 저장했습니다. 푸시하기 전까지는 이 컴퓨터에만 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>(no branch)</source>
        <translation>(브랜치 없음)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Put the commit back as it was before the amend; the amended changes stay staged.</source>
        <translation>커밋을 수정 전 상태로 되돌립니다. 수정한 변경 내용은 스테이징된 상태로 남습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Take the commit back; its changes stay staged, nothing is lost.</source>
        <translation>커밋을 취소합니다. 변경 내용은 스테이징된 상태로 남으며 잃는 것은 없습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Restore version %1</source>
        <translation>버전 %1 복원</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown version %1.</source>
        <translation>알 수 없는 버전 %1입니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Some files still have conflicts. Resolve them (or discard them) first, then restore.</source>
        <translation>아직 충돌이 남아 있는 파일이 있습니다. 먼저 해결(또는 버리기)한 다음 복원하세요.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Saving a version</source>
        <translation>버전을 저장하는 중</translation>
    </message>
    <message>
        <location line="+41"/>
        <location filename="../src/git_engine_undo.cpp" line="+514"/>
        <location filename="../src/sqlfmtpanel.cpp" line="+304"/>
        <location line="+41"/>
        <source>Nothing was changed.</source>
        <translation>아무것도 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not everything could be put back yet. Undo puts your files, staging and branch back as they were.</source>
        <translation>아직 모든 것을 되돌리지 못했습니다. [실행 취소]를 누르면 파일, 스테이징, 브랜치가 원래대로 돌아갑니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Put your files, staging and branch back as they were before the restore.</source>
        <translation>파일, 스테이징, 브랜치를 복원 전 상태로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location filename="../src/git_engine_undo.cpp" line="-451"/>
        <location line="+81"/>
        <location line="+847"/>
        <source>Couldn&apos;t save a safety copy first, so nothing changed: %1</source>
        <translation>먼저 안전 사본을 저장할 수 없어서 아무것도 변경하지 않았습니다: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Saving your current files</source>
        <translation>현재 파일을 저장하는 중</translation>
    </message>
    <message>
        <source>Saved before restoring %1</source>
        <translation type="vanished">%1 복원 전 저장</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Restoring</source>
        <translation>복원하는 중</translation>
    </message>
    <message>
        <source>Restored the version %1</source>
        <translation type="vanished">버전 %1을(를) 복원함</translation>
    </message>
    <message>
        <location line="-3518"/>
        <source>ssh won&apos;t use your SSH key: other people on this computer can read the key file. Choose the key under SSH key and press Make it private (or run chmod 600 on it), then try again.</source>
        <translation>ssh가 SSH 키를 사용하지 않습니다: 이 컴퓨터의 다른 사용자가 키 파일을 읽을 수 있습니다. [SSH 키]에서 키를 선택하고 [비공개로 설정]을 누른(또는 chmod 600을 실행한) 다음 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Sign-in was cancelled. Try again and enter your user name and access token.</source>
        <translation>로그인이 취소되었습니다. 다시 시도하여 사용자 이름과 액세스 토큰을 입력하세요.</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>The server&apos;s SSH key is not the one this computer trusted before. That can mean someone is between you and the server. Don&apos;t go on: ask whoever runs the server whether its key changed.</source>
        <translation>서버의 SSH 키가 이 컴퓨터가 이전에 신뢰한 키와 다릅니다. 누군가 사용자와 서버 사이에 끼어들었을 수 있습니다. 계속하지 말고, 서버를 운영하는 사람에게 키가 바뀌었는지 물어보세요.</translation>
    </message>
    <message>
        <location line="+3433"/>
        <source>Your files are back as they were in %1, saved as a new version. The versions in between are kept.</source>
        <translation>파일을 %1 당시 상태로 되돌려 새 버전으로 저장했습니다. 그 사이의 버전은 그대로 보관됩니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Go back to your files as they were before the restore.</source>
        <translation>파일을 복원 전 상태로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Stash changes (put aside)</source>
        <translation>변경 내용 스태시(잠시 치워 두기)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>There are no changes to stash.</source>
        <translation>스태시할 변경 내용이 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+12"/>
        <source>Stash</source>
        <translation>스태시</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Put your changes aside; your files match the last commit now. Pop the stash to bring them back.</source>
        <translation>변경 내용을 잠시 치워 두었습니다. 이제 파일이 마지막 커밋과 같습니다. 스태시를 팝하면 변경 내용이 돌아옵니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Your changes were put in a stash before git stopped. Undo brings them back.</source>
        <translation>git이 멈추기 전에 변경 내용이 스태시에 들어갔습니다. [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Bring the stashed changes back (pop).</source>
        <translation>스태시한 변경 내용을 되가져옵니다(팝).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pop stash %1 (bring back)</source>
        <translation>스태시 %1 팝(되가져오기)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+54"/>
        <location filename="../src/git_engine_extra.cpp" line="-139"/>
        <source>There is no stash %1.</source>
        <translation>스태시 %1이(가) 없습니다.</translation>
    </message>
    <message>
        <location line="-37"/>
        <source>Pop stash</source>
        <translation>스태시 팝</translation>
    </message>
    <message>
        <location line="+2"/>
        <location filename="../src/git_engine_extra.cpp" line="+25"/>
        <source>The stash conflicts with your files. It is still kept. Fix the conflicts or Undo to go back.</source>
        <translation>스태시가 파일과 충돌합니다. 스태시는 그대로 보관됩니다. 충돌을 해결하거나 [실행 취소]로 되돌리세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put your files back as before the pop.</source>
        <translation>파일을 팝하기 전 상태로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Brought the stashed changes back into your files and removed the stash.</source>
        <translation>스태시한 변경 내용을 파일로 되가져오고 스태시를 제거했습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Put the changes back into the stash.</source>
        <translation>변경 내용을 다시 스태시에 넣습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete stash %1</source>
        <translation>스태시 %1 삭제</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Delete stash</source>
        <translation>스태시 삭제</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted the stash &quot;%1&quot;. A copy is kept for Undo.</source>
        <translation>스태시 &quot;%1&quot;을(를) 삭제했습니다. 실행 취소할 수 있도록 사본이 보관됩니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put the stash back.</source>
        <translation>스태시를 복원합니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>%n file(s) have conflicts. Pick a side for each (or edit it), mark it resolved, then Continue. Or Abort, or Undo.</source>
        <translation>
            <numerusform>파일 %n개에 충돌이 있습니다. 파일마다 한쪽을 선택(또는 편집)하고 해결됨으로 표시한 다음 [계속]을 누르세요. 또는 [중단]이나 [실행 취소]를 누르세요.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort and go back to how things were before.</source>
        <translation>중단하고 이전 상태로 돌아갑니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+68"/>
        <source>Already up to date; nothing changed.</source>
        <translation>이미 최신 상태입니다. 아무것도 바뀌지 않았습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_extra.cpp" line="+13"/>
        <source>Move %1 back to %2 (your uncommitted work is kept).</source>
        <translation>%1을(를) %2(으)로 되돌립니다(커밋하지 않은 작업은 유지됨).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Merge %1 into the current branch</source>
        <translation>%1을(를) 현재 브랜치에 병합</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Unknown branch or commit %1.</source>
        <translation>알 수 없는 브랜치 또는 커밋 %1입니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Merge</source>
        <translation>병합</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Brought the changes from %1 into this branch.</source>
        <translation>%1의 변경 내용을 이 브랜치로 가져왔습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert %1 (undo it with a new commit)</source>
        <translation>%1 되돌리기(새 커밋으로 취소)</translation>
    </message>
    <message>
        <location line="+12"/>
        <location filename="../src/git_engine_undo.cpp" line="-487"/>
        <source>Revert</source>
        <translation>되돌리기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Made a new commit that undoes %1. History is kept, so this is safe even after a push.</source>
        <translation>%1을(를) 취소하는 새 커밋을 만들었습니다. 기록이 유지되므로 푸시한 뒤에도 안전합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Copy commit %1 here (cherry-pick)</source>
        <translation>커밋 %1을(를) 여기로 복사(체리픽)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Cherry-pick</source>
        <translation>체리픽</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copied the changes of %1 onto this branch as a new commit.</source>
        <translation>%1의 변경 내용을 새 커밋으로 이 브랜치에 복사했습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Resolve %1 (keep %2)</source>
        <translation>%1 해결(%2 유지)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose ours or theirs.</source>
        <translation>우리 쪽 또는 상대 쪽을 선택하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 has no conflict.</source>
        <translation>%1에는 충돌이 없습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Couldn&apos;t save a safety copy of %1 first, so nothing changed: %2</source>
        <translation>먼저 %1의 안전 사본을 저장할 수 없어서 아무것도 변경하지 않았습니다: %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Resolving %1</source>
        <translation>%1 해결하는 중</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Kept your version of %1 and marked it resolved.</source>
        <translation>%1의 내 버전을 유지하고 해결됨으로 표시했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Took the incoming version of %1 and marked it resolved.</source>
        <translation>%1의 들어오는 버전을 가져오고 해결됨으로 표시했습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Put the conflict back in %1, with the file as it was.</source>
        <translation>%1의 충돌을 파일 내용과 함께 원래대로 되돌립니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>Mark %n file(s) resolved</source>
        <translation>
            <numerusform>파일 %n개를 해결됨으로 표시</numerusform>
        </translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Marking resolved</source>
        <translation>해결됨으로 표시하는 중</translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Marked %n file(s) as resolved with their current content.</source>
        <translation>
            <numerusform>파일 %n개를 현재 내용으로 해결됨 표시했습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Mark them as conflicted again; their content stays as it is.</source>
        <translation>다시 충돌 상태로 표시합니다. 내용은 그대로 유지됩니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Create tag %1</source>
        <translation>태그 %1 만들기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&quot;%1&quot; can&apos;t be a tag name.</source>
        <translation>&quot;%1&quot;은(는) 태그 이름으로 쓸 수 없습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 already exists.</source>
        <translation>태그 %1이(가) 이미 있습니다.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Creating tag %1</source>
        <translation>태그 %1 만드는 중</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Labelled %1 as %2.</source>
        <translation>%1에 %2 태그를 붙였습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete tag %1 again.</source>
        <translation>태그 %1을(를) 다시 삭제합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Delete tag %1</source>
        <translation>태그 %1 삭제</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>There is no tag %1.</source>
        <translation>태그 %1이(가) 없습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location filename="../src/git_engine_undo.cpp" line="-185"/>
        <source>Deleting tag %1</source>
        <translation>태그 %1 삭제하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 on this computer.</source>
        <translation>이 컴퓨터에서 태그 %1을(를) 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Bring tag %1 back.</source>
        <translation>태그 %1을(를) 되살립니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Push tag %1 to %2</source>
        <translation>태그 %1을(를) %2에 푸시</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Unknown remote or tag.</source>
        <translation>알 수 없는 원격 또는 태그입니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Pushing tag %1</source>
        <translation>태그 %1 푸시하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Uploaded tag %1 to %2.</source>
        <translation>태그 %1을(를) %2에 업로드했습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete tag %1 from %2.</source>
        <translation>%2에서 태그 %1을(를) 삭제합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag from the server</source>
        <translation>서버에서 태그 삭제</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Others may already have downloaded it.</source>
        <translation>다른 사람이 이미 내려받았을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Add server %1</source>
        <translation>서버 %1 추가</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Use a simple name (like origin) and the repository&apos;s address.</source>
        <translation>간단한 이름(예: origin)과 저장소 주소를 사용하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Adding server %1</source>
        <translation>서버 %1 추가하는 중</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A server named %1 already exists.</source>
        <translation>이름이 %1인 서버가 이미 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository now knows the server %1 as &quot;%2&quot;. Fetch or Push to use it.</source>
        <translation>이 저장소에 서버 %1이(가) &quot;%2&quot;(으)로 등록되었습니다. 사용하려면 페치하거나 푸시하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove server %1 again.</source>
        <translation>서버 %1을(를) 다시 제거합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Remove server %1</source>
        <translation>서버 %1 제거</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown server %1.</source>
        <translation>알 수 없는 서버 %1입니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no server named %1.</source>
        <translation>이름이 %1인 서버가 없습니다.</translation>
    </message>
    <message>
        <location line="+51"/>
        <location filename="../src/git_engine_undo.cpp" line="+29"/>
        <source>Removing server %1</source>
        <translation>서버 %1 제거하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This repository no longer knows the server %1. Nothing on the server changed.</source>
        <translation>이 저장소에서 서버 %1의 등록이 해제되었습니다. 서버에서는 아무것도 바뀌지 않았습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add server %1 back as it was.</source>
        <translation>서버 %1을(를) 원래대로 다시 추가합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Rename server %1 to %2</source>
        <translation>서버 %1 이름을 %2(으)로 바꾸기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Use a simple name like origin.</source>
        <translation>origin 같은 간단한 이름을 사용하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Renaming server %1</source>
        <translation>서버 %1 이름을 바꾸는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server %1 is now called %2.</source>
        <translation>서버 %1의 이름이 이제 %2입니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename server %1 back to %2.</source>
        <translation>서버 %1의 이름을 다시 %2(으)로 바꿉니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Change the address of %1</source>
        <translation>%1의 주소 변경</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter the repository&apos;s address.</source>
        <translation>저장소 주소를 입력하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Changing the address of %1</source>
        <translation>%1의 주소를 변경하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 now points to %2.</source>
        <translation>%1이(가) 이제 %2을(를) 가리킵니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Point %1 back to %2.</source>
        <translation>%1이(가) 다시 %2을(를) 가리키게 합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Fetch (Check the server for news)</source>
        <translation>페치(서버의 새 내용 확인)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Fetch</source>
        <translation>페치</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloaded what&apos;s new on the servers. Your files and branches didn&apos;t change; Pull to bring changes in.</source>
        <translation>서버의 새 내용을 내려받았습니다. 파일과 브랜치는 바뀌지 않았습니다. 변경 내용을 가져오려면 풀하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch only downloads; nothing of yours changed.</source>
        <translation>페치는 내려받기만 합니다. 내 항목은 아무것도 바뀌지 않았습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Pull (Get latest)</source>
        <translation>풀(최신 가져오기)</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+174"/>
        <location filename="../src/git_engine_extra.cpp" line="-57"/>
        <source>Unknown server or branch.</source>
        <translation>알 수 없는 서버 또는 브랜치입니다.</translation>
    </message>
    <message>
        <location line="-169"/>
        <location line="+47"/>
        <location filename="../src/git_engine_extra.cpp" line="+6"/>
        <source>You&apos;re not on a branch. Switch to a branch first.</source>
        <translation>브랜치에 있지 않습니다. 먼저 브랜치로 전환하세요.</translation>
    </message>
    <message>
        <location line="-31"/>
        <location filename="../src/git_engine_extra.cpp" line="+19"/>
        <source>This branch isn&apos;t linked to a server branch yet. Push it with &quot;link to server&quot; first, or choose the server and branch to pull.</source>
        <translation>이 브랜치는 아직 서버 브랜치에 연결되지 않았습니다. 먼저 &quot;서버에 연결&quot;로 푸시하거나 풀할 서버와 브랜치를 선택하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location filename="../src/git_engine_extra.cpp" line="+14"/>
        <source>Pull</source>
        <translation>풀</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Got the latest changes from the server and merged them into your branch.</source>
        <translation>서버에서 최신 변경 내용을 가져와 브랜치에 병합했습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push (Upload)</source>
        <translation>푸시(업로드)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>There is no local branch %1 (make a commit first).</source>
        <translation>로컬 브랜치 %1이(가) 없습니다(먼저 커밋하세요).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Add a server first (Connect a host), then push.</source>
        <translation>먼저 서버를 추가([호스트 연결])한 다음 푸시하세요.</translation>
    </message>
    <message>
        <location line="+39"/>
        <location filename="../src/git_engine_undo.cpp" line="+178"/>
        <source>Push</source>
        <translation>푸시</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The server already had everything; nothing was uploaded.</source>
        <translation>서버에 이미 모든 것이 있었습니다. 아무것도 업로드하지 않았습니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Uploaded branch %1 to %2 as a new branch there.</source>
        <translation>%1 브랜치를 %2에 새 브랜치로 업로드했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Uploaded your new commits on %1 to %2 (%3 to %4).</source>
        <translation>%1의 새 커밋을 %2에 업로드했습니다(%3 → %4).</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>A push can&apos;t be taken back silently. Choose Revert and push (safe), or move the server back.</source>
        <translation>푸시는 조용히 되돌릴 수 없습니다. [되돌리고 푸시(안전)]를 선택하거나 서버를 되돌리세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Revert and push (safe)</source>
        <translation>되돌리고 푸시(안전)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Makes new commits that undo the uploaded ones and uploads them. History is kept, so nobody&apos;s copy breaks.</source>
        <translation>업로드된 커밋을 취소하는 새 커밋을 만들어 업로드합니다. 기록이 유지되므로 누구의 사본도 망가지지 않습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Delete the branch from the server</source>
        <translation>서버에서 브랜치 삭제</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move the server back</source>
        <translation>서버 되돌리기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deletes %1 on %2. Anyone who already downloaded it keeps a copy.</source>
        <translation>%2의 %1을(를) 삭제합니다. 이미 내려받은 사람에게는 사본이 남습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Moves %1 on %2 back to %3 with --force-with-lease. Anyone who already downloaded the new commits will have problems; use only if nobody else uses this branch.</source>
        <translation>--force-with-lease로 %2의 %1을(를) %3(으)로 되돌립니다. 새 커밋을 이미 내려받은 사람에게는 문제가 생깁니다. 이 브랜치를 다른 사람이 쓰지 않을 때만 사용하세요.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Delete %1 from server %2</source>
        <translation>서버 %2에서 %1 삭제</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Deleting %1 from the server</source>
        <translation>서버에서 %1 삭제하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted branch %1 on %2.</source>
        <translation>%2의 %1 브랜치를 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Notepatra had no copy of that branch (fetch first next time), so it can&apos;t be put back.</source>
        <translation>Notepatra에 해당 브랜치의 사본이 없어서(다음에는 먼저 페치하세요) 되돌릴 수 없습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Upload branch %1 to %2 again at %3.</source>
        <translation>%1 브랜치를 %3 위치로 %2에 다시 업로드합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Clone %1</source>
        <translation>%1 복제</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Choose a repository address and an empty or new folder.</source>
        <translation>저장소 주소와 비어 있거나 새로운 폴더를 선택하세요.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Clone</source>
        <translation>복제</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Downloaded the repository into %1.</source>
        <translation>저장소를 %1에 내려받았습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>To undo a clone, delete the folder %1.</source>
        <translation>복제를 취소하려면 %1 폴더를 삭제하세요.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Turn on versions for this folder (git init)</source>
        <translation>이 폴더에서 버전 관리 켜기(git init)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Choose an existing folder.</source>
        <translation>기존 폴더를 선택하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Versions are already on for this folder.</source>
        <translation>이 폴더는 이미 버전 관리가 켜져 있습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Turning on versions</source>
        <translation>버전 관리를 켜는 중</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>This folder now keeps versions. Nothing is saved yet: save a version to start the timeline.</source>
        <translation>이제 이 폴더에 버전이 보관됩니다. 아직 저장된 것은 없습니다. 버전을 저장하면 타임라인이 시작됩니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>To turn versions off again, delete the hidden .git folder in %1.</source>
        <translation>버전 관리를 다시 끄려면 %1에 있는 숨겨진 .git 폴더를 삭제하세요.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Set your name and email</source>
        <translation>이름과 이메일 설정</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your name and an email address.</source>
        <translation>이름과 이메일 주소를 입력하세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Setting your identity</source>
        <translation>사용자 정보를 설정하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Your commits will be signed as %1 &lt;%2&gt;.</source>
        <translation>커밋에 %1 &lt;%2&gt;(으)로 서명됩니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put back the previous name and email.</source>
        <translation>이전 이름과 이메일로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Remember me (sign-in)</source>
        <translation>로그인 정보 기억</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Setting up sign-in</source>
        <translation>로그인 설정 중</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Git will remember your sign-in in memory for an hour. No keychain helper was found on this computer; nothing is written to disk.</source>
        <translation>Git이 로그인 정보를 1시간 동안 메모리에 기억합니다. 이 컴퓨터에서 키체인 도우미를 찾을 수 없어 디스크에는 아무것도 쓰지 않습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git will remember your sign-in in this computer&apos;s keychain (%1). Notepatra never stores passwords or tokens itself.</source>
        <translation>Git이 이 컴퓨터의 키체인(%1)에 로그인 정보를 기억합니다. Notepatra 자체는 비밀번호나 토큰을 저장하지 않습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Put back the previous sign-in setting.</source>
        <translation>이전 로그인 설정으로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Save sign-in in keychain</source>
        <translation>키체인에 로그인 저장</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t save your sign-in to this computer&apos;s keychain. Your token is still remembered in memory until you quit Notepatra.</source>
        <translation>이 컴퓨터의 키체인에 로그인을 저장하지 못했습니다. Notepatra를 종료할 때까지 토큰은 메모리에 유지됩니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Git saved your sign-in for %1 in this computer&apos;s keychain. Notepatra never stores passwords or tokens itself.</source>
        <translation>Git이 %1의 로그인을 이 컴퓨터의 키체인에 저장했습니다. Notepatra는 비밀번호나 토큰을 직접 저장하지 않습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Let ssh choose the SSH key</source>
        <translation>SSH 키 선택을 ssh에 맡기기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the SSH key %1</source>
        <translation>SSH 키 %1 사용</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1은(는) SSH 개인 키가 아닙니다.</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Choosing the SSH key</source>
        <translation>SSH 키를 선택하는 중</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>ssh chooses the key again for this repository: ssh-agent, ~/.ssh/config, then the usual key files.</source>
        <translation>이 저장소에서 다시 ssh가 키를 선택합니다: ssh-agent, ~/.ssh/config, 그다음 일반 키 파일 순서입니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This repository signs in to servers with the SSH key %1, in Notepatra and in your terminal. If the key has a passphrase, Notepatra asks for it when it connects.</source>
        <translation>이 저장소는 Notepatra와 터미널 모두에서 SSH 키 %1(으)로 서버에 로그인합니다. 키에 암호 문구가 있으면 연결할 때 Notepatra가 물어봅니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Put back the previous SSH key setting.</source>
        <translation>이전 SSH 키 설정으로 되돌립니다.</translation>
    </message>
    <message>
        <location filename="../src/git_engine_extra.cpp" line="-94"/>
        <source>Apply stash %1 (keep it)</source>
        <translation>스태시 %1 적용(보관 유지)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Put your files back as before the apply (the stash stays in the list).</source>
        <translation>파일을 적용 전 상태로 되돌립니다(스태시는 목록에 남음).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Apply stash</source>
        <translation>스태시 적용</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Brought the stashed changes back into your files. The stash is still in the list.</source>
        <translation>스태시한 변경 내용을 파일로 되가져왔습니다. 스태시는 목록에 그대로 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Pull (Get latest, fast-forward only)</source>
        <translation>풀(최신 가져오기, 빨리 감기만)</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Your branch and the server&apos;s branch have both moved on, so a fast-forward isn&apos;t possible. Nothing changed. Pull with a merge to combine them.</source>
        <translation>내 브랜치와 서버 브랜치가 모두 앞으로 진행되어 빨리 감기를 할 수 없습니다. 아무것도 바뀌지 않았습니다. 둘을 합치려면 병합으로 풀하세요.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Moved %1 forward to the server&apos;s latest commit.</source>
        <translation>%1을(를) 서버의 최신 커밋으로 앞당겼습니다.</translation>
    </message>
    <message>
        <location line="+27"/>
        <location filename="../src/git_engine_undo.cpp" line="+295"/>
        <source>Switch to a branch first.</source>
        <translation>먼저 브랜치로 전환하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location filename="../src/git_engine_undo.cpp" line="+9"/>
        <source>Select the commits to change.</source>
        <translation>변경할 커밋을 선택하세요.</translation>
    </message>
    <message>
        <location line="+34"/>
        <location filename="../src/git_engine_undo.cpp" line="+23"/>
        <source>Select a continuous run of commits that ends with the newest one.</source>
        <translation>최신 커밋으로 끝나는 연속된 커밋을 선택하세요.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location filename="../src/git_engine_undo.cpp" line="+14"/>
        <source>These commits include a merge. Rewriting merges isn&apos;t supported; pick newer commits.</source>
        <translation>이 커밋들에 병합이 포함되어 있습니다. 병합 다시 쓰기는 지원되지 않으므로 더 새로운 커밋을 선택하세요.</translation>
    </message>
    <message>
        <location line="+28"/>
        <location filename="../src/git_engine_undo.cpp" line="+62"/>
        <source>A squashed commit needs a kept commit before it to join.</source>
        <translation>스쿼시할 커밋 앞에는 합쳐질 유지 커밋이 있어야 합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location filename="../src/git_engine_undo.cpp" line="+12"/>
        <source>Write the new message for %1.</source>
        <translation>%1의 새 메시지를 작성하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location filename="../src/git_engine_undo.cpp" line="+10"/>
        <source>The very first commit can&apos;t be split.</source>
        <translation>맨 처음 커밋은 분할할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <location filename="../src/git_engine_undo.cpp" line="+20"/>
        <source>At least one commit must stay.</source>
        <translation>커밋을 하나 이상 남겨야 합니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+21"/>
        <source>%n commit(s) after the rewrite.</source>
        <translation>
            <numerusform>다시 쓰기 후 커밋 %n개.</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/git_engine_undo.cpp" line="-1447"/>
        <source>The previous branch had no commits yet, so Notepatra can&apos;t switch back to it.</source>
        <translation>이전 브랜치에 아직 커밋이 없어서 Notepatra가 다시 전환할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Switching back</source>
        <translation>다시 전환하는 중</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Already back at %1.</source>
        <translation>이미 %1(으)로 돌아와 있습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+250"/>
        <source>Switch back to %1 first, then Undo.</source>
        <translation>먼저 %1(으)로 다시 전환한 다음 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="-245"/>
        <source>The branch has moved since (newer commits). Undo the newer actions first.</source>
        <translation>그 이후 브랜치가 이동했습니다(새 커밋 있음). 먼저 더 최근 작업을 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>These commits are already on the server, so they can&apos;t be taken back quietly. Use Revert instead.</source>
        <translation>이 커밋들은 이미 서버에 있으므로 조용히 되돌릴 수 없습니다. 대신 되돌리기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Moving back</source>
        <translation>되돌리는 중</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Moved back, but couldn&apos;t put your staged changes back: %1</source>
        <translation>되돌렸지만 스테이징된 변경 내용을 복원할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Moved %1 back to %2. Uncommitted work was kept.</source>
        <translation>%1을(를) %2(으)로 되돌렸습니다. 커밋하지 않은 작업은 유지되었습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Restoring settings</source>
        <translation>설정을 복원하는 중</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Put the previous settings back.</source>
        <translation>이전 설정으로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Putting the staged changes back</source>
        <translation>스테이징된 변경 내용을 복원하는 중</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>History is back, but some of your changes couldn&apos;t be put back from the safety copy (%1): %2</source>
        <translation>기록은 복원되었지만 일부 변경 내용을 안전 사본(%1)에서 되살릴 수 없습니다: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n file(s) have conflicts. Fix them, mark them resolved, then Continue. Or Abort / Undo to go back.</source>
        <translation>
            <numerusform>파일 %n개에 충돌이 있습니다. 수정하고 해결됨으로 표시한 다음 [계속]을 누르세요. 되돌아가려면 [중단] 또는 [실행 취소]를 누르세요.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Stopped at %1 so you can split it: its changes are now unstaged. Stage and commit them in parts, then Continue.</source>
        <translation>분할할 수 있도록 %1에서 멈췄습니다. 해당 변경 내용은 이제 스테이징되지 않은 상태입니다. 여러 부분으로 나누어 스테이징하고 커밋한 다음 [계속]을 누르세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The rewrite is paused. Continue when ready, or Abort.</source>
        <translation>다시 쓰기가 일시 중지되었습니다. 준비되면 [계속]을 누르거나 [중단]하세요.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Choose how to undo this: %1.</source>
        <translation>실행 취소할 방법을 선택하세요: %1.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1: %2 Confirm to go ahead.</source>
        <translation>%1: %2 계속하려면 확인하세요.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>An undo can&apos;t be undone from here; do the action again if you need it.</source>
        <translation>실행 취소는 여기에서 다시 실행 취소할 수 없습니다. 필요하면 작업을 다시 수행하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>The branch has moved since this commit. Undo the newer actions first.</source>
        <translation>이 커밋 이후 브랜치가 이동했습니다. 먼저 더 최근 작업을 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This commit is already on the server, so it can&apos;t be taken back quietly. Use Revert to undo it with a new commit.</source>
        <translation>이 커밋은 이미 서버에 있으므로 조용히 되돌릴 수 없습니다. 되돌리기를 사용해 새 커밋으로 취소하세요.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Undo commit</source>
        <translation>커밋 실행 취소</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Took the commit back. Its changes are staged, so nothing is lost.</source>
        <translation>커밋을 취소했습니다. 변경 내용은 스테이징되어 있으므로 잃은 것은 없습니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Putting the staging back</source>
        <translation>스테이징을 복원하는 중</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+43"/>
        <source>Your files, staging and branch are back as they were before the restore.</source>
        <translation>파일, 스테이징, 브랜치가 복원 전 상태로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="-36"/>
        <source>Another %1 is in progress now, not the one this entry started. Finish or abort it first.</source>
        <translation>지금 이 항목이 시작한 것이 아닌 다른 %1이(가) 진행 중입니다. 먼저 완료하거나 중단하세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+921"/>
        <location line="+17"/>
        <source>Abort</source>
        <translation>중단</translation>
    </message>
    <message>
        <location line="-915"/>
        <source>Going back before the saved version</source>
        <translation>저장된 버전 이전으로 되돌리는 중</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Another rebase is in progress now, not this rewrite. Finish or abort it first.</source>
        <translation>지금 이 다시 쓰기가 아닌 다른 리베이스가 진행 중입니다. 먼저 완료하거나 중단하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Abort the rewrite</source>
        <translation>다시 쓰기 중단</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Stopped the rewrite; history is as before.</source>
        <translation>다시 쓰기를 중단했습니다. 기록은 이전과 같습니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>History is back as it was before the rewrite (%1).</source>
        <translation>기록이 다시 쓰기 전 상태로 돌아왔습니다(%1).</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+44"/>
        <source>Switched back, but couldn&apos;t restore your changes: %1</source>
        <translation>다시 전환했지만 변경 내용을 복원할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switched back.</source>
        <translation>다시 전환했습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Branch %1 has new commits since; delete it yourself if you mean to.</source>
        <translation>%1 브랜치에 그 이후 새 커밋이 있습니다. 삭제하려면 직접 삭제하세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is already gone.</source>
        <translation>%1 브랜치는 이미 없습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Deleted branch %1 again.</source>
        <translation>%1 브랜치를 다시 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming back</source>
        <translation>이름을 되돌리는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch is called %1 again.</source>
        <translation>브랜치 이름이 다시 %1입니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A branch named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>이름이 %1인 브랜치가 다시 생겨서 바꾸지 않았습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Branch %1 is back at %2.</source>
        <translation>%1 브랜치가 %2(으)로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Couldn&apos;t restore the staging area: %1</source>
        <translation>스테이징 영역을 복원할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The staging area is back as it was.</source>
        <translation>스테이징 영역이 원래대로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The branch has moved since. Switch back to the commit you were on (%1) first.</source>
        <translation>그 이후 브랜치가 이동했습니다. 먼저 원래 있던 커밋(%1)으로 다시 전환하세요.</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+158"/>
        <source>Couldn&apos;t restore the files: %1</source>
        <translation>파일을 복원할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="-155"/>
        <source>Brought the discarded changes back.</source>
        <translation>버린 변경 내용을 되살렸습니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+120"/>
        <source>The branch has moved since. Undo the newer actions first.</source>
        <translation>그 이후 브랜치가 이동했습니다. 먼저 더 최근 작업을 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="-96"/>
        <source>Undo reset</source>
        <translation>리셋 실행 취소</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Moved back, but couldn&apos;t restore your changes: %1</source>
        <translation>되돌렸지만 변경 내용을 복원할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The branch is back at %1.</source>
        <translation>브랜치가 %1(으)로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>That stash is gone, so there is nothing to bring back.</source>
        <translation>해당 스태시가 없어져서 되살릴 것이 없습니다.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Bringing the stash back</source>
        <translation>스태시를 되살리는 중</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Your files were left as they were; the stash is still there.</source>
        <translation>파일은 그대로 두었습니다. 스태시도 그대로 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your files could not be put back (%1); the safety copy has them.</source>
        <translation>파일을 되돌릴 수 없습니다(%1). 안전 사본에 남아 있습니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Your stashed changes are back in your files, but not staged: what was staged no longer fits. A copy of the stash is kept (%1).</source>
        <translation>스태시한 변경 내용이 파일로 돌아왔지만 스테이징되지는 않았습니다. 스테이징되어 있던 내용이 더 이상 맞지 않기 때문입니다. 스태시의 사본은 보관됩니다(%1).</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Your stashed changes are back in your files.</source>
        <translation>스태시한 변경 내용이 파일로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The stash had been removed from the list outside Notepatra; it was brought back from the copy Notepatra keeps.</source>
        <translation>스태시가 Notepatra 밖에서 목록에서 제거되었지만, Notepatra가 보관한 사본에서 되살렸습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+27"/>
        <source>Putting the stash back</source>
        <translation>스태시를 복원하는 중</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>The changes are back in the stash and your files are as before.</source>
        <translation>변경 내용이 스태시로 돌아갔고 파일은 이전과 같습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>The stash is back (at the top of the list).</source>
        <translation>스태시가 돌아왔습니다(목록 맨 위).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The merge (or rebase, cherry-pick, revert) is finished, so the conflict can&apos;t come back.</source>
        <translation>병합(또는 리베이스, 체리픽, 되돌리기)이 끝났으므로 충돌을 되살릴 수 없습니다.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Putting the conflict back</source>
        <translation>충돌을 복원하는 중</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Marked as conflicted again; the files are as you left them.</source>
        <translation>다시 충돌 상태로 표시했습니다. 파일은 그대로입니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The conflict is back, with the file as it was before.</source>
        <translation>충돌이 다시 생겼고 파일도 이전 상태로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tag %1 has changed since; it was left alone.</source>
        <translation>태그 %1이(가) 그 이후 바뀌어서 그대로 두었습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Deleted tag %1 again.</source>
        <translation>태그 %1을(를) 다시 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A tag named %1 exists again, so it wasn&apos;t replaced.</source>
        <translation>이름이 %1인 태그가 다시 생겨서 바꾸지 않았습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tag %1 is back.</source>
        <translation>태그 %1이(가) 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Deleting the tag from the server</source>
        <translation>서버에서 태그를 삭제하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1 from %2.</source>
        <translation>%2에서 태그 %1을(를) 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Server %1 is removed again.</source>
        <translation>서버 %1을(를) 다시 제거했습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A server named %1 exists again, so it was left alone.</source>
        <translation>이름이 %1인 서버가 다시 생겨서 그대로 두었습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Adding server %1 back</source>
        <translation>서버 %1을(를) 다시 추가하는 중</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Server %1 is back with its settings.</source>
        <translation>서버 %1이(가) 설정과 함께 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Renaming the server back</source>
        <translation>서버 이름을 되돌리는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Server is called %1 again.</source>
        <translation>서버 이름이 다시 %1입니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restoring the address</source>
        <translation>주소를 복원하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 points to %2 again.</source>
        <translation>%1이(가) 다시 %2을(를) 가리킵니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Uploading the branch again</source>
        <translation>브랜치를 다시 업로드하는 중</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch %1 is back on %2.</source>
        <translation>%1 브랜치가 %2에 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Moving the server back</source>
        <translation>서버를 되돌리는 중</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Deleted %1 from %2.</source>
        <translation>%2에서 %1을(를) 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 on %2 is back at %3. Your local branch still has the commits; Reset it too if you want them gone here.</source>
        <translation>%2의 %1이(가) %3(으)로 돌아갔습니다. 로컬 브랜치에는 아직 커밋이 있습니다. 여기에서도 없애려면 로컬 브랜치도 리셋하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Switch to %1 first, then Undo.</source>
        <translation>먼저 %1(으)로 전환한 다음 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>The upload contains a merge, which can&apos;t be reverted in one step. Revert the merge commit from History instead.</source>
        <translation>업로드한 내용에 병합이 포함되어 있어 한 번에 되돌릴 수 없습니다. 대신 [기록]에서 병합 커밋을 되돌리세요.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>You have unsaved changes in files the upload changed (%1). Commit (Save version), stash or discard them first, then Undo.</source>
        <translation>업로드로 변경된 파일에 저장되지 않은 변경 내용이 있습니다(%1). 먼저 커밋(버전 저장)하거나 스태시하거나 버린 다음 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>The revert commits are made locally; push again when ready.</source>
        <translation>되돌리기 커밋이 로컬에 만들어졌습니다. 준비되면 다시 푸시하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Made commits that undo the upload and pushed them. History is kept.</source>
        <translation>업로드를 취소하는 커밋을 만들어 푸시했습니다. 기록은 유지됩니다.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>%1 has moved again since; undo the newer actions first.</source>
        <translation>그 이후 %1이(가) 다시 이동했습니다. 먼저 더 최근 작업을 실행 취소하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1 has commits that are already on the server. Use Revert instead.</source>
        <translation>%1에 이미 서버에 있는 커밋이 있습니다. 대신 되돌리기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Restoring %1</source>
        <translation>%1 복원하는 중</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Branches and tags are back as they were before the command.</source>
        <translation>브랜치와 태그가 명령 실행 전 상태로 돌아왔습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Unknown undo kind %1.</source>
        <translation>알 수 없는 실행 취소 종류 %1입니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Undo: %1</source>
        <translation>실행 취소: %1</translation>
    </message>
    <message numerus="yes">
        <location line="+48"/>
        <source>%n file(s) you had deleted are back and were kept, as they have changed since or couldn&apos;t be removed: %1</source>
        <translation>
            <numerusform>삭제했던 파일 %n개가 돌아와 그대로 남아 있습니다. 그 이후 변경되었거나 제거할 수 없었기 때문입니다: %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="+18"/>
        <location line="+65"/>
        <source>Continue</source>
        <translation>계속</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+129"/>
        <source>Nothing is in progress.</source>
        <translation>진행 중인 작업이 없습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="-102"/>
        <source>%n file(s) still have conflicts. Resolve them first.</source>
        <translation>
            <numerusform>파일 %n개에 아직 충돌이 있습니다. 먼저 해결하세요.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Abort and go back to how things were.</source>
        <translation>중단하고 원래 상태로 돌아갑니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Finished. %1 is at %2.</source>
        <translation>완료되었습니다. %1이(가) %2에 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This was started outside Notepatra, so the starting point isn&apos;t known.</source>
        <translation>Notepatra 밖에서 시작된 작업이라 시작 지점을 알 수 없습니다.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Go back to %1, before it all started.</source>
        <translation>모든 작업이 시작되기 전인 %1(으)로 돌아갑니다.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Stopped and went back to how things were before.</source>
        <translation>중지하고 이전 상태로 돌아갔습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>An abort can&apos;t be undone, but a safety copy of your files was saved (%1).</source>
        <translation>중단은 실행 취소할 수 없지만 파일의 안전 사본이 저장되었습니다(%1).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>nothing to save</source>
        <translation>저장할 항목 없음</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>Rewrite history (%n commit(s))</source>
        <translation>
            <numerusform>기록 다시 쓰기(커밋 %n개)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+58"/>
        <source>%n of these commits are already on the server. Rewriting them changes history that others may have. Use Revert instead, or confirm to rewrite (you&apos;ll need to push with force-with-lease afterwards).</source>
        <translation>
            <numerusform>이 커밋 중 %n개는 이미 서버에 있습니다. 다시 쓰면 다른 사람이 가지고 있을 수 있는 기록이 바뀝니다. 대신 되돌리기를 사용하거나, 확인하고 다시 쓰세요(나중에 force-with-lease로 푸시해야 합니다).</numerusform>
        </translation>
    </message>
    <message>
        <location line="+88"/>
        <location line="+15"/>
        <source>Couldn&apos;t prepare the rewrite: %1</source>
        <translation>다시 쓰기를 준비할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Put history back as it was before the rewrite (%1).</source>
        <translation>기록을 다시 쓰기 전 상태로 되돌립니다(%1).</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+33"/>
        <location line="+21"/>
        <source>Rewrite</source>
        <translation>다시 쓰기</translation>
    </message>
    <message>
        <location line="-52"/>
        <location line="+56"/>
        <source>The rewrite didn&apos;t start; nothing changed.</source>
        <translation>다시 쓰기가 시작되지 않았습니다. 아무것도 바뀌지 않았습니다.</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>Your uncommitted changes are safe in the newest stash entry; apply it to get them back.</source>
        <translation>커밋하지 않은 변경 내용은 가장 최근 스태시 항목에 안전하게 있습니다. 적용하면 되찾을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>The rewrite couldn&apos;t go through, so everything is back as it was.</source>
        <translation>다시 쓰기를 완료할 수 없어 모든 것을 원래대로 되돌렸습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The rewrite was taken back; nothing changed.</source>
        <translation>다시 쓰기가 취소되었습니다. 아무것도 바뀌지 않았습니다.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Rewrote the history of %1. These commits were on the server, so push with force-with-lease to update it. Undo restores the old history.</source>
        <translation>%1의 기록을 다시 썼습니다. 이 커밋들은 서버에 있었으므로 force-with-lease로 푸시하여 서버를 업데이트하세요. [실행 취소]로 이전 기록을 복원할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote the history of %1. Undo restores the old history.</source>
        <translation>%1의 기록을 다시 썼습니다. [실행 취소]로 이전 기록을 복원할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrote history, but your uncommitted changes conflicted when put back. They are safe in the stash.</source>
        <translation>기록을 다시 썼지만 커밋하지 않은 변경 내용을 되돌리는 중에 충돌이 발생했습니다. 변경 내용은 스태시에 안전하게 있습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Switched from %1 to %2.</source>
        <translation>%1에서 %2(으)로 전환했습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Created tag %1.</source>
        <translation>태그 %1을(를) 만들었습니다.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Created branch %1.</source>
        <translation>%1 브랜치를 만들었습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Deleted tag %1.</source>
        <translation>태그 %1을(를) 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Deleted branch %1.</source>
        <translation>%1 브랜치를 삭제했습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Moved %1 from %2 to %3.</source>
        <translation>%1을(를) %2에서 %3(으)로 옮겼습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Ran in terminal: %1</source>
        <translation>터미널에서 실행함: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Interrupted: %1</source>
        <translation>중단됨: %1</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Notepatra couldn&apos;t see the repository before and after.</source>
        <translation>Notepatra가 실행 전후의 저장소 상태를 확인할 수 없었습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This command didn&apos;t move any branch or tag, so there is nothing Notepatra can undo for it. File changes are in Changes.</source>
        <translation>이 명령은 브랜치나 태그를 옮기지 않았으므로 Notepatra가 실행 취소할 것이 없습니다. 파일 변경 내용은 [변경 사항]에 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Put branches and tags back as they were before the command.</source>
        <translation>브랜치와 태그를 명령 실행 전 상태로 되돌립니다.</translation>
    </message>
</context>
<context>
    <name>GitHistoryModel</name>
    <message>
        <location filename="../src/git_history_model.cpp" line="+290"/>
        <source>Message</source>
        <translation>메시지</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Author</source>
        <translation>작성자</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Date</source>
        <translation>날짜</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Commit</source>
        <translation>커밋</translation>
    </message>
</context>
<context>
    <name>GitHost</name>
    <message>
        <location filename="../src/git_host.cpp" line="+111"/>
        <source>This computer</source>
        <translation>이 컴퓨터</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Git server</source>
        <translation>Git 서버</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>a folder on this computer</source>
        <translation>이 컴퓨터의 폴더</translation>
    </message>
</context>
<context>
    <name>GitHttpAuthDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="+577"/>
        <source>Sign in to %1</source>
        <translation>%1에 로그인</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Git server</source>
        <translation>Git 서버</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Enter your user name and personal access token (or password) for %1.</source>
        <translation>%1의 사용자 이름과 개인 액세스 토큰(또는 비밀번호)을 입력하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Enter your user name and personal access token (or password) for %1 (%2).</source>
        <translation>%1(%2)의 사용자 이름과 개인 액세스 토큰(또는 비밀번호)을 입력하세요.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>User name</source>
        <translation>사용자 이름</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>optional (%1)</source>
        <translation>선택 사항 (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>User name:</source>
        <translation>사용자 이름:</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Access token or password</source>
        <translation>액세스 토큰 또는 비밀번호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Personal access token or password</source>
        <translation>개인 액세스 토큰 또는 비밀번호</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show</source>
        <translation>표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the token as you type it.</source>
        <translation>입력하는 동안 토큰을 표시합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Access token:</source>
        <translation>액세스 토큰:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open %1&apos;s Access Tokens page</source>
        <translation>%1의 액세스 토큰 페이지 열기</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Notepatra를 종료할 때까지 기억 (메모리에만 유지, 저장 안 함)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>종료할 때까지 Fetch, Pull, Push에서 다시 묻지 않습니다. 종료하면 잊혀집니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Save in this computer&apos;s keychain (git credential manager)</source>
        <translation>이 컴퓨터의 키체인에 저장 (git 자격 증명 관리자)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Hands the token to your system&apos;s git credential manager after sign-in succeeds. Notepatra never writes tokens to disk itself.</source>
        <translation>로그인 성공 후 시스템의 git 자격 증명 관리자에 토큰을 전달합니다. Notepatra는 토큰을 디스크에 직접 쓰지 않습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t sign in: this connection fails.</source>
        <translation>로그인하지 않음: 이 연결은 실패합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sign in</source>
        <translation>로그인</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hand this user name and token to git for this connection.</source>
        <translation>이 연결을 위해 사용자 이름과 토큰을 git에 전달합니다.</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Paste your personal access token (or type your password).</source>
        <translation>개인 액세스 토큰을 붙여넣거나 비밀번호를 입력하세요.</translation>
    </message>
</context>
<context>
    <name>GitMergeDialog</name>
    <message>
        <location line="+474"/>
        <source>Couldn&apos;t see what %1 brings in: %2</source>
        <translation>%1에서 가져올 내용을 확인할 수 없습니다: %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to bring in: %1 already has everything in %2.</source>
        <translation>가져올 것이 없습니다. %1에 이미 %2의 내용이 모두 있습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>This brings in more than %n commit(s), the newest first:</source>
        <translation>
            <numerusform>%n개보다 많은 커밋을 가져옵니다(최신순):</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>This brings in %n commit(s):</source>
        <translation>
            <numerusform>커밋 %n개를 가져옵니다:</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Merge a branch</source>
        <translation>브랜치 병합</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Bring changes into &lt;b&gt;%1&lt;/b&gt; from:</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;(으)로 변경 내용을 가져올 브랜치:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Branch to merge</source>
        <translation>병합할 브랜치</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+5"/>
        <source>Looking at what %1 brings in...</source>
        <translation>%1에서 가져올 내용을 확인하는 중...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Git joins the two lines of work. If both changed the same lines you choose which to keep, and Undo puts things back.</source>
        <translation>Git이 두 작업 흐름을 합칩니다. 양쪽에서 같은 줄을 바꿨다면 어느 쪽을 유지할지 선택할 수 있으며, [실행 취소]로 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merge</source>
        <translation>병합</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bring the chosen branch&apos;s commits into yours. Undo in Activity takes the merge back.</source>
        <translation>선택한 브랜치의 커밋을 내 브랜치로 가져옵니다. [활동]의 [실행 취소]로 병합을 되돌릴 수 있습니다.</translation>
    </message>
</context>
<context>
    <name>GitOfficeDiff</name>
    <message numerus="yes">
        <location filename="../src/git_office_diff.cpp" line="+40"/>
        <source>[%n more character(s) not shown]</source>
        <translation>
            <numerusform>[%n자 더 있음, 표시되지 않음]</numerusform>
        </translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Cell</source>
        <translation>셀</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Before</source>
        <translation>변경 전</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>After</source>
        <translation>변경 후</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change</source>
        <translation>변경</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>edited</source>
        <translation>편집됨</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>added</source>
        <translation>추가됨</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>removed</source>
        <translation>제거됨</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>new sheet</source>
        <translation>새 시트</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>sheet removed</source>
        <translation>시트 제거됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>no cell changed</source>
        <translation>변경된 셀 없음</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n cell(s) changed</source>
        <translation>
            <numerusform>셀 %n개 변경됨</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>tab moved, %1</source>
        <translation>탭 이동됨, %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>renamed, %1</source>
        <translation>이름 바뀜, %1</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>%n more changed cell(s) in this sheet are not shown.</source>
        <translation>
            <numerusform>이 시트에서 변경된 셀 %n개가 더 있으며 표시되지 않습니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+8"/>
        <source>%n cell(s) changed in this version.</source>
        <translation>
            <numerusform>이 버전에서 셀 %n개가 변경되었습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed; the sheet tabs were reordered.</source>
        <translation>변경된 셀이 없습니다. 시트 탭 순서가 바뀌었습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No cell changed.</source>
        <translation>변경된 셀이 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compares cell values and formulas. Formatting, comments, charts, merged cells and whether a sheet is hidden are not compared; dates show as the number stored in the file.</source>
        <translation>셀 값과 수식을 비교합니다. 서식, 메모, 차트, 병합된 셀, 시트 숨김 여부는 비교하지 않으며, 날짜는 파일에 저장된 숫자로 표시됩니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+14"/>
        <source>%n more sheet(s) are not shown.</source>
        <translation>
            <numerusform>시트 %n개가 더 있으며 표시되지 않습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Showing %1 of %2 changed cells.</source>
        <translation>변경된 셀 %2개 중 %1개를 표시합니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>heading %1</source>
        <translation>제목 %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>list item</source>
        <translation>목록 항목</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>table row</source>
        <translation>표 행</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>body text</source>
        <translation>본문</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>(was %1)</source>
        <translation>(이전: %1)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>No paragraph changed.</source>
        <translation>변경된 단락이 없습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+0"/>
        <source>%n paragraph(s) changed.</source>
        <translation>
            <numerusform>단락 %n개가 변경되었습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Compares the body text: paragraphs, headings, lists, tables and text boxes. Headers, footers, footnotes, endnotes, comments and formatting are not compared.</source>
        <translation>본문(단락, 제목, 목록, 표, 텍스트 상자)을 비교합니다. 머리글, 바닥글, 각주, 미주, 메모, 서식은 비교하지 않습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>... %n unchanged paragraph(s) ...</source>
        <translation>
            <numerusform>... 변경되지 않은 단락 %n개 ...</numerusform>
        </translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Showing %1 of %2 changed paragraphs.</source>
        <translation>변경된 단락 %2개 중 %1개를 표시합니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>One version is a spreadsheet and the other a text document, so they can&apos;t be compared.</source>
        <translation>한 버전은 스프레드시트이고 다른 버전은 텍스트 문서이므로 비교할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file is empty.</source>
        <translation>파일이 비어 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is protected with a password, so its contents can&apos;t be compared.</source>
        <translation>파일이 비밀번호로 보호되어 있어 내용을 비교할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This is an old-style .xls or .doc file. Only .xlsx, .ods, .docx and .odt can be compared.</source>
        <translation>이전 형식의 .xls 또는 .doc 파일입니다. .xlsx, .ods, .docx, .odt만 비교할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The file isn&apos;t a Word, Excel or OpenDocument file.</source>
        <translation>이 파일은 Word, Excel 또는 OpenDocument 파일이 아닙니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This kind of Office file can&apos;t be compared yet.</source>
        <translation>이 종류의 Office 파일은 아직 비교할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is too large to compare here.</source>
        <translation>파일이 너무 커서 여기에서 비교할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file is damaged or not a valid Office file.</source>
        <translation>파일이 손상되었거나 올바른 Office 파일이 아닙니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file couldn&apos;t be compared.</source>
        <translation>파일을 비교할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Old version: %1</source>
        <translation>이전 버전: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New version: %1</source>
        <translation>새 버전: %1</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New binary file, %1 bytes.</source>
        <translation>새 바이너리 파일, %1바이트.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary file deleted (it had %1 bytes).</source>
        <translation>바이너리 파일이 삭제되었습니다(%1바이트였음).</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Binary file changed: %1 bytes before, %2 bytes now.</source>
        <translation>바이너리 파일이 변경되었습니다: 이전 %1바이트, 현재 %2바이트.</translation>
    </message>
</context>
<context>
    <name>GitPassphraseDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-805"/>
        <source>Unlock SSH key</source>
        <translation>SSH 키 잠금 해제</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server.</source>
        <translation>SSH 키가 암호 문구로 잠겨 있습니다. git이 서버에 로그인할 수 있도록 암호 문구를 입력하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Your SSH key is locked with a passphrase. Type it so git can sign in to the server (%1).</source>
        <translation>SSH 키가 암호 문구로 잠겨 있습니다. git이 서버에 로그인할 수 있도록 암호 문구를 입력하세요(%1).</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Passphrase:</source>
        <translation>암호 문구:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Passphrase</source>
        <translation>암호 문구</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Show</source>
        <translation>표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show the passphrase as you type it.</source>
        <translation>입력하는 동안 암호 문구를 표시합니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember it until I quit Notepatra (kept in memory only, never saved)</source>
        <translation>Notepatra를 종료할 때까지 기억(메모리에만 보관하며 저장하지 않음)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Fetch, Pull and Push won&apos;t ask again until you quit. Quitting forgets it.</source>
        <translation>종료할 때까지 페치, 풀, 푸시에서 다시 묻지 않습니다. 종료하면 잊어버립니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This key&apos;s older file format can&apos;t be checked here: if the passphrase is wrong, ssh asks again.</source>
        <translation>이 키는 이전 파일 형식이라 여기에서 확인할 수 없습니다: 암호 문구가 틀리면 ssh가 다시 묻습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t unlock the key: this connection fails.</source>
        <translation>키 잠금을 해제하지 않습니다: 이 연결은 실패합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unlock</source>
        <translation>잠금 해제</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Check the passphrase and hand it to ssh for this connection.</source>
        <translation>암호 문구를 확인하고 이 연결을 위해 ssh에 전달합니다.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Type the key&apos;s passphrase.</source>
        <translation>키의 암호 문구를 입력하세요.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>That passphrase doesn&apos;t unlock this key. Check it (Caps Lock?) and try again.</source>
        <translation>이 암호 문구로는 이 키의 잠금을 해제할 수 없습니다. 확인한(Caps Lock이 켜져 있나요?) 다음 다시 시도하세요.</translation>
    </message>
</context>
<context>
    <name>GitResetDialog</name>
    <message>
        <location line="+1148"/>
        <source>Reset to %1</source>
        <translation>%1(으)로 리셋</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move &lt;b&gt;%1&lt;/b&gt; back to commit %2. Commits after it leave the branch (Undo brings them back).</source>
        <translation>&lt;b&gt;%1&lt;/b&gt;을(를) 커밋 %2(으)로 되돌립니다. 그 이후의 커밋은 브랜치에서 빠집니다([실행 취소]로 되살릴 수 있음).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Soft: keep the changes, ready to commit again</source>
        <translation>소프트: 변경 내용을 유지하고 다시 커밋할 수 있게 함</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mixed: keep the changes as unsaved edits</source>
        <translation>혼합: 변경 내용을 저장되지 않은 편집으로 유지</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hard: throw the changes away</source>
        <translation>하드: 변경 내용 버리기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Hard reset also throws away every change you have not committed. Those can&apos;t be brought back.</source>
        <translation>하드 리셋은 커밋하지 않은 모든 변경 내용도 버립니다. 이 내용은 되살릴 수 없습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reset</source>
        <translation>리셋</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Move your branch to this commit as chosen above. A copy of your files is kept, so Undo in Activity brings them back.</source>
        <translation>위에서 선택한 방식대로 브랜치를 이 커밋으로 옮깁니다. 파일 사본이 보관되므로 [활동]의 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
</context>
<context>
    <name>GitRewriteDialog</name>
    <message>
        <location line="-457"/>
        <location line="+52"/>
        <source>Reword</source>
        <translation>메시지 수정</translation>
    </message>
    <message>
        <location line="-50"/>
        <location line="+51"/>
        <source>Squash</source>
        <translation>스쿼시</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+51"/>
        <source>Drop</source>
        <translation>삭제</translation>
    </message>
    <message>
        <location line="-49"/>
        <location line="+50"/>
        <source>Split</source>
        <translation>분할</translation>
    </message>
    <message>
        <location line="-46"/>
        <location line="+41"/>
        <source>Keep</source>
        <translation>유지</translation>
    </message>
    <message>
        <location line="-33"/>
        <location line="+131"/>
        <location line="+274"/>
        <source>Rewrite history</source>
        <translation>기록 다시 쓰기</translation>
    </message>
    <message>
        <location line="-395"/>
        <source>Change the most recent commits on this branch. Nothing happens until you press Rewrite history, and the whole rewrite can be undone from the activity log.</source>
        <translation>이 브랜치의 최근 커밋을 변경합니다. [기록 다시 쓰기]를 누르기 전까지는 아무 일도 일어나지 않으며, 전체 다시 쓰기는 활동 로그에서 실행 취소할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commits (newest first)</source>
        <translation>커밋(최신순)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Action</source>
        <translation>작업</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Commit</source>
        <translation>커밋</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+274"/>
        <source>Message</source>
        <translation>메시지</translation>
    </message>
    <message>
        <location line="-272"/>
        <source>Commits to rewrite</source>
        <translation>다시 쓸 커밋</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Keep the commit as it is.</source>
        <translation>커밋을 그대로 유지합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change the commit&apos;s message.</source>
        <translation>커밋 메시지를 변경합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Join the commit into the older one below it.</source>
        <translation>이 커밋을 아래의 이전 커밋에 합칩니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove the commit and its changes.</source>
        <translation>커밋과 그 변경 내용을 제거합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Stop at this commit with its changes unsaved, so you can save them as several commits, then press Continue.</source>
        <translation>이 커밋에서 변경 내용을 저장되지 않은 상태로 멈춥니다. 여러 커밋으로 나누어 저장한 다음 [계속]을 누르세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Move up (newer)</source>
        <translation>위로 이동(최신)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move up</source>
        <translation>위로 이동</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move down (older)</source>
        <translation>아래로 이동(이전)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move down</source>
        <translation>아래로 이동</translation>
    </message>
    <message>
        <location line="+19"/>
        <location line="+6"/>
        <source>New message</source>
        <translation>새 메시지</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Preview: the new history</source>
        <translation>미리 보기: 새 기록</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Preview of the new history</source>
        <translation>새 기록 미리 보기</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Rewrite anyway. I will force-push, and everyone else must fetch again.</source>
        <translation>그래도 다시 씁니다. 강제 푸시할 것이며 다른 모든 사람은 다시 페치해야 합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Revert instead (safe)</source>
        <translation>대신 되돌리기(안전)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Adds new commits that undo the dropped ones; nothing on the server is rewritten.</source>
        <translation>삭제한 커밋을 취소하는 새 커밋을 추가합니다. 서버의 내용은 다시 쓰지 않습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Rewrite the commits as shown above. Undo in Activity puts the old history back.</source>
        <translation>위에 표시된 대로 커밋을 다시 씁니다. [활동]의 [실행 취소]로 이전 기록을 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>These commits are on a server. Tick the box to rewrite anyway, or use Revert.</source>
        <translation>이 커밋들은 서버에 있습니다. 그래도 다시 쓰려면 확인란을 선택하거나 되돌리기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>The oldest commit here has nothing older to join. Select one more commit below it in History first.</source>
        <translation>여기에서 가장 오래된 커밋에는 합칠 이전 커밋이 없습니다. 먼저 [기록]에서 그 아래 커밋을 하나 더 선택하세요.</translation>
    </message>
    <message>
        <location line="+112"/>
        <source>Message of the joined commit</source>
        <translation>합친 커밋의 메시지</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>%1  (split into several commits)</source>
        <translation>%1  (여러 커밋으로 분할)</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>... older history stays as it is</source>
        <translation>... 이전 기록은 그대로 유지됨</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Some of these commits are already on a server. Rewriting them means a force push, and anyone who has them must fetch again.</source>
        <translation>이 커밋 중 일부는 이미 서버에 있습니다. 다시 쓰면 강제 푸시가 필요하며, 이 커밋을 가진 사람은 모두 다시 페치해야 합니다.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Rewriting...</source>
        <translation>다시 쓰는 중...</translation>
    </message>
</context>
<context>
    <name>GitSsh</name>
    <message>
        <location filename="../src/git_ssh.cpp" line="+737"/>
        <source>There is no server key to trust.</source>
        <translation>신뢰할 서버 키가 없습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Couldn&apos;t create the folder %1.</source>
        <translation>%1 폴더를 만들 수 없습니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <location line="+3"/>
        <source>Couldn&apos;t write %1: %2</source>
        <translation>%1에 쓸 수 없습니다: %2</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>That isn&apos;t an SSH address.</source>
        <translation>SSH 주소가 아닙니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>ssh-keyscan wasn&apos;t found, so the server&apos;s key couldn&apos;t be read.</source>
        <translation>ssh-keyscan을 찾을 수 없어 서버의 키를 읽지 못했습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The server didn&apos;t answer with an SSH key. Check the address and your connection.</source>
        <translation>서버가 SSH 키로 응답하지 않았습니다. 주소와 연결을 확인하세요.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-953"/>
        <source>SSH key for this repository</source>
        <translation>이 저장소의 SSH 키</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Fetch, Pull and Push over SSH sign in with this key, here and in your terminal (git&apos;s core.sshCommand). You can undo the change in History.</source>
        <translation>SSH를 통한 페치, 풀, 푸시는 여기와 터미널 모두에서 이 키로 로그인합니다(git의 core.sshCommand). 이 변경은 [기록]에서 실행 취소할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close without changing anything.</source>
        <translation>아무것도 변경하지 않고 닫습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use this key</source>
        <translation>이 키 사용</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save the choice in this repository&apos;s git settings.</source>
        <translation>선택 내용을 이 저장소의 git 설정에 저장합니다.</translation>
    </message>
</context>
<context>
    <name>GitSshKeyPicker</name>
    <message>
        <location line="-493"/>
        <source>SSH key:</source>
        <translation>SSH 키:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>SSH key</source>
        <translation>SSH 키</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The private key git signs in with. The list shows every key in %1; Browse picks one from anywhere else.</source>
        <translation>git이 로그인에 사용하는 개인 키입니다. 목록에는 %1에 있는 모든 키가 표시되며, [찾아보기]로 다른 위치의 키를 선택할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Browse...</source>
        <translation>찾아보기...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Choose a private key file from anywhere on this computer.</source>
        <translation>이 컴퓨터의 아무 위치에서나 개인 키 파일을 선택합니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Make it private</source>
        <translation>비공개로 설정</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Lets only you read the key file (chmod 600). ssh refuses a key that other people on this computer can read.</source>
        <translation>나만 키 파일을 읽을 수 있게 합니다(chmod 600). ssh는 이 컴퓨터의 다른 사용자가 읽을 수 있는 키를 거부합니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This folder doesn&apos;t keep file permissions (a USB stick or a shared drive?). Copy the key into %1 or another folder of yours, then choose it there.</source>
        <translation>이 폴더는 파일 권한을 유지하지 않습니다(USB 메모리나 공유 드라이브인가요?). 키를 %1 또는 내 다른 폴더에 복사한 다음 거기에서 선택하세요.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Let ssh choose (ssh-agent, ~/.ssh/config, the usual key files)</source>
        <translation>ssh에 맡기기(ssh-agent, ~/.ssh/config, 일반 키 파일)</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+12"/>
        <source>passphrase</source>
        <translation>암호 문구</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Choose your SSH private key</source>
        <translation>SSH 개인 키 선택</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 is the public half. Choose the private key file next to it (the same name without .pub).</source>
        <translation>%1은(는) 공개 부분입니다. 그 옆에 있는 개인 키 파일(.pub가 없는 같은 이름)을 선택하세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 isn&apos;t an SSH private key.</source>
        <translation>%1은(는) SSH 개인 키가 아닙니다.</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>No usual key file (id_ed25519, id_rsa...) in %1. Choose your key above, or create one with Key Gen.</source>
        <translation>%1에 일반 키 파일(id_ed25519, id_rsa...)이 없습니다. 위에서 키를 선택하거나 비밀번호 생성기로 키를 만드세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ssh tries the keys in ssh-agent, then %1.</source>
        <translation>ssh는 ssh-agent의 키를 먼저 시도한 다음 %1을(를) 시도합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Locked with a passphrase: Notepatra asks for it when it connects.</source>
        <translation>암호 문구로 잠겨 있음: 연결할 때 Notepatra가 물어봅니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>No passphrase.</source>
        <translation>암호 문구 없음.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Other people on this computer can read this key file, so ssh won&apos;t use it. Make it private first.</source>
        <translation>이 컴퓨터의 다른 사용자가 이 키 파일을 읽을 수 있어 ssh가 이 키를 사용하지 않습니다. 먼저 [비공개로 설정]을 누르세요.</translation>
    </message>
</context>
<context>
    <name>GitTagDialog</name>
    <message>
        <location line="+1339"/>
        <source>Tag %1</source>
        <translation>%1에 태그 지정</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Name:</source>
        <translation>이름:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>optional note</source>
        <translation>메모(선택 사항)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Note:</source>
        <translation>메모:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>A tag is a name for this exact version, such as a release number. Push the tag to share it.</source>
        <translation>태그는 릴리스 번호처럼 이 버전 자체에 붙이는 이름입니다. 공유하려면 태그를 푸시하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create tag</source>
        <translation>태그 만들기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Name this commit. Push the tag to share it.</source>
        <translation>이 커밋에 이름을 붙입니다. 공유하려면 태그를 푸시하세요.</translation>
    </message>
</context>
<context>
    <name>GitTextDialog</name>
    <message>
        <location line="-1565"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>OK</source>
        <translation>확인</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use what you typed above.</source>
        <translation>위에 입력한 내용을 사용합니다.</translation>
    </message>
</context>
<context>
    <name>GitToolWidget</name>
    <message>
        <location filename="../src/gittool.cpp" line="+343"/>
        <source>just now</source>
        <translation>방금</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n minute(s) ago</source>
        <translation>
            <numerusform>%n분 전</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n hour(s) ago</source>
        <translation>
            <numerusform>%n시간 전</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n day(s) ago</source>
        <translation>
            <numerusform>%n일 전</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>terminal</source>
        <translation>터미널</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>MCP</source>
        <translation>MCP</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>button</source>
        <translation>버튼</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Conflict</source>
        <translation>충돌</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>New</source>
        <translation>새 파일</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Added</source>
        <translation>추가됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deleted</source>
        <translation>삭제됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Renamed</source>
        <translation>이름 바뀜</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied</source>
        <translation>복사됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type changed</source>
        <translation>유형 변경됨</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Changed</source>
        <translation>변경됨</translation>
    </message>
    <message>
        <location line="+105"/>
        <source>%1 by %2 · %3</source>
        <translation>%1 · 작성자 %2 · %3</translation>
    </message>
    <message>
        <location line="+61"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Stop the git command that is running now.</source>
        <translation>지금 실행 중인 git 명령을 중지합니다.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Hide this message</source>
        <translation>이 메시지 숨기기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Hide message</source>
        <translation>메시지 숨기기</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>Open another folder or repository</source>
        <translation>다른 폴더 또는 저장소 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open another folder</source>
        <translation>다른 폴더 열기</translation>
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
        <translation>현재 브랜치입니다. ↑는 아직 업로드하지 않은 커밋, ↓는 서버에 있지만 아직 받지 않은 커밋입니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3779"/>
        <source>Fetch</source>
        <translation>페치</translation>
    </message>
    <message>
        <location line="-3778"/>
        <source>Check the server for new commits without changing your files (git fetch).</source>
        <translation>파일을 변경하지 않고 서버에 새 커밋이 있는지 확인합니다(git fetch).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Pull (Get latest)</source>
        <translation>풀(최신 가져오기)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2072"/>
        <source>Download the server&apos;s new commits and merge them into this branch (git pull).</source>
        <translation>서버의 새 커밋을 내려받아 이 브랜치에 병합합니다(git pull).</translation>
    </message>
    <message>
        <location line="-2069"/>
        <location line="+205"/>
        <location line="+1855"/>
        <source>Push (Upload)</source>
        <translation>푸시(업로드)</translation>
    </message>
    <message>
        <location line="-2059"/>
        <location line="+2062"/>
        <source>Upload your saved versions (commits) to the server (git push).</source>
        <translation>저장한 버전(커밋)을 서버에 업로드합니다(git push).</translation>
    </message>
    <message>
        <location line="-2060"/>
        <source>Merge...</source>
        <translation>병합...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Bring another branch&apos;s changes into this one (git merge).</source>
        <translation>다른 브랜치의 변경 내용을 이 브랜치로 가져옵니다(git merge).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Clone...</source>
        <translation>복제...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+1172"/>
        <source>Copy a repository from a server onto this computer (git clone).</source>
        <translation>서버에서 이 컴퓨터로 저장소를 복사합니다(git clone).</translation>
    </message>
    <message>
        <location line="-1167"/>
        <source>Simple</source>
        <translation>간단</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Simple: save versions and bring old ones back.</source>
        <translation>간단: 버전을 저장하고 이전 버전을 되살립니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Full</source>
        <translation>전체</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Full: branches, history, remotes, tags and more.</source>
        <translation>전체: 브랜치, 기록, 원격, 태그 등.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Guide</source>
        <translation>가이드</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step by step: your name, a host, the first commit and the first push.</source>
        <translation>단계별 안내: 이름, 호스트, 첫 커밋, 첫 푸시.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+280"/>
        <source>Terminal</source>
        <translation>터미널</translation>
    </message>
    <message>
        <location line="-279"/>
        <source>Show or hide your own terminal, open in this repository.</source>
        <translation>이 저장소에서 열린 내 터미널을 표시하거나 숨깁니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+616"/>
        <source>More</source>
        <translation>더 보기</translation>
    </message>
    <message>
        <location line="-615"/>
        <location line="+616"/>
        <source>The buttons that do not fit in this window</source>
        <translation>이 창에 다 들어가지 않는 버튼</translation>
    </message>
    <message>
        <location line="-610"/>
        <source>Read the repository again</source>
        <translation>저장소 다시 읽기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Refresh</source>
        <translation>새로 고침</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Open a folder</source>
        <translation>폴더 열기</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Tell git who you are</source>
        <translation>git에 내 정보 알려 주기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your name and email go on every commit you make.</source>
        <translation>이름과 이메일은 내가 만드는 모든 커밋에 기록됩니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1"/>
        <source>Your name</source>
        <translation>이름</translation>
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
        <translation>이메일</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Saves your name and email for all your repositories (git config --global).</source>
        <translation>이름과 이메일을 모든 저장소에 사용하도록 저장합니다(git config --global).</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Connect a host</source>
        <translation>호스트 연결</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make an empty repository on your host, then paste its address.</source>
        <translation>호스트에 빈 저장소를 만든 다음 주소를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Host</source>
        <translation>호스트</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Create repository</source>
        <translation>저장소 만들기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Opens the host&apos;s &quot;new repository&quot; page in your browser.</source>
        <translation>호스트의 &quot;새 저장소&quot; 페이지를 브라우저에서 엽니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+263"/>
        <source>Connect...</source>
        <translation>연결...</translation>
    </message>
    <message>
        <location line="-263"/>
        <source>Paste the new repository&apos;s address.</source>
        <translation>새 저장소의 주소를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save your first version</source>
        <translation>첫 버전 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Tick the files, write what you did, press Commit.</source>
        <translation>파일을 선택하고 한 일을 적은 다음 [커밋]을 누르세요.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to changes</source>
        <translation>변경 사항으로 이동</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Shows the files you changed.</source>
        <translation>변경한 파일을 표시합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+291"/>
        <location line="+2396"/>
        <location line="+77"/>
        <source>Turn on versions for this folder first.</source>
        <translation>먼저 이 폴더에서 버전 관리를 켜세요.</translation>
    </message>
    <message>
        <location line="-2756"/>
        <source>Upload it (push)</source>
        <translation>업로드(푸시)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Sends your commits to the host so they&apos;re safe and shareable.</source>
        <translation>커밋을 호스트로 보내 안전하게 보관하고 공유할 수 있게 합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload your commits to the server (git push).</source>
        <translation>커밋을 서버에 업로드합니다(git push).</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words you will see: a commit is a saved version · push uploads your versions · pull downloads other people&apos;s · a branch is a separate line of work you can merge back. Hover any button to see what it does.</source>
        <translation>자주 보게 될 용어: 커밋은 저장된 버전 · 푸시는 내 버전 업로드 · 풀은 다른 사람의 버전 다운로드 · 브랜치는 나중에 다시 병합할 수 있는 별도의 작업 흐름입니다. 버튼 위에 마우스를 올리면 기능이 표시됩니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+28"/>
        <location line="+3"/>
        <location line="+2058"/>
        <location line="+4"/>
        <source>Abort</source>
        <translation>중단</translation>
    </message>
    <message>
        <location line="-2093"/>
        <source>Stop and put everything back as it was before.</source>
        <translation>중지하고 모든 것을 이전 상태로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2082"/>
        <location line="+4"/>
        <location line="+4"/>
        <source>Continue</source>
        <translation>계속</translation>
    </message>
    <message>
        <location line="-2090"/>
        <source>Finish once every conflict is resolved.</source>
        <translation>모든 충돌을 해결하면 마무리합니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+10"/>
        <source>%n file(s) still have conflicts. Keep mine, keep theirs, or edit the file and press Mark resolved.</source>
        <translation>
            <numerusform>파일 %n개에 아직 충돌이 있습니다. [내 쪽 유지] 또는 [상대 쪽 유지]를 선택하거나, 파일을 편집한 다음 [해결됨으로 표시]를 누르세요.</numerusform>
        </translation>
    </message>
    <message>
        <source>Stop and put the files back as they were before it started?</source>
        <translation type="vanished">중지하고 파일을 시작 전 상태로 되돌리시겠습니까?</translation>
    </message>
    <message>
        <location line="+274"/>
        <source>Branches, remotes, tags and stashes</source>
        <translation>브랜치, 원격, 태그, 스태시</translation>
    </message>
    <message>
        <location line="+39"/>
        <location line="+1"/>
        <source>New branch name</source>
        <translation>새 브랜치 이름</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Create</source>
        <translation>만들기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Make a new branch from where you are now and switch to it.</source>
        <translation>현재 위치에서 새 브랜치를 만들고 전환합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>+ Add remote</source>
        <translation>+ 원격 추가</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connect this repository to a server (GitHub, GitLab, ...).</source>
        <translation>이 저장소를 서버(GitHub, GitLab 등)에 연결합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <location line="+1"/>
        <source>Stash note</source>
        <translation>스태시 메모</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stash</source>
        <translation>스태시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Put your uncommitted changes aside so the files are clean; Pop brings them back (git stash).</source>
        <translation>커밋하지 않은 변경 내용을 잠시 치워 두어 파일을 깨끗한 상태로 만듭니다. [팝]으로 되가져올 수 있습니다(git stash).</translation>
    </message>
    <message>
        <location line="-288"/>
        <location line="+326"/>
        <location line="+40"/>
        <source>History</source>
        <translation>기록</translation>
    </message>
    <message>
        <location line="-29"/>
        <location line="+3314"/>
        <source>Reword...</source>
        <translation>메시지 수정...</translation>
    </message>
    <message>
        <location line="-3314"/>
        <source>Change the message of the selected commits.</source>
        <translation>선택한 커밋의 메시지를 변경합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3313"/>
        <source>Squash...</source>
        <translation>스쿼시...</translation>
    </message>
    <message>
        <location line="-3313"/>
        <source>Join the selected commits into one.</source>
        <translation>선택한 커밋을 하나로 합칩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+3312"/>
        <source>Drop...</source>
        <translation>삭제...</translation>
    </message>
    <message>
        <location line="-3312"/>
        <source>Remove the selected commits from this branch.</source>
        <translation>선택한 커밋을 이 브랜치에서 제거합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reorder or split...</source>
        <translation>순서 변경 또는 분할...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move commits up or down, or split one into several. Shows the new history before anything changes.</source>
        <translation>커밋을 위아래로 옮기거나 하나를 여러 개로 분할합니다. 변경하기 전에 새 기록을 보여 줍니다.</translation>
    </message>
    <message>
        <location line="-341"/>
        <location line="+453"/>
        <location line="+1493"/>
        <source>Changes</source>
        <translation>변경 사항</translation>
    </message>
    <message>
        <location line="-1490"/>
        <source>Tick all</source>
        <translation>모두 선택</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include every changed file in the next commit (git add -A).</source>
        <translation>변경된 모든 파일을 다음 커밋에 포함합니다(git add -A).</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Untick all</source>
        <translation>모두 선택 해제</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Include nothing yet (git reset).</source>
        <translation>아직 아무것도 포함하지 않습니다(git reset).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Discard all...</source>
        <translation>모두 버리기...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Throw away every uncommitted change. Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation>커밋하지 않은 모든 변경 내용을 버립니다. Notepatra가 먼저 사본을 보관하므로 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Discard all changes</source>
        <translation>모든 변경 내용 버리기</translation>
    </message>
    <message>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy first, so Undo in the activity log brings them back.</source>
        <translation type="vanished">새 파일을 포함해 커밋하지 않은 모든 변경 내용을 버리시겠습니까? Notepatra가 먼저 사본을 보관하므로 활동 로그의 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+3192"/>
        <source>Discard</source>
        <translation>버리기</translation>
    </message>
    <message>
        <location line="-3181"/>
        <source>Changed files</source>
        <translation>변경된 파일</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+132"/>
        <location line="+205"/>
        <source>File</source>
        <translation>파일</translation>
    </message>
    <message>
        <location line="-337"/>
        <source>Status</source>
        <translation>상태</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Ticked files go into the next commit. Click a file to see what changed.</source>
        <translation>선택한 파일이 다음 커밋에 포함됩니다. 파일을 클릭하면 변경 내용을 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Describe what you changed</source>
        <translation>변경한 내용을 설명하세요</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Commit message</source>
        <translation>커밋 메시지</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Commit &amp;&amp; Push</source>
        <translation>커밋 &amp;&amp; 푸시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version and upload it to the server in one go.</source>
        <translation>버전을 저장하고 한 번에 서버에 업로드합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save the ticked files as a new version with your message (git commit). Nothing ticked: every change goes in. %1 in the message does the same.</source>
        <translation>선택한 파일을 메시지와 함께 새 버전으로 저장합니다(git commit). 아무것도 선택하지 않으면 모든 변경 내용이 포함됩니다. 메시지 입력란에서 %1을(를) 눌러도 같습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit (Save version)</source>
        <translation>커밋(버전 저장)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Commit</source>
        <translation>커밋</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select a commit in History to see who changed what.</source>
        <translation>[기록]에서 커밋을 선택하면 누가 무엇을 바꿨는지 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Files in this commit</source>
        <translation>이 커밋의 파일</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click a file to compare it with the version before.</source>
        <translation>파일을 클릭하면 이전 버전과 비교할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Checkout</source>
        <translation>체크아웃</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Look at the files exactly as they were in this commit.</source>
        <translation>이 커밋 당시의 파일을 그대로 봅니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2976"/>
        <source>Revert</source>
        <translation>되돌리기</translation>
    </message>
    <message>
        <location line="-2975"/>
        <source>Add a new commit that undoes this one. Safe for commits already on a server.</source>
        <translation>이 커밋을 취소하는 새 커밋을 추가합니다. 이미 서버에 있는 커밋에도 안전합니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+2978"/>
        <source>Cherry-pick</source>
        <translation>체리픽</translation>
    </message>
    <message>
        <location line="-2978"/>
        <source>Copy this commit&apos;s changes onto your branch.</source>
        <translation>이 커밋의 변경 내용을 내 브랜치로 복사합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tag...</source>
        <translation>태그...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Give this commit a name, such as v1.0.</source>
        <translation>이 커밋에 v1.0 같은 이름을 붙입니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Reset here...</source>
        <translation>여기로 리셋...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move your branch back to this commit (soft, mixed or hard).</source>
        <translation>브랜치를 이 커밋으로 되돌립니다(소프트, 혼합, 하드).</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check out %1</source>
        <translation>%1 체크아웃</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your files will show this old version, outside any branch. Switch back to a branch to keep working, or create a branch here.</source>
        <translation>파일이 어떤 브랜치에도 속하지 않은 이 이전 버전으로 표시됩니다. 계속 작업하려면 브랜치로 다시 전환하거나 여기에서 브랜치를 만드세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2739"/>
        <location line="+138"/>
        <source>Check out</source>
        <translation>체크아웃</translation>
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
        <translation>언제든지 버전을 저장하세요. 두 버전을 비교하거나 이전 버전을 되살릴 수 있습니다. Word와 Excel 파일은 내부에서 무엇이 바뀌었는지 보여 줍니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>What did you change? (optional)</source>
        <translation>무엇을 바꾸셨나요? (선택 사항)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Version note</source>
        <translation>버전 메모</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a version</source>
        <translation>버전 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Saves every file in this folder as a new version.</source>
        <translation>이 폴더의 모든 파일을 새 버전으로 저장합니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Saved versions</source>
        <translation>저장된 버전</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>See changes</source>
        <translation>변경 내용 보기</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Show what changed in this version.</source>
        <translation>이 버전에서 무엇이 바뀌었는지 보여 줍니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2196"/>
        <source>Restore this version</source>
        <translation>이 버전 복원</translation>
    </message>
    <message>
        <location line="-2195"/>
        <source>Bring every file back to this version. Your current state is saved as a version first, so nothing is lost.</source>
        <translation>모든 파일을 이 버전으로 되돌립니다. 현재 상태가 먼저 버전으로 저장되므로 잃는 것은 없습니다.</translation>
    </message>
    <message>
        <location line="+29"/>
        <location line="+5"/>
        <source>Files in this version</source>
        <translation>이 버전의 파일</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Change</source>
        <translation>변경</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Click a file to see what changed.</source>
        <translation>파일을 클릭하면 변경 내용을 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Keep versions of your work</source>
        <translation>작업 버전 보관하기</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Turn on versions for this folder</source>
        <translation>이 폴더에서 버전 관리 켜기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starts keeping versions of this folder (git init). Nothing is uploaded anywhere.</source>
        <translation>이 폴더의 버전 보관을 시작합니다(git init). 아무 곳에도 업로드하지 않습니다.</translation>
    </message>
    <message>
        <location line="-732"/>
        <location line="+735"/>
        <source>Clone a repository...</source>
        <translation>저장소 복제...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open another folder...</source>
        <translation>다른 폴더 열기...</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Pick a different folder.</source>
        <translation>다른 폴더를 선택합니다.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Back</source>
        <translation>뒤로</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Back to the list</source>
        <translation>목록으로 돌아가기</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>What changed</source>
        <translation>변경 내용</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+40"/>
        <source>Git activity</source>
        <translation>Git 활동</translation>
    </message>
    <message>
        <location line="-39"/>
        <location line="+2"/>
        <source>what the buttons ran, and what it did</source>
        <translation>버튼이 실행한 명령과 그 결과</translation>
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
        <translation>실행 취소</translation>
    </message>
    <message>
        <location line="-4207"/>
        <source>What you can do with this row (the same menu as a right-click)</source>
        <translation>이 행으로 할 수 있는 작업(마우스 오른쪽 클릭과 같은 메뉴)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Row menu</source>
        <translation>행 메뉴</translation>
    </message>
    <message>
        <location line="+453"/>
        <source>Put things back as they were before this. You type the word undo to confirm.</source>
        <translation>이 작업 이전 상태로 되돌립니다. 확인하려면 &apos;실행취소&apos;를 입력합니다.</translation>
    </message>
    <message>
        <location line="+377"/>
        <source>Stop and put the files back as they were before it started? The merge or rebase can&apos;t be picked up again afterwards.</source>
        <translation>중지하고 파일을 시작하기 전 상태로 되돌리시겠습니까? 병합이나 리베이스는 나중에 다시 이어서 할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Every version saved, newest first, with its branches. Select one to see what it changed.</source>
        <translation>저장된 모든 버전을 최신순으로 브랜치와 함께 보여 줍니다. 하나를 선택하면 무엇이 바뀌었는지 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The files you changed since the last version: tick them, say what you did, Commit.</source>
        <translation>마지막 버전 이후 변경한 파일입니다. 파일을 선택하고 한 일을 적은 다음 [커밋]을 누르세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Branches</source>
        <translation>브랜치</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Branches, servers, tags and stashes. Right-click one for what you can do with it.</source>
        <translation>브랜치, 서버, 태그, 스태시입니다. 항목을 마우스 오른쪽 버튼으로 클릭하면 할 수 있는 작업이 표시됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Connect</source>
        <translation>연결</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Where this repository syncs: the server&apos;s address, your SSH key, cloning.</source>
        <translation>이 저장소가 동기화되는 곳: 서버 주소, SSH 키, 복제.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Your own terminal, open in this repository.</source>
        <translation>이 저장소에서 열린 내 터미널입니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Activity</source>
        <translation>활동</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What every button ran and what it did, with Undo for each.</source>
        <translation>각 버튼이 실행한 명령과 그 결과입니다. 각각 [실행 취소]로 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+69"/>
        <source>Focus</source>
        <translation>집중 모드</translation>
    </message>
    <message>
        <source>Give this task the whole tab: the bar above and the guide go (Ctrl+Alt+F; Esc brings them back).</source>
        <translation type="vanished">이 작업에 탭 전체를 사용합니다. 위쪽 막대와 가이드가 숨겨집니다(Ctrl+Alt+F; Esc 키를 누르면 다시 표시됨).</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Leave focus</source>
        <translation>집중 모드 종료</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Where this repository syncs</source>
        <translation>이 저장소가 동기화되는 곳</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Add a server, or change one, and test that you can sign in.</source>
        <translation>서버를 추가하거나 변경하고 로그인할 수 있는지 테스트합니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Choose the SSH key this repository signs in with: any key file, in any folder.</source>
        <translation>이 저장소가 로그인할 때 사용할 SSH 키를 선택합니다. 어느 폴더에 있는 키 파일이든 사용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy a repository from a server to a folder you choose.</source>
        <translation>서버에서 선택한 폴더로 저장소를 복사합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>More for each server (change its address, rename, remove, open it in the browser) is in Branches: right-click the server.</source>
        <translation>서버별 추가 작업(주소 변경, 이름 바꾸기, 제거, 브라우저에서 열기)은 [브랜치]에 있습니다. 서버를 마우스 오른쪽 버튼으로 클릭하세요.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Not connected to a server yet. Connect... adds one, so you can upload (push) and get the latest (pull).</source>
        <translation>아직 서버에 연결되지 않았습니다. [연결...]로 서버를 추가하면 업로드(푸시)하고 최신 내용을 가져올(풀) 수 있습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>%1 to get, %2 to upload</source>
        <translation>가져오기: %1, 업로드: %2</translation>
    </message>
    <message>
        <location line="+307"/>
        <source>Throw away every change you have not committed, new files included? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>새 파일을 포함해 커밋하지 않은 모든 변경 내용을 버리시겠습니까? Notepatra가 사본을 최소 14일 동안 보관하므로 [활동]의 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+464"/>
        <source>Put things back as they were before the selected action.</source>
        <translation>선택한 작업 이전 상태로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Show the activity log and the terminal</source>
        <translation>활동 로그와 터미널 표시</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Time</source>
        <translation>시간</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>What</source>
        <translation>내용</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>From</source>
        <translation>출처</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Result</source>
        <translation>결과</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Commands and output</source>
        <translation>명령과 출력</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select an action to see the exact commands, their output, and what it did.</source>
        <translation>작업을 선택하면 정확한 명령, 출력, 수행한 내용을 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Your terminal</source>
        <translation>내 터미널</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>type any command; the panels above follow along</source>
        <translation>아무 명령이나 입력하세요. 위의 패널이 따라서 업데이트됩니다</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>opening...</source>
        <translation>여는 중...</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Git is not installed on this computer. Install it from git-scm.com, then open this tab again.</source>
        <translation>이 컴퓨터에 Git이 설치되어 있지 않습니다. git-scm.com에서 설치한 다음 이 탭을 다시 여세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open a file from a project, or choose a folder.</source>
        <translation>프로젝트의 파일을 열거나 폴더를 선택하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 is your home folder. Choose a project folder inside it to keep versions of.</source>
        <translation>%1은(는) 홈 폴더입니다. 버전을 보관할 프로젝트 폴더를 그 안에서 선택하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 doesn&apos;t keep versions yet. Turn them on to save versions of your files and bring old ones back; nothing is uploaded unless you connect a server.</source>
        <translation>%1은(는) 아직 버전을 보관하지 않습니다. 켜면 파일의 버전을 저장하고 이전 버전을 되살릴 수 있습니다. 서버를 연결하지 않으면 아무것도 업로드되지 않습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>no versions yet</source>
        <translation>아직 버전 없음</translation>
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
            <numerusform>커밋 %n개를 불러왔습니다. 스크롤하면 더 불러옵니다</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n commit(s)</source>
        <translation>
            <numerusform>커밋 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+202"/>
        <source>Make the window taller to see this step&apos;s buttons.</source>
        <translation>이 단계의 버튼을 보려면 창을 더 길게 늘리세요.</translation>
    </message>
    <message>
        <location line="+328"/>
        <source>Git couldn&apos;t read this repository. Was the folder moved or deleted?</source>
        <translation>Git이 이 저장소를 읽을 수 없습니다. 폴더가 이동되었거나 삭제되었나요?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Git couldn&apos;t read this repository: %1</source>
        <translation>Git이 이 저장소를 읽을 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>No versions saved yet. Press Save a version to keep the first one.</source>
        <translation>아직 저장된 버전이 없습니다. [버전 저장]을 눌러 첫 버전을 보관하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Nothing changed since the last version.</source>
        <translation>마지막 버전 이후 변경된 내용이 없습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n file(s) changed since the last version.</source>
        <translation>
            <numerusform>마지막 버전 이후 파일 %n개가 변경되었습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Versions of %1</source>
        <translation>%1의 버전</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>no branch (%1)</source>
        <translation>브랜치 없음(%1)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(not on a server yet)</source>
        <translation>(아직 서버에 없음)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Publish branch</source>
        <translation>브랜치 게시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upload this branch to the server for the first time (git push -u).</source>
        <translation>이 브랜치를 처음으로 서버에 업로드합니다(git push -u).</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This branch isn&apos;t connected to a server branch yet. Publish it first.</source>
        <translation>이 브랜치는 아직 서버 브랜치에 연결되지 않았습니다. 먼저 게시하세요.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Local branches</source>
        <translation>로컬 브랜치</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>local only</source>
        <translation>로컬 전용</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 is only on this computer. Right-click &gt; Publish to upload it.</source>
        <translation>%1은(는) 이 컴퓨터에만 있습니다. 업로드하려면 마우스 오른쪽 버튼 &gt; [게시]를 선택하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 follows %2. Click to switch to it.</source>
        <translation>%1은(는) %2을(를) 따릅니다. 클릭하면 전환합니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>You&apos;re on %1.</source>
        <translation>현재 %1에 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remotes</source>
        <translation>원격</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>%1 on the server. Double-click to work on it here.</source>
        <translation>서버의 %1입니다. 두 번 클릭하면 여기에서 작업할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No server yet</source>
        <translation>아직 서버 없음</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tags</source>
        <translation>태그</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Stashes</source>
        <translation>스태시</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Right-click it, or press Enter, to Pop (bring back) or Drop (throw away).</source>
        <translation>마우스 오른쪽 버튼을 클릭하거나 Enter 키를 눌러 [팝](되가져오기) 또는 [삭제](버리기)를 선택하세요.</translation>
    </message>
    <message>
        <location line="+59"/>
        <location line="+239"/>
        <source>Renamed from %1</source>
        <translation>%1에서 이름 바뀜</translation>
    </message>
    <message>
        <location line="-231"/>
        <source>Changes: couldn&apos;t be read</source>
        <translation>변경 사항: 읽을 수 없음</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Changes: none, everything is saved</source>
        <translation>변경 사항: 없음, 모두 저장됨</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+2"/>
        <source>Changes (%1)</source>
        <translation>변경 사항(%1)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>this version (no branch is checked out)</source>
        <translation>이 버전(체크아웃된 브랜치 없음)</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Commit will save %n changed file(s) as a new version on %1.</source>
        <translation>
            <numerusform>[커밋]하면 변경한 파일 %n개가 %1에 새 버전으로 저장됩니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>Commit will save %n ticked file(s) as a new version on %1; the other changes stay as they are.</source>
        <translation>
            <numerusform>[커밋]하면 선택한 파일 %n개가 %1에 새 버전으로 저장됩니다. 나머지 변경 내용은 그대로 남습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Commit and Push also uploads it to %1. Nothing is lost: Undo takes a commit back.</source>
        <translation>[커밋 &amp; 푸시]는 %1에도 업로드합니다. 잃는 것은 없습니다. [실행 취소]로 커밋을 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Merging into %1</source>
        <translation>%1(으)로 병합하는 중</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Merging %1 into %2</source>
        <translation>%1을(를) %2(으)로 병합하는 중</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue merge</source>
        <translation>병합 계속</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Abort merge</source>
        <translation>병합 중단</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>History rewrite paused, so you can split a commit: save the pieces as commits, then Continue</source>
        <translation>커밋을 분할할 수 있도록 기록 다시 쓰기가 일시 중지되었습니다. 나눈 부분을 커밋으로 저장한 다음 [계속]을 누르세요</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Rewriting history</source>
        <translation>기록을 다시 쓰는 중</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Abort rewrite</source>
        <translation>다시 쓰기 중단</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copying a commit (cherry-pick)</source>
        <translation>커밋 복사 중(체리픽)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reverting a commit</source>
        <translation>커밋 되돌리는 중</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&lt;b&gt;%1&lt;/b&gt; — resolve the conflicts, then continue</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; — 충돌을 해결한 다음 계속하세요</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Keep mine</source>
        <translation>내 쪽 유지</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Use your version of %1.</source>
        <translation>%1의 내 버전을 사용합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep theirs</source>
        <translation>상대 쪽 유지</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use the incoming version of %1.</source>
        <translation>%1의 들어오는 버전을 사용합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open in editor</source>
        <translation>편집기에서 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Choose line by line in the editor, then press Mark resolved.</source>
        <translation>편집기에서 줄 단위로 선택한 다음 [해결됨으로 표시]를 누르세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Mark resolved</source>
        <translation>해결됨으로 표시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>You fixed %1 by hand: use it as it is now.</source>
        <translation>%1을(를) 직접 수정했다면 현재 내용 그대로 사용합니다.</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>%1 still has conflict markers (&lt;&lt;&lt;&lt;&lt;&lt;&lt; or &gt;&gt;&gt;&gt;&gt;&gt;&gt;). Choose a side, or edit them out first.</source>
        <translation>%1에 아직 충돌 표시(&lt;&lt;&lt;&lt;&lt;&lt;&lt; 또는 &gt;&gt;&gt;&gt;&gt;&gt;&gt;)가 남아 있습니다. 한쪽을 선택하거나 먼저 편집해서 제거하세요.</translation>
    </message>
    <message numerus="yes">
        <location line="+15"/>
        <source>and %n more file(s)</source>
        <translation>
            <numerusform>외 파일 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Finish.</source>
        <translation>마무리합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Resolve every file first.</source>
        <translation>먼저 모든 파일을 해결하세요.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Step %1 done</source>
        <translation>%1단계 완료</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Step %1 to do</source>
        <translation>%1단계 할 일</translation>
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
            <numerusform>이 버전의 파일 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>%1 in %2</source>
        <translation>%2의 %1</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>(nothing)</source>
        <translation>(없음)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>%1: your changes</source>
        <translation>%1: 내 변경 내용</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Last commit</source>
        <translation>마지막 커밋</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Working copy</source>
        <translation>작업 사본</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>Comparing...</source>
        <translation>비교하는 중...</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Are you sure?</source>
        <translation>계속하시겠습니까?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go ahead</source>
        <translation>계속 진행</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>Reading the server&apos;s key...</source>
        <translation>서버의 키를 읽는 중...</translation>
    </message>
    <message>
        <location line="+33"/>
        <source>Done.</source>
        <translation>완료되었습니다.</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>%1: done.</source>
        <translation>%1: 완료되었습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>That didn&apos;t work.</source>
        <translation>작업이 실패했습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use Add remote &gt; Test connection to check the address and sign-in.</source>
        <translation>[원격 추가] &gt; [연결 테스트]로 주소와 로그인을 확인하세요.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Connect a server first: Add remote, then Push.</source>
        <translation>먼저 서버를 연결하세요: [원격 추가]한 다음 [푸시]하세요.</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>There is no other branch to merge yet.</source>
        <translation>아직 병합할 다른 브랜치가 없습니다.</translation>
    </message>
    <message>
        <location line="+80"/>
        <location line="+117"/>
        <source>Checking %1...</source>
        <translation>%1 확인하는 중...</translation>
    </message>
    <message>
        <location line="-100"/>
        <location line="+115"/>
        <source>Connected. The repository is there and you can read it.</source>
        <translation>연결되었습니다. 저장소가 있으며 읽을 수 있습니다.</translation>
    </message>
    <message>
        <source>The server wants you to sign in. For HTTPS, git asks for your token the first time; for SSH, add your public key to your account.</source>
        <translation type="vanished">서버에 로그인해야 합니다. HTTPS는 처음에 git이 토큰을 묻고, SSH는 공개 키를 계정에 추가해야 합니다.</translation>
    </message>
    <message>
        <location line="-110"/>
        <source>Nothing found at that address. Check it, and that the repository exists and you have access.</source>
        <translation>해당 주소에서 아무것도 찾을 수 없습니다. 주소를 확인하고 저장소가 있는지, 접근 권한이 있는지 확인하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Couldn&apos;t reach the server. Check your internet connection and the address.</source>
        <translation>서버에 연결할 수 없습니다. 인터넷 연결과 주소를 확인하세요.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Adding %1...</source>
        <translation>%1 추가하는 중...</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>Choose a folder that doesn&apos;t exist yet; the copy goes there.</source>
        <translation>아직 없는 폴더를 선택하세요. 사본이 그곳에 만들어집니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cloning...</source>
        <translation>복제하는 중...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Clone</source>
        <translation>복제</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>Turning on versions</source>
        <translation>버전 관리를 켜는 중</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Write a short message saying what you changed.</source>
        <translation>무엇을 바꿨는지 짧은 메시지를 적으세요.</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>Version of %1</source>
        <translation>%1의 버전</translation>
    </message>
    <message>
        <location line="+43"/>
        <source>Bring every file back to the version from %1? Your current files are saved as a version first, so you can come back to them.</source>
        <translation>모든 파일을 %1의 버전으로 되돌리시겠습니까? 현재 파일이 먼저 버전으로 저장되므로 나중에 다시 돌아올 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Restore</source>
        <translation>복원</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Select one or more commits in History first.</source>
        <translation>먼저 [기록]에서 커밋을 하나 이상 선택하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Switch to a branch first; history is rewritten on a branch.</source>
        <translation>먼저 브랜치로 전환하세요. 기록 다시 쓰기는 브랜치에서 수행됩니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Only commits of the current branch, counted from the newest, can be rewritten. Pick commits on %1.</source>
        <translation>현재 브랜치에서 최신 커밋부터 이어지는 커밋만 다시 쓸 수 있습니다. %1의 커밋을 선택하세요.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>The range includes a merge commit (%1); merges can&apos;t be rewritten here.</source>
        <translation>범위에 병합 커밋(%1)이 포함되어 있습니다. 여기에서는 병합을 다시 쓸 수 없습니다.</translation>
    </message>
    <message>
        <location line="+126"/>
        <source>done</source>
        <translation>완료</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>failed</source>
        <translation>실패</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>paused</source>
        <translation>일시 중지</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undone</source>
        <translation>실행 취소됨</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+59"/>
        <location line="+3"/>
        <source>Already undone.</source>
        <translation>이미 실행 취소되었습니다.</translation>
    </message>
    <message>
        <location line="-60"/>
        <location line="+62"/>
        <source>Nothing to undo.</source>
        <translation>실행 취소할 것이 없습니다.</translation>
    </message>
    <message>
        <location line="-56"/>
        <location line="+64"/>
        <source>What this did: %1</source>
        <translation>수행한 작업: %1</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>exit 0</source>
        <translation>종료 0</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+63"/>
        <source>exit %1</source>
        <translation>종료 %1</translation>
    </message>
    <message>
        <location line="-26"/>
        <source>Select an action in the list to undo it.</source>
        <translation>실행 취소하려면 목록에서 작업을 선택하세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>from the %1</source>
        <translation>%1에서</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Problem: %1</source>
        <translation>문제: %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ok</source>
        <translation>성공</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>That action is already undone.</source>
        <translation>해당 작업은 이미 실행 취소되었습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>That action is no longer in the log.</source>
        <translation>해당 작업이 더 이상 로그에 없습니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+13"/>
        <source>Undo anyway</source>
        <translation>그래도 실행 취소</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Undo: %1</source>
        <translation>실행 취소: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>This puts things back as they were before: %1</source>
        <translation>다음 작업 이전 상태로 되돌립니다: %1</translation>
    </message>
    <message>
        <location line="+55"/>
        <source>Switch to %1</source>
        <translation>%1(으)로 전환</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1

Switch anyway? Notepatra keeps a copy of your edits first, so Undo brings them back.</source>
        <translation>%1

그래도 전환하시겠습니까? Notepatra가 먼저 편집 내용의 사본을 보관하므로 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Switch anyway</source>
        <translation>그래도 전환</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Publish to %1</source>
        <translation>%1에 게시</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+103"/>
        <source>Merge into %1</source>
        <translation>%1(으)로 병합</translation>
    </message>
    <message>
        <location line="-101"/>
        <location line="+68"/>
        <source>Rename...</source>
        <translation>이름 바꾸기...</translation>
    </message>
    <message>
        <location line="-67"/>
        <source>Rename branch</source>
        <translation>브랜치 이름 바꾸기</translation>
    </message>
    <message>
        <location line="+0"/>
        <location line="+68"/>
        <source>New name for %1:</source>
        <translation>%1의 새 이름:</translation>
    </message>
    <message>
        <location line="-57"/>
        <source>Delete...</source>
        <translation>삭제...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+8"/>
        <source>Delete branch</source>
        <translation>브랜치 삭제</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Delete the branch %1 on this computer? Undo brings it back.</source>
        <translation>이 컴퓨터에서 %1 브랜치를 삭제하시겠습니까? [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+128"/>
        <source>Delete</source>
        <translation>삭제</translation>
    </message>
    <message>
        <location line="-122"/>
        <source>Delete anyway</source>
        <translation>그래도 삭제</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+72"/>
        <source>Push %1 here</source>
        <translation>%1을(를) 여기로 푸시</translation>
    </message>
    <message>
        <location line="-64"/>
        <source>Copy address</source>
        <translation>주소 복사</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open on %1</source>
        <translation>%1에서 열기</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Delete tag...</source>
        <translation>태그 삭제...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Delete the tag %1 on this computer? Undo brings it back.</source>
        <translation>이 컴퓨터에서 %1 태그를 삭제하시겠습니까? [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>Throw away your changes to %1? Notepatra keeps a copy for at least 14 days, so Undo in Activity brings them back.</source>
        <translation>%1의 변경 내용을 버리시겠습니까? Notepatra가 사본을 최소 14일 동안 보관하므로 [활동]의 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="-3536"/>
        <location line="+3348"/>
        <source>SSH key...</source>
        <translation>SSH 키...</translation>
    </message>
    <message>
        <location line="-3465"/>
        <source>Give this task the whole tab: the bar above and the guide go (%1; Esc brings them back).</source>
        <extracomment>%1 is the Focus shortcut, e.g. Ctrl+Alt+F.</extracomment>
        <translation>이 작업에 탭 전체를 사용합니다. 위쪽 막대와 가이드가 숨겨집니다(%1; Esc 키를 누르면 다시 표시됨).</translation>
    </message>
    <message>
        <location line="+2683"/>
        <source>The server wants you to sign in. Paste an access token above and try again, or switch to SSH and add your public key.</source>
        <translation>서버에서 로그인을 요구합니다. 위에 액세스 토큰을 붙여넣고 다시 시도하거나, SSH로 전환하여 공개 키를 추가하세요.</translation>
    </message>
    <message>
        <location line="+784"/>
        <source>Change address...</source>
        <translation>주소 변경...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Change address</source>
        <translation>주소 변경</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New address for %1:</source>
        <translation>%1의 새 주소:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Rename remote</source>
        <translation>원격 이름 바꾸기</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Remove...</source>
        <translation>제거...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove remote</source>
        <translation>원격 제거</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Forget the server %1? Nothing on the server is deleted.</source>
        <translation>서버 %1을(를) 목록에서 지우시겠습니까? 서버의 내용은 아무것도 삭제되지 않습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Remove</source>
        <translation>제거</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Work on it here (track)</source>
        <translation>여기에서 작업(추적)</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Delete on server...</source>
        <translation>서버에서 삭제...</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+4"/>
        <source>Delete on server</source>
        <translation>서버에서 삭제</translation>
    </message>
    <message>
        <location line="-3"/>
        <source>Delete the branch %1 from the server %2? Other people lose it too. Undo can put it back.</source>
        <translation>서버 %2에서 %1 브랜치를 삭제하시겠습니까? 다른 사람도 이 브랜치를 잃게 됩니다. [실행 취소]로 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Push tag to %1</source>
        <translation>태그를 %1에 푸시</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Delete tag</source>
        <translation>태그 삭제</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Pop (bring back)</source>
        <translation>팝(되가져오기)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply (keep it in the list)</source>
        <translation>적용(목록에 유지)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Drop (throw away)...</source>
        <translation>삭제(버리기)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop stash</source>
        <translation>스태시 삭제</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Throw away these put-aside changes? Undo brings them back.</source>
        <translation>잠시 치워 둔 이 변경 내용을 버리시겠습니까? [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Drop</source>
        <translation>삭제</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Create branch here...</source>
        <translation>여기에 브랜치 만들기...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>New branch</source>
        <translation>새 브랜치</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Name of the new branch at %1:</source>
        <translation>%1에 만들 새 브랜치의 이름:</translation>
    </message>
    <message>
        <location line="+28"/>
        <source>Copy commit id</source>
        <translation>커밋 ID 복사</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Show changes</source>
        <translation>변경 내용 보기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open file</source>
        <translation>파일 열기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Discard changes...</source>
        <translation>변경 내용 버리기...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Discard changes</source>
        <translation>변경 내용 버리기</translation>
    </message>
    <message>
        <source>Throw away your changes to %1? Notepatra keeps a copy first, so Undo brings them back.</source>
        <translation type="vanished">%1의 변경 내용을 버리시겠습니까? Notepatra가 먼저 사본을 보관하므로 [실행 취소]로 되살릴 수 있습니다.</translation>
    </message>
</context>
<context>
    <name>GitTrustHostDialog</name>
    <message>
        <location filename="../src/gittool_dialogs.cpp" line="-102"/>
        <source>Trust this server?</source>
        <translation>이 서버를 신뢰하시겠습니까?</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before, and its key couldn&apos;t be read.</source>
        <translation>이 컴퓨터는 이전에 &lt;b&gt;%1&lt;/b&gt;에 연결한 적이 없으며, 서버의 키를 읽을 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>This computer hasn&apos;t connected to &lt;b&gt;%1&lt;/b&gt; before. ssh only signs in to a server you have said you trust. The server identifies itself with:</source>
        <translation>이 컴퓨터는 이전에 &lt;b&gt;%1&lt;/b&gt;에 연결한 적이 없습니다. ssh는 신뢰한다고 지정한 서버에만 로그인합니다. 이 서버는 다음 키로 자신을 식별합니다:</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>The server key&apos;s fingerprint. Select it to copy.</source>
        <translation>서버 키의 지문입니다. 선택하면 복사할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>You can also accept it from a terminal: ssh -T git@%1</source>
        <translation>터미널에서 수락할 수도 있습니다: ssh -T git@%1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This is NOT the key %1 publishes. Something between you and the server may be answering in its place. Don&apos;t go on from this network.</source>
        <translation>이 키는 %1이(가) 공개한 키가 아닙니다. 사용자와 서버 사이의 무언가가 서버 대신 응답하고 있을 수 있습니다. 이 네트워크에서는 계속하지 마세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This matches the key %1 publishes.</source>
        <translation>%1이(가) 공개한 키와 일치합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare it with the fingerprint the server&apos;s owner publishes (hosts list theirs in their SSH help) before you trust it.</source>
        <translation>신뢰하기 전에 서버 소유자가 공개한 지문과 비교하세요(호스트는 SSH 도움말에 자신의 지문을 게시합니다).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Trusting it adds the server to this computer&apos;s list of known servers (known_hosts). Then your key&apos;s passphrase is asked for, if it has one.</source>
        <translation>신뢰하면 이 서버가 이 컴퓨터의 알려진 서버 목록(known_hosts)에 추가됩니다. 그런 다음 키에 암호 문구가 있으면 암호 문구를 묻습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Don&apos;t connect. Nothing is changed.</source>
        <translation>연결하지 않습니다. 아무것도 변경되지 않습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trust and continue</source>
        <translation>신뢰하고 계속</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remember this server and go on with what you started.</source>
        <translation>이 서버를 기억하고 시작한 작업을 계속합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>There is no key that can be trusted.</source>
        <translation>신뢰할 수 있는 키가 없습니다.</translation>
    </message>
</context>
<context>
    <name>GitUndoDialog</name>
    <message>
        <location line="+1612"/>
        <source>Undo: %1</source>
        <translation>실행 취소: %1</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This puts things back as they were before:</source>
        <translation>다음 작업 이전 상태로 되돌립니다:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>How should this be undone?</source>
        <translation>어떻게 실행 취소할까요?</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>This rewrites the branch on the server. Anyone who already fetched it will have commits the server no longer has.</source>
        <translation>서버의 브랜치를 다시 씁니다. 이미 페치한 사람에게는 서버에 더 이상 없는 커밋이 남게 됩니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>I understand, move the server back</source>
        <translation>이해했습니다. 서버를 되돌립니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>undo</source>
        <translation>실행취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 to go ahead:</source>
        <translation>계속하려면 %1을(를) 입력하세요:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Type %1 to go ahead</source>
        <translation>계속하려면 %1을(를) 입력하세요</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo changes your files or branches, so it asks for a word first.</source>
        <translation>실행 취소는 파일이나 브랜치를 변경하므로 먼저 확인 단어를 입력해야 합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undo</source>
        <translation>실행 취소</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Put things back as described above. Type the word first.</source>
        <translation>위에 설명한 대로 되돌립니다. 먼저 확인 단어를 입력하세요.</translation>
    </message>
    <message>
        <location line="+59"/>
        <source>Put things back as described above.</source>
        <translation>위에 설명한 대로 되돌립니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Type %1 above first.</source>
        <translation>먼저 위에 %1을(를) 입력하세요.</translation>
    </message>
</context>
<context>
    <name>GutterHunkPopup</name>
    <message>
        <location filename="../src/gutter_hunk_popup.cpp" line="+78"/>
        <source>Hunk · lines %1–%2</source>
        <translation>헝크 · %1–%2줄</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deletion at line %1</source>
        <translation>%1줄에서 삭제</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hunk · line %1</source>
        <translation>헝크 · %1줄</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stage Hunk</source>
        <translation>헝크 스테이징</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Revert Hunk</source>
        <translation>헝크 되돌리기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Diff</source>
        <translation>diff 복사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --cached for this hunk only</source>
        <translation>이 헝크에만 git apply --cached</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>git apply --reverse — discard this hunk in the working copy</source>
        <translation>git apply --reverse — 작업 사본에서 이 헝크 버리기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy unified-diff text to clipboard</source>
        <translation>unified diff 텍스트를 클립보드에 복사</translation>
    </message>
    <message>
        <location line="+62"/>
        <source>Stage failed (%1): %2</source>
        <translation>스테이징 실패(%1): %2</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Revert failed (%1): %2</source>
        <translation>되돌리기 실패(%1): %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Cannot synthesize patch (%1).</source>
        <translation>패치를 만들 수 없습니다(%1).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copied!</source>
        <translation>복사했습니다!</translation>
    </message>
</context>
<context>
    <name>HexEditorDialog</name>
    <message>
        <location filename="../src/hexeditor.cpp" line="+20"/>
        <source>Hex Editor — %1</source>
        <translation>16진수 편집기 — %1</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Error: Cannot open file</source>
        <translation>오류: 파일을 열 수 없습니다</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>File: %1 | Size: %2 bytes | Showing: %3 bytes</source>
        <translation>파일: %1 | 크기: %2바이트 | 표시: %3바이트</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[Showing first %1 of %2 bytes]&lt;/span&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#DCDCAA;&apos;&gt;[%2바이트 중 처음 %1바이트 표시]&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>HttpEditorSupport</name>
    <message>
        <location filename="../src/http_editor_support.cpp" line="+98"/>
        <source>Send Request</source>
        <translation>요청 보내기</translation>
    </message>
</context>
<context>
    <name>HttpFile</name>
    <message>
        <location filename="../src/http_file.cpp" line="+370"/>
        <source>%1 at offset %2</source>
        <translation>오프셋 %2의 %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>top level is not an object</source>
        <translation>최상위 수준이 개체가 아닙니다</translation>
    </message>
</context>
<context>
    <name>InlineEditDialog</name>
    <message>
        <location filename="../src/inlineedit.cpp" line="+51"/>
        <source>Inline Edit</source>
        <translation>인라인 편집</translation>
    </message>
    <message numerus="yes">
        <location line="+20"/>
        <source>%1 · %n line(s)</source>
        <extracomment>%1 = language name, %n = number of selected lines</extracomment>
        <translation>
            <numerusform>%1 · %n줄</numerusform>
        </translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Tell me what you want… (e.g. &quot;convert to async/await&quot;, &quot;add error handling&quot;, &quot;rewrite as one expression&quot;)</source>
        <translation>원하는 작업을 입력하세요… (예: &quot;async/await로 변환&quot;, &quot;오류 처리 추가&quot;, &quot;하나의 식으로 다시 작성&quot;)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+36"/>
        <location line="+52"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="-87"/>
        <source>Send</source>
        <translation>보내기</translation>
    </message>
    <message>
        <location line="+23"/>
        <location line="+148"/>
        <source>Generating…</source>
        <translation>생성 중…</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>&lt;span style=&apos;color:%1&apos;&gt;red&lt;/span&gt; = removed · &lt;span style=&apos;color:%2&apos;&gt;green&lt;/span&gt; = added</source>
        <translation>&lt;span style=&apos;color:%1&apos;&gt;빨간색&lt;/span&gt; = 제거됨 · &lt;span style=&apos;color:%2&apos;&gt;녹색&lt;/span&gt; = 추가됨</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Apply</source>
        <translation>적용</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Retry</source>
        <translation>다시 시도</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>AI returned an empty response. Try a different instruction or model.</source>
        <translation>AI가 빈 응답을 반환했습니다. 다른 지시나 모델을 사용해 보세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI request failed: %1</source>
        <translation>AI 요청 실패: %1</translation>
    </message>
</context>
<context>
    <name>InstallKind</name>
    <message>
        <location filename="../src/install_kind.cpp" line="+99"/>
        <source>MSI installer</source>
        <translation>MSI 설치 프로그램</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>per-user setup</source>
        <translation>사용자별 설치</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>portable zip</source>
        <translation>포터블 zip</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>unknown</source>
        <comment>install kind</comment>
        <translation>알 수 없음</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <location filename="../src/mainwindow.cpp" line="+1014"/>
        <source>&lt;h1&gt;Notepatra Help Guide&lt;/h1&gt;
&lt;p&gt;Open this guide from the top &lt;b&gt;?&lt;/b&gt; menu whenever you need to understand what a built-in tool does or where a feature lives. The icon row exposes the major workflows quickly; the menus expose the rest of the editor.&lt;/p&gt;

</source>
        <translation>&lt;h1&gt;Notepatra 도움말 가이드&lt;/h1&gt;
&lt;p&gt;기본 제공 도구가 하는 일이나 기능의 위치를 알고 싶을 때마다 상단 &lt;b&gt;?&lt;/b&gt; 메뉴에서 이 가이드를 여세요. 아이콘 행에서는 주요 작업 흐름을 빠르게 사용할 수 있고, 메뉴에서는 편집기의 나머지 기능을 사용할 수 있습니다.&lt;/p&gt;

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
        <translation>&lt;h2&gt;시작하기&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;파일 만들기 및 열기:&lt;/b&gt; &lt;code&gt;Ctrl+N&lt;/code&gt;, &lt;code&gt;Ctrl+O&lt;/code&gt;, 끌어서 놓기 또는 파일 메뉴를 사용하세요.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;작업 저장 및 복원:&lt;/b&gt; 세션 복원과 비정상 종료 복구가 기본 제공됩니다. 수정된 파일은 복구 저장소에 자동 저장됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;작업 영역 탐색:&lt;/b&gt; 폴더를 작업 영역으로 열고 &lt;code&gt;Ctrl+Shift+E&lt;/code&gt;로 사이드바에서 파일을 찾아보세요.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;상태 표시줄:&lt;/b&gt; 하단 표시줄에 줄, 열, 언어, 인코딩, EOL 모드, 줄 수, 길이, 단어 수가 표시됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;기능의 위치:&lt;/b&gt; 주요 기본 제공 도구는 아이콘 행, 기본 제공 도구와 포매터 패널은 &lt;b&gt;도구&lt;/b&gt; 메뉴, 작은 도우미는 &lt;b&gt;유틸리티&lt;/b&gt; 메뉴, 설치한 플러그인은 &lt;b&gt;플러그인&lt;/b&gt; 메뉴를 사용하세요. macOS에서는 유틸리티와 플러그인이 도구 메뉴 끝에 있습니다.&lt;/li&gt;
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
        <translation>&lt;h2&gt;핵심 편집 기능&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;구문 강조:&lt;/b&gt; 언어 메뉴를 사용하거나 파일 확장자 감지를 이용하세요. Notepatra는 Python, JavaScript, C/C++, Java, SQL, JSON, HTML, CSS, Bash, YAML, Markdown, Lua 등 다양한 렉서를 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;코드 편집 도구:&lt;/b&gt; 실행 취소/다시 실행, 여러 탭 편집, 괄호 짝 맞추기, 책갈피, 줄 복제, 줄 이동, 주석 전환, 공백 정리, EOL 변환, 대/소문자 변환이 기본 제공됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;검색:&lt;/b&gt; 찾기, 바꾸기, 정규식 검색, 파일에서 찾기, 줄로 이동, 책갈피 탐색, 결과 패널 탐색이 통합되어 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;보기 제어:&lt;/b&gt; 자동 줄 바꿈, 접기/펼치기, 공백 및 EOL 표시, 들여쓰기 안내선, 확대/축소, 전체 화면을 보기 메뉴에서 사용할 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;테마와 글꼴:&lt;/b&gt; &lt;b&gt;설정 &amp;gt; 테마&lt;/b&gt;에서 밝게, 어둡게, Monokai 중에서 전환하세요. 기본 편집기 글꼴은 앱 전체에서 차분하고 눈이 편하도록 조정되어 있습니다.&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;기본 제공 도구 행&lt;/h2&gt;
&lt;h3&gt;AI 어시스턴트&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;탭으로 열리며 로컬 Ollama 모델과 함께 동작합니다.&lt;/li&gt;
&lt;li&gt;코드 설명, 버그 찾기, 리팩터링, 테스트 생성, 주석 추가, 변환, 최적화, 문서 초안 작성에 사용하세요.&lt;/li&gt;
&lt;li&gt;클립 버튼으로 텍스트 파일, 이미지, PDF, Office 문서를 추가 프롬프트 컨텍스트로 첨부할 수 있습니다.&lt;/li&gt;
&lt;li&gt;마이크 버튼은 로컬 녹음과 &lt;code&gt;whisper&lt;/code&gt; CLI를 사용할 수 있을 때 음성 인식을 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;code&gt;초기화&lt;/code&gt; 버튼은 표시된 채팅과 어시스턴트 세션 상태를 지웁니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;AI 상호 작용 로그:&lt;/b&gt; 로컬이든 클라우드든 모든 AI 백엔드에 대한 모든 요청과 응답(Noter의 추출 포함)이 &lt;b&gt;기능 &amp;gt; AI 상호 작용 로그…&lt;/b&gt;에 7일 동안 기록됩니다. 자격 증명이 제거된, 찾아볼 수 있는 감사 테이블입니다. 기본적으로 켜져 있으며 &lt;b&gt;설정 &amp;gt; AI&lt;/b&gt;에서 끌 수 있습니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;터미널&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;기본 제공 터미널 탭을 엽니다. 보통 현재 파일의 디렉터리에서 시작합니다.&lt;/li&gt;
&lt;li&gt;빌드 명령, git, 패키지 관리자, 간단한 셸 작업에 유용합니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;비교&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;비교 항목에서 파일 또는 탭을 나란히 비교할 수 있습니다.&lt;/li&gt;
&lt;li&gt;탐색 버튼으로 차이점 사이를 이동하고, &lt;code&gt;다시 비교&lt;/code&gt;는 변경 후 diff를 다시 계산합니다.&lt;/li&gt;
&lt;li&gt;수정된 행과 문자 수준의 편집이 따로 강조 표시되므로 변경된 줄과 변경된 문자를 모두 찾을 수 있습니다.&lt;/li&gt;
&lt;li&gt;잠금 토글로 창의 잠금을 해제하고 비교 모드에서 직접 수정한 다음 &lt;code&gt;다시 비교&lt;/code&gt;를 누르세요.&lt;/li&gt;
&lt;li&gt;개요 표시줄은 두 파일에서 차이점이 어디에 있는지 한눈에 보여 줍니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / 괄호&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSON 도구:&lt;/b&gt; 서식 지정, 압축, 잘못된 JSON 수정, 변경 전/후 출력 비교, 선택적으로 로컬 AI 수정을 사용할 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML 도구:&lt;/b&gt; 전용 도구 패널에서 HTML 위주 콘텐츠의 서식을 지정하고 정리합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL 포매터:&lt;/b&gt; 대문자/소문자 SQL 서식 지정과 변경 전/후 비교를 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;괄호 도구:&lt;/b&gt; 코드 정리를 위한 괄호 짝 맞추기와 구조 편집 도우미입니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST 및 Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;REST 클라이언트:&lt;/b&gt; &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; 파일에서 &lt;code&gt;%9&lt;/code&gt;(도구 &amp;gt; 요청 보내기)를 누르면 캐럿 아래의 요청을 보냅니다. &lt;code&gt;{{variables}}&lt;/code&gt;, &lt;code&gt;http-client.env.json&lt;/code&gt;의 환경, cURL 가져오기 / cURL로 복사, 요청 기록을 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Git 여백:&lt;/b&gt; 수정된 파일은 편집기 여백에 변경된 줄 표시가 바로 나타납니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt;(또는 아이콘 행, 또는 &lt;b&gt;기능 &amp;gt; Noter — 회의 메모장&lt;/b&gt;)으로 Noter를 전환합니다: 탭을 열고, 탭에 포커스가 있을 때 다시 누르면 닫습니다. Noter는 두 개의 창으로 된 회의용 작업 공간입니다(왼쪽에 노트 목록, 오른쪽에 편집기). 완전히 로컬에서 동작하며, 노트는 &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;에 저장되고 계정이나 봇이 없습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt;(또는 &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;)로 노트를 만듭니다. 상단의 작은 도구 모음으로 &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; 섹션 제목과 확인란 글머리 기호를 삽입합니다. 확인란을 클릭하면 완료로 표시되고 줄에 취소선이 그어집니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;추출&lt;/b&gt;(하단 버튼 또는 &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;)은 구성된 AI 백엔드로 노트를 처리하여 짧은 &lt;b&gt;요약&lt;/b&gt;과 &lt;b&gt;작업 항목, 결정 사항, 질문, 위험 요소&lt;/b&gt;를 반환합니다. 시간이 언급된 작업(&quot;내일 오전 10시에 빌드 배포&quot;)은 해당 날짜/시간이 미리 입력된 상태로 반환됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;미리 알림:&lt;/b&gt; 노트를 마우스 오른쪽 버튼으로 클릭하여 미리 알림을 설정하거나, 추출에서 작업 항목을 바로 예약하세요(각각 달력 + 시간 선택기 포함). 모든 미리 알림은 사이드바 가운데의 &lt;b&gt;미리 알림&lt;/b&gt; 섹션에 &lt;i&gt;기한 지남 / 오늘 / 이번 주 / 나중에&lt;/i&gt;로 그룹화되어 표시됩니다 — 클릭하면 노트가 열리고, 연필은 시간 변경, ✕는 삭제입니다. Notepatra가 실행 중이면 기한에 데스크톱 알림이 표시되며 Noter 탭이 열려 있을 필요는 없습니다. Notepatra가 닫혀 있는 동안 기한이 된 미리 알림은 다음 실행 시 하나의 알림으로 한꺼번에 표시됩니다. 추출을 다시 실행하면 이미 예약된 항목이 표시되어 중복되지 않습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Noter 바로 가기 키&lt;/b&gt;(Noter 탭에 포커스가 있을 때 동작): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; 새 노트, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; 노트 검색 상자로 이동(노트 간 빠른 전환), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; 추출, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; 사이드바의 미리 알림 섹션으로 이동, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; 사이드바 표시/숨기기, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; 현재 노트를 별도 창으로 분리, &lt;code&gt;F4&lt;/code&gt; 현재 줄의 확인란 전환. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt;은 어디에서든 Noter 탭 자체를 전환합니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;비밀번호 생성기&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;아이콘 행(&lt;b&gt;AI&lt;/b&gt; 옆) 또는 &lt;b&gt;도구 &amp;gt; 비밀번호 생성기 — 비밀번호 / 암호 문구 / SSH 키&lt;/b&gt;로 전환합니다: 탭에 포커스가 있을 때 다시 누르면 닫힙니다. 완전히 오프라인으로 동작하며 단어 목록 다운로드, 네트워크 호출, 백엔드가 없습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;세 개의 페이지&lt;/b&gt;가 있으며 왼쪽 레일에서 &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt;, &lt;code&gt;Alt+3&lt;/code&gt;으로 선택합니다. &lt;i&gt;비밀번호&lt;/i&gt;는 a-z, A-Z, 0-9와 셸에서 안전한 기호 집합에서 문자를 하나씩 뽑습니다(따옴표, 백슬래시, 백틱, 파이프는 제외되므로 비밀번호를 명령줄, YAML 파일, 연결 문자열에 붙여넣어도 깨지지 않습니다). 직접 문자를 추가하거나, 헷갈리는 문자 &lt;code&gt;0 O 1 l I&lt;/code&gt;를 제외하거나, 모든 집합에서 최소 한 문자씩 포함하도록 요구할 수 있습니다. &lt;i&gt;암호 문구&lt;/i&gt;는 2,048개 단어로 된 기본 제공 목록에서 단어를 이어 붙이므로 단어 하나는 정확히 11비트입니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSH 키.&lt;/b&gt; OpenSSH 키 쌍을 생성합니다 — Ed25519(권장), ECDSA P-256 / P-384, RSA 3072 / 4096, 또는 RSA 2048(레거시) — 선택적 암호 문구는 &lt;code&gt;ssh-keygen&lt;/code&gt;과 같은 방식으로 개인 키를 암호화합니다. 주석은 의도적으로 &lt;b&gt;비워&lt;/b&gt; 둡니다: &lt;code&gt;ssh-keygen&lt;/code&gt;은 그곳에 &lt;code&gt;user@host&lt;/code&gt;를 넣어 키를 붙여넣는 모든 &lt;code&gt;authorized_keys&lt;/code&gt;에 사용자 이름과 컴퓨터 이름이 복사됩니다. 공개 키 줄과 SHA256 지문은 바로 표시되며, 개인 키는 &lt;b&gt;개인 키 표시&lt;/b&gt;를 선택할 때까지 숨겨집니다. &lt;b&gt;개인 키 저장…&lt;/b&gt;은 쓰기 전에 파일 권한을 &lt;code&gt;0600&lt;/code&gt;으로 설정하고, 덮어쓰기를 거부하며, 옆에 &lt;code&gt;.pub&lt;/code&gt;를 기록합니다. 생성은 UI 스레드 밖에서 수행되므로 RSA-4096은 창을 멈추지 않고 몇 초가 걸립니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;비트 수치는 실제 값입니다.&lt;/b&gt; 결과가 얼마나 복잡해 보이는지에 대한 추측이 아니라, 현재 설정으로 만들 수 있는 서로 다른 값의 개수에 대한 밑이 2인 로그입니다. &lt;b&gt;각 집합에서 최소 하나&lt;/b&gt;를 선택하면 수치가 약간 낮아지는데, 이 보장이 어떤 집합이 빠진 모든 비밀번호를 제외하기 때문이므로 올바른 동작입니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;아무것도 저장되지 않습니다.&lt;/b&gt; 이 탭은 편집기가 아니므로 표시되는 내용은 &lt;code&gt;session.json&lt;/code&gt;에 기록되지 않고, AI 백엔드로 전송되지 않으며, 연결된 MCP 클라이언트도 읽을 수 없습니다. &lt;b&gt;개인 키 저장…&lt;/b&gt;을 선택하지 않는 한 디스크에 아무것도 기록되지 않습니다. &lt;b&gt;복사&lt;/b&gt;는 값을 시스템 클립보드에 넣고 30초 후에 다시 지웁니다(그 사이에 다른 것을 복사한 경우 제외) — 이 지우기는 개인 키에는 적용되지만 공개 키에는 적용되지 않습니다. 파일에 넣고 싶다면 &lt;b&gt;편집기에 삽입&lt;/b&gt; 또는 &lt;b&gt;새 탭에서 열기&lt;/b&gt;를 사용하세요.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;난수&lt;/b&gt;는 비밀번호, 암호 문구, 키 모두 Rust 코어를 통해 운영 체제의 난수 소스에서 가져옵니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;미리 보기 창&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;보기 &amp;gt; 미리 보기 창&lt;/b&gt;(&lt;code&gt;%7&lt;/code&gt;, 또는 아이콘 행의 &lt;b&gt;미리 보기&lt;/b&gt;)은 편집기 옆에 현재 탭을 렌더링하는 창을 열며, 탭을 전환하면 따라갑니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Markdown&lt;/b&gt; 및 &lt;b&gt;HTML&lt;/b&gt; 탭은 입력하는 대로 실시간 렌더링됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML 렌더링:&lt;/b&gt; Lite 에디션과 모든 macOS 빌드는 기본 렌더링(오래된 HTML과 CSS 일부만, 스크립트 없음)을 사용하며, 이때 머리글에 &lt;b&gt;HTML 미리 보기(기본)&lt;/b&gt;가 표시됩니다. Linux 및 Windows의 Full 에디션은 스크립트를 끄고 네트워크에서 아무것도 불러오지 않는 브라우저 엔진을 사용하며, 약 1.5 MB가 넘는 파일은 기본 렌더링으로 대체합니다. 머리글 아래 줄에 어떤 방식으로 보고 있는지 표시됩니다.&lt;/li&gt;
&lt;li&gt;창 머리글의 &lt;b&gt;브라우저에서 열기&lt;/b&gt;(HTML 탭 전용)는 저장된 파일을 기본 브라우저에서 열어 실제 페이지를 보여 줍니다. 마지막으로 저장된 버전이 표시되므로 먼저 저장하세요. 제목 없는 탭은 열기 전에 저장해야 합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Jupyter 노트북&lt;/b&gt;(&lt;code&gt;.ipynb&lt;/code&gt;)은 읽기 전용으로 표시됩니다: Markdown 및 코드 셀과 저장된 출력.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL 노트북:&lt;/b&gt; &lt;code&gt;-- %%&lt;/code&gt; 줄로 나뉜 SQL 파일은 셀 목록이 됩니다. 저장된 연결을 선택한 다음 셀에서 &lt;b&gt;실행&lt;/b&gt;, &lt;b&gt;모두 실행&lt;/b&gt;을 누르거나, 편집기에서 &lt;code&gt;%8&lt;/code&gt;을 눌러 커서 위치의 셀을 실행하세요. 셀은 한 번에 하나씩 실행됩니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;데이터 분석가&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;AI 도크의 모드입니다: 도크를 열고(&lt;code&gt;%3&lt;/code&gt;) &lt;b&gt;데이터&lt;/b&gt;를 선택하세요. 데이터에 대해 평범한 말로 질문하면 어시스턴트가 CSV 파일과 저장된 데이터베이스 연결을 쿼리하고 채팅에 차트를 인라인으로 그립니다.&lt;/li&gt;
&lt;li&gt;데이터 모드에는 저장된 연결이 하나 이상 필요합니다. 데이터 행의 &lt;b&gt;연결 관리…&lt;/b&gt;에서 추가하세요: SQLite, PostgreSQL, MySQL 또는 SQL Server, 그리고 Full 에디션에서는 DuckDB.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;다이어그램&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;도구 &amp;gt; 다이어그램 — 순서도 / ER / 시스템 (.npd)&lt;/b&gt;(또는 아이콘 행의 &lt;b&gt;다이어그램&lt;/b&gt;)은 다이어그램 탭을 전환합니다: 한쪽에는 &lt;code&gt;.npd&lt;/code&gt; 텍스트, 다른 쪽에는 실시간 캔버스가 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;새로 만들기&lt;/b&gt;는 순서도, ER 다이어그램 또는 시스템 설계 템플릿에서 시작합니다. &lt;b&gt;AI 생성&lt;/b&gt;은 설명을 &lt;code&gt;.npd&lt;/code&gt;로 바꾸며 삽입하기 전에 검토할 수 있습니다. &lt;b&gt;Mermaid 가져오기&lt;/b&gt;는 붙여넣은 Mermaid 순서도를 변환합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;내보내기&lt;/b&gt;는 PNG, JPEG 또는 PDF로 쓰며, 빌드에 Qt SVG가 포함되어 있으면 SVG와 HTML도 지원합니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;MCP 사이드카 (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt;는 별도의 선택적 프로그램으로, Claude Desktop, Claude Code 및 기타 MCP 클라이언트가 열린 탭을 보고, 검색하고, Noter 노트를 읽고, 사용자의 승인을 받아 편집하고 저장할 수 있게 합니다.&lt;/li&gt;
&lt;li&gt;&lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; 또는 릴리스 페이지에서 설치한 다음, 실행 중인 편집기와 통신하도록 &lt;code&gt;--socket&lt;/code&gt; 플래그를 사용하여 클라이언트에 등록하세요.&lt;/li&gt;
&lt;li&gt;로컬 전용입니다: 클라이언트가 stdio로 실행하며, 사용자별 로컬 소켓(Windows에서는 명명된 파이프)을 통해 Notepatra에 연결합니다.&lt;/li&gt;
&lt;li&gt;모든 쓰기는 Notepatra 안에 &lt;b&gt;승인 / 거부&lt;/b&gt; 카드를 표시하며, 응답하지 않으면 자동으로 거부됩니다. 자격 증명 파일(SSH 키, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; 등)은 이를 통해 절대 읽을 수 없습니다.&lt;/li&gt;
&lt;li&gt;클라이언트별 설정 예제: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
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
        <translation type="vanished">&lt;h2&gt;도구, 유틸리티, 패널&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Markdown 도구:&lt;/b&gt; 선택 영역을 목록, 표, 제목, 링크, 코드 블록으로 변환합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;16진수 뷰어:&lt;/b&gt; 저장된 파일을 16진수 보기로 엽니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;해시 도구:&lt;/b&gt; MD5, SHA-1, SHA-256, SHA-512를 &lt;b&gt;도구&lt;/b&gt;에서 사용할 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64 도구:&lt;/b&gt; &lt;b&gt;도구&lt;/b&gt; 메뉴에서 선택한 텍스트를 바로 인코딩하거나 디코딩합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;측정 도구:&lt;/b&gt; &lt;b&gt;도구 &amp;gt; 측정&lt;/b&gt;에서 필요할 때 문서 눈금자와 십자선 픽셀 측정을 켜거나 끌 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;인코딩 도구:&lt;/b&gt; UTF-8, BOM, UTF-16, 레거시 인코딩, EOL 변환이 메뉴 표시줄 작업 흐름에 내장되어 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;매크로:&lt;/b&gt; &lt;b&gt;매크로&lt;/b&gt; 메뉴에서 편집기 동작을 기록하고 재생합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;플러그인:&lt;/b&gt; 기본 제공 포매터 패널은 도구 메뉴에 있고, 플러그인 메뉴에는 설치한 호환 플러그인이 표시됩니다.&lt;/li&gt;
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
        <translation>&lt;h2&gt;언어 및 렉서 동작&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;언어 감지는 가능한 경우 파일 확장자를 따르지만, &lt;b&gt;언어&lt;/b&gt; 메뉴에서 언제든지 재정의할 수 있습니다.&lt;/li&gt;
&lt;li&gt;파일이 흔하지 않은 확장자를 사용하면 언어를 한 번 수동으로 설정하세요. 즉시 올바른 렉서, 접기, 키워드 강조로 작업할 수 있습니다.&lt;/li&gt;
&lt;li&gt;동일한 언어 및 테마 스타일이 Linux, Windows, macOS, Linux ARM 빌드에서 일관되게 유지되도록 설계되었습니다.&lt;/li&gt;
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
        <translation>&lt;h2&gt;유용한 바로 가기 키&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+N&lt;/code&gt; 새 파일, &lt;code&gt;Ctrl+O&lt;/code&gt; 열기, &lt;code&gt;Ctrl+S&lt;/code&gt; 저장, &lt;code&gt;Ctrl+W&lt;/code&gt; 탭 닫기&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+F&lt;/code&gt; 찾기, &lt;code&gt;%4&lt;/code&gt; 바꾸기, &lt;code&gt;Ctrl+Shift+F&lt;/code&gt; 파일에서 찾기, &lt;code&gt;Ctrl+G&lt;/code&gt; 줄로 이동&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%3&lt;/code&gt; AI 어시스턴트, &lt;code&gt;%5&lt;/code&gt; 터미널, &lt;code&gt;Ctrl+Shift+R&lt;/code&gt; REST 클라이언트, &lt;code&gt;%9&lt;/code&gt; 요청 보내기(.http), &lt;code&gt;Ctrl+Shift+E&lt;/code&gt; 작업 영역&lt;/li&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt; Noter 전환, &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; Noter에서 새 노트(Noter 바로 가기 키 전체 목록은 위의 Noter 섹션 참조)&lt;/li&gt;
&lt;li&gt;&lt;code&gt;%6&lt;/code&gt; 전체 화면, &lt;code&gt;Ctrl+=&lt;/code&gt; / &lt;code&gt;Ctrl+-&lt;/code&gt; 확대/축소, &lt;code&gt;Ctrl+0&lt;/code&gt; 확대/축소 초기화&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;h2&gt;Practical Tip&lt;/h2&gt;
&lt;p&gt;If you are unsure where a feature lives, first check the &lt;b&gt;Help&lt;/b&gt; menu for this guide and the shortcut list. Then use the icon row for the main workflows and the &lt;b&gt;Tools&lt;/b&gt; and &lt;b&gt;Utilities&lt;/b&gt; menus for the deeper editing and utility commands.&lt;/p&gt;
</source>
        <translation>&lt;h2&gt;실용적인 팁&lt;/h2&gt;
&lt;p&gt;기능의 위치를 잘 모르겠다면 먼저 &lt;b&gt;도움말&lt;/b&gt; 메뉴에서 이 가이드와 바로 가기 키 목록을 확인하세요. 그런 다음 주요 작업 흐름은 아이콘 행을, 더 깊은 편집 및 유틸리티 명령은 &lt;b&gt;도구&lt;/b&gt;와 &lt;b&gt;유틸리티&lt;/b&gt; 메뉴를 사용하세요.&lt;/p&gt;
</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Toggle File Explorer · visible inside the AI dock when on (Ctrl+Shift+E)</source>
        <translation>파일 탐색기 전환 · 켜면 AI 도크 안에 표시됨 (Ctrl+Shift+E)</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>FILES</source>
        <translation>파일</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Click to toggle file explorer</source>
        <translation>클릭하여 파일 탐색기 전환</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Coding Mode — open something to work on</source>
        <translation>코딩 모드 — 작업할 대상을 여세요</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;b&gt;Coding Mode&lt;/b&gt; works best with a folder or file open so the AI can read, edit, and run git operations against real workspace files.</source>
        <translation>&lt;b&gt;코딩 모드&lt;/b&gt;는 폴더나 파일이 열려 있을 때 가장 잘 동작합니다. AI가 실제 작업 영역 파일을 읽고, 편집하고, git 작업을 실행할 수 있기 때문입니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick one — you can always change later:</source>
        <translation>하나를 선택하세요 — 나중에 언제든지 바꿀 수 있습니다:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder…</source>
        <translation>폴더 열기…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open File…</source>
        <translation>파일 열기…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Skip — continue without a workspace</source>
        <translation>건너뛰기 — 작업 영역 없이 계속</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Folder as Workspace</source>
        <translation>폴더를 작업 영역으로 열기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Open File(s)</source>
        <translation>파일 열기</translation>
    </message>
    <message>
        <location line="+2243"/>
        <location line="+27"/>
        <source>Save failed</source>
        <translation>저장 실패</translation>
    </message>
    <message>
        <location filename="../src/save_report.h" line="+44"/>
        <source>Could not write to:

%1</source>
        <translation>다음 위치에 쓸 수 없습니다:

%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-1955"/>
        <source>Restoring session...</source>
        <translation>세션 복원 중...</translation>
    </message>
    <message>
        <location line="+1639"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <translation>열 수 없음: %1 (찾을 수 없거나 파일이 아님)</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation type="vanished">다음 위치에 쓸 수 없습니다:

%1

파일이 읽기 전용이거나, 다른 응용 프로그램에서 잠겨 있거나, 쓰기 권한이 없을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+374"/>
        <source>Save As</source>
        <translation>다른 이름으로 저장</translation>
    </message>
    <message>
        <source>Could not write to:

%1

The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation type="vanished">다음 위치에 쓸 수 없습니다:

%1

경로가 잘못되었거나, 대상 드라이브가 읽기 전용이거나, 쓰기 권한이 없을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+55"/>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <location line="-54"/>
        <location line="+55"/>
        <source>Save changes to %1?</source>
        <translation>%1의 변경 내용을 저장하시겠습니까?</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled — your edits are still in the tab.</source>
        <translation type="vanished">다음 위치에 쓸 수 없습니다:

%1

닫기를 취소했습니다 — 편집 내용은 탭에 그대로 있습니다.</translation>
    </message>
    <message>
        <location line="-39"/>
        <source>Save File</source>
        <translation>파일 저장</translation>
    </message>
    <message>
        <source>Could not write to:

%1

Close cancelled.</source>
        <translation type="vanished">다음 위치에 쓸 수 없습니다:

%1

닫기를 취소했습니다.</translation>
    </message>
    <message>
        <location line="+202"/>
        <location line="+16"/>
        <location line="+5"/>
        <source>Rename</source>
        <translation>이름 바꾸기</translation>
    </message>
    <message>
        <location line="-20"/>
        <source>New filename:</source>
        <translation>새 파일 이름:</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&quot;%1&quot; is not a valid file name. A name cannot contain a path separator.</source>
        <translation>&quot;%1&quot;은(는) 올바른 파일 이름이 아닙니다. 이름에 경로 구분 기호를 포함할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>A file named &quot;%1&quot; already exists in this folder.

Nothing was renamed.</source>
        <translation>이 폴더에 &quot;%1&quot; 파일이 이미 있습니다.

이름을 바꾸지 않았습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename failed</source>
        <translation>이름 바꾸기 실패</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not rename &quot;%1&quot; to &quot;%2&quot;.

%3</source>
        <translation>&quot;%1&quot;의 이름을 &quot;%2&quot;(으)로 바꿀 수 없습니다.

%3</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>&amp;File</source>
        <translation>파일(&amp;F)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;New</source>
        <translation>새로 만들기(&amp;N)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Open...</source>
        <translation>열기(&amp;O)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open</source>
        <translation>열기</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>All Files (*)</source>
        <comment>file dialog filter: translate the words only; keep (*) and add no other ASCII parentheses</comment>
        <translation>모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Folder as Workspace...</source>
        <translation>폴더를 작업 영역으로 열기...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Folder</source>
        <translation>폴더 열기</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Reload from Disk</source>
        <translation>디스크에서 다시 불러오기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Save</source>
        <translation>저장(&amp;S)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save &amp;As...</source>
        <translation>다른 이름으로 저장(&amp;A)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save a Copy As...</source>
        <translation>사본을 다른 이름으로 저장...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Save a Copy As</source>
        <translation>사본을 다른 이름으로 저장</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Save All</source>
        <translation>모두 저장</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Rename...</source>
        <translation>이름 바꾸기...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Close</source>
        <translation>닫기(&amp;C)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>모두 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>이 탭 외에 모두 닫기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Left</source>
        <translation>왼쪽 탭 모두 닫기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Close All to the Right</source>
        <translation>오른쪽 탭 모두 닫기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Print...</source>
        <translation>인쇄(&amp;P)...</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Recent &amp;Files</source>
        <translation>최근 파일(&amp;F)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>E&amp;xit</source>
        <translation>끝내기(&amp;X)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Edit</source>
        <translation>편집(&amp;E)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Undo</source>
        <translation>실행 취소(&amp;U)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Redo</source>
        <translation>다시 실행(&amp;R)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Cu&amp;t</source>
        <translation>잘라내기(&amp;T)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Copy</source>
        <translation>복사(&amp;C)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Paste</source>
        <translation>붙여넣기(&amp;P)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Delete</source>
        <translation>삭제(&amp;D)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Select &amp;All</source>
        <translation>모두 선택(&amp;A)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy to Clipboard</source>
        <translation>클립보드로 복사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy Full Path</source>
        <translation>전체 경로 복사</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>파일 이름 복사</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory</source>
        <translation>디렉터리 복사</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Convert Case to</source>
        <translation>대/소문자 변환</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;UPPERCASE</source>
        <translation>대문자(&amp;U)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;lowercase</source>
        <translation>소문자(&amp;L)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Proper Case</source>
        <translation>단어 첫 글자 대문자(&amp;P)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Sentence case</source>
        <translation>문장 첫 글자 대문자(&amp;S)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;iNVERT cASE</source>
        <translation>대/소문자 반전(&amp;I)</translation>
    </message>
    <message>
        <source>Line Opera&amp;tions</source>
        <translation type="vanished">줄 작업(&amp;T)</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>&amp;Duplicate Current Line</source>
        <translation>현재 줄 복제(&amp;D)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>D&amp;elete Current Line</source>
        <translation>현재 줄 삭제(&amp;E)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Move Line &amp;Up</source>
        <translation>줄 위로 이동(&amp;U)</translation>
    </message>
    <message>
        <source>Move Line &amp;Down</source>
        <translation type="vanished">줄 아래로 이동(&amp;D)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort Lexicographically &amp;Ascending</source>
        <translation>사전순 오름차순 정렬(&amp;A)</translation>
    </message>
    <message>
        <source>Sort Lexicographically &amp;Descending</source>
        <translation type="vanished">사전순 내림차순 정렬(&amp;D)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Sort as &amp;Integers Ascending</source>
        <translation>정수로 오름차순 정렬(&amp;I)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort as Integers Descending</source>
        <translation>정수로 내림차순 정렬</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by &amp;Length Ascending</source>
        <translation>길이순 오름차순 정렬(&amp;L)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Sort by Length Descending</source>
        <translation>길이순 내림차순 정렬</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Remove Duplicate Lines</source>
        <translation>중복 줄 제거(&amp;R)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Consecutive Duplicate Lines</source>
        <translation>연속된 중복 줄 제거</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Empty Lines</source>
        <translation>빈 줄 제거</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Remove Blank Lines</source>
        <translation>빈 줄 제거(공백 줄 포함)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Join Lines</source>
        <translation>줄 합치기(&amp;J)</translation>
    </message>
    <message>
        <source>&amp;Reverse Line Order</source>
        <translation type="vanished">줄 순서 뒤집기(&amp;R)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Comment/Uncomment</source>
        <translation>주석 처리/해제</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle &amp;Line Comment</source>
        <translation>줄 주석 전환(&amp;L)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Toggle &amp;Block Comment</source>
        <translation>블록 주석 전환(&amp;B)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>&amp;Comment Line</source>
        <translation>줄 주석 처리(&amp;C)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Uncomment Line</source>
        <translation>줄 주석 해제(&amp;U)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;mment Block</source>
        <translation>블록 주석 처리(&amp;M)</translation>
    </message>
    <message>
        <source>Un&amp;comment Block</source>
        <translation type="vanished">블록 주석 해제(&amp;C)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Blank Operations</source>
        <translation>공백 작업</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Trim &amp;Trailing Space</source>
        <translation>후행 공백 제거(&amp;T)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Leading Space</source>
        <translation>선행 공백 제거(&amp;L)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Trim &amp;Both</source>
        <translation>앞뒤 공백 제거(&amp;B)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>TAB to &amp;Space</source>
        <translation>탭을 공백으로(&amp;S)</translation>
    </message>
    <message>
        <source>Space to TA&amp;B</source>
        <translation type="vanished">공백을 탭으로(&amp;B)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>EOL Conversion</source>
        <translation>줄 끝 문자 변환</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Insert</source>
        <translation>삽입</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Date &amp;Time (short)  — 2026-04-20 13:45</source>
        <translation>날짜 및 시간(짧게)(&amp;T)  — 2026-04-20 13:45</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;Date (yyyy-MM-dd)</source>
        <translation>날짜(&amp;D) (yyyy-MM-dd)</translation>
    </message>
    <message>
        <source>Date (long)  — April 20, 2026</source>
        <translation type="vanished">날짜(길게)  — April 20, 2026</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>T&amp;ime (HH:mm:ss)</source>
        <translation>시간(&amp;I) (HH:mm:ss)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>ISO 8601 timestamp</source>
        <translation>ISO 8601 타임스탬프</translation>
    </message>
    <message>
        <location line="+77"/>
        <source>&amp;Search</source>
        <translation>검색(&amp;S)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Find...</source>
        <translation>찾기(&amp;F)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find in Files...</source>
        <translation>파일에서 찾기...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find &amp;Next</source>
        <translation>다음 찾기(&amp;N)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Find &amp;Previous</source>
        <translation>이전 찾기(&amp;P)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Replace...</source>
        <translation>바꾸기(&amp;R)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Mark...</source>
        <translation>표시(&amp;M)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Go to Line...</source>
        <translation>줄로 이동(&amp;G)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to Matching &amp;Brace</source>
        <translation>짝이 맞는 괄호로 이동(&amp;B)</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Bookmarks</source>
        <translation>책갈피</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Bookmark</source>
        <translation>책갈피 전환</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Next Bookmark</source>
        <translation>다음 책갈피</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Previous Bookmark</source>
        <translation>이전 책갈피</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Clear All Bookmarks</source>
        <translation>모든 책갈피 지우기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&amp;View</source>
        <translation>보기(&amp;V)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on Top</source>
        <translation>항상 위</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle Full-Screen Mode</source>
        <translation>전체 화면 모드 전환</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview Pane</source>
        <translation>미리 보기 창</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Run SQL Cell</source>
        <translation>SQL 셀 실행</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run SQL Cell and Advance</source>
        <translation>SQL 셀 실행 후 다음으로 이동</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Show Symbol</source>
        <translation>기호 표시</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Show Space and Tab</source>
        <translation>공백 및 탭 표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show End of Line</source>
        <translation>줄 끝 표시</translation>
    </message>
    <message>
        <source>Show Non-Printing Characters</source>
        <translation type="vanished">인쇄되지 않는 문자 표시</translation>
    </message>
    <message>
        <source>Reveal invisible Unicode characters such as ZWSP, NBSP and bidirectional controls</source>
        <translation type="vanished">ZWSP, NBSP, 양방향 제어 문자 같은 보이지 않는 유니코드 문자 표시</translation>
    </message>
    <message>
        <source>Show Control Characters &amp;&amp; Unicode EOL</source>
        <translation type="vanished">제어 문자 &amp;&amp; 유니코드 EOL 표시</translation>
    </message>
    <message>
        <source>Reveal C0/C1 control characters and NEL, LS and PS</source>
        <translation type="vanished">C0/C1 제어 문자와 NEL, LS, PS 표시</translation>
    </message>
    <message>
        <source>Show Every Other Invisible Character</source>
        <translation type="vanished">기타 모든 보이지 않는 문자 표시</translation>
    </message>
    <message>
        <source>Everything Notepad++&apos;s tables miss: variation selectors, tag characters, Hangul fillers and the rest of Unicode&apos;s format category</source>
        <translation type="vanished">Notepad++의 표에서 빠진 모든 문자: 이형 선택자, 태그 문자, 한글 채움 문자 및 유니코드 형식 범주의 나머지 문자</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Show All Characters</source>
        <translation>모든 문자 표시</translation>
    </message>
    <message>
        <source>Non-Printing Character Display</source>
        <translation type="vanished">인쇄되지 않는 문자 표시 방식</translation>
    </message>
    <message>
        <source>Abbreviation</source>
        <translation type="vanished">약어</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Draw U+200B as &quot;ZWSP&quot;</source>
        <translation>U+200B를 &quot;ZWSP&quot;로 표시</translation>
    </message>
    <message>
        <source>Codepoint</source>
        <translation type="vanished">코드 포인트</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Draw U+200B as &quot;U+200B&quot;</source>
        <translation>U+200B를 &quot;U+200B&quot;로 표시</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show Indent Guide</source>
        <translation>들여쓰기 안내선 표시</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Show Wrap Symbol</source>
        <translation>줄 바꿈 기호 표시</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom</source>
        <translation>확대/축소</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Zoom In</source>
        <translation>확대</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Zoom Out</source>
        <translation>축소</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Restore Default Zoom</source>
        <translation>기본 확대/축소로 복원</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Word Wrap</source>
        <translation>자동 줄 바꿈</translation>
    </message>
    <message>
        <location line="+26"/>
        <location line="+1"/>
        <source>Fold All</source>
        <translation>모두 접기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unfold All</source>
        <translation>모두 펼치기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary...</source>
        <translation>요약...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Summary</source>
        <translation>요약</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Path: %1
Lines: %2
Length: %3
Language: %4
Encoding: %5
EOL: %6</source>
        <translation>경로: %1
줄: %2
길이: %3
언어: %4
인코딩: %5
EOL: %6</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>(unsaved)</source>
        <translation>(저장되지 않음)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Folder as Workspace</source>
        <translation>폴더를 작업 영역으로</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder as Workspace requires Coding mode in the AI dock.</source>
        <translation>폴더를 작업 영역으로 사용하려면 AI 도크에서 코딩 모드가 필요합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Function List</source>
        <translation>함수 목록</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Tools</source>
        <translation>도구(&amp;T)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI</source>
        <translation>AI</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Dock AI Assistant on Right</source>
        <translation>AI 어시스턴트를 오른쪽에 도킹</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle the AI Assistant as a right-side panel — 3-column layout with file tree on left, editor in middle.</source>
        <translation>AI 어시스턴트를 오른쪽 패널로 전환합니다 — 왼쪽에 파일 트리, 가운데에 편집기가 있는 3열 레이아웃입니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>AI Assistant</source>
        <translation>AI 어시스턴트</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Toggle the AI Assistant dock (right side). Persistent chat that sees all your open files + workspace. Configure backends in Settings → Preferences → AI.</source>
        <translation>AI 어시스턴트 도크(오른쪽)를 전환합니다. 열린 모든 파일과 작업 영역을 볼 수 있는 지속형 채팅입니다. 백엔드는 설정 → 환경 설정 → AI에서 구성하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Interaction Log…</source>
        <translation>AI 상호 작용 로그…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Audit every request/response sent to cloud or local LLMs in the last 7 days. SQLite-backed, credential-scrubbed, opt-out-able.</source>
        <translation>최근 7일 동안 클라우드 또는 로컬 LLM에 보낸 모든 요청/응답을 감사합니다. SQLite 기반이며 자격 증명이 제거되고, 끌 수 있습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Search</source>
        <translation>검색</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Recursively search file names AND file contents across a folder tree, streamed to a clickable tree.</source>
        <translation>폴더 트리 전체에서 파일 이름과 파일 내용을 재귀적으로 검색하여 클릭 가능한 트리로 표시합니다.</translation>
    </message>
    <message>
        <location line="-3"/>
        <location line="+45"/>
        <source>Project Search</source>
        <translation>프로젝트 검색</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Workflow</source>
        <translation>작업 흐름</translation>
    </message>
    <message>
        <location line="+5"/>
        <location line="+12"/>
        <source>Terminal</source>
        <translation>터미널</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Opens a terminal in a new tab.</source>
        <translation>새 탭에서 터미널을 엽니다.</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Markdown Converter</source>
        <translation>Markdown 변환기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Selection → Markdown Table</source>
        <translation>선택 영역 → Markdown 표</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown List</source>
        <translation>선택 영역 → Markdown 목록</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Markdown Code Block</source>
        <translation>선택 영역 → Markdown 코드 블록</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Bold</source>
        <translation>선택 영역 → 굵게</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Italic</source>
        <translation>선택 영역 → 기울임꼴</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Link</source>
        <translation>선택 영역 → 링크</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Selection → Heading</source>
        <translation>선택 영역 → 제목</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML → Markdown (strip tags)</source>
        <translation>HTML → Markdown (태그 제거)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>REST Client (.http)</source>
        <translation>REST 클라이언트 (.http)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Opens REST client in a new tab. Select HTTP request first.</source>
        <translation>새 탭에서 REST 클라이언트를 엽니다. 먼저 HTTP 요청을 선택하세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>REST Client</source>
        <translation>REST 클라이언트</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Send Request</source>
        <translation>요청 보내기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Send the request under the caret in a .http or .rest file to the REST Client.</source>
        <translation>.http 또는 .rest 파일에서 캐럿 아래의 요청을 REST 클라이언트로 보냅니다.</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>Noter — Meeting Thinkpad (toggle)</source>
        <translation>Noter — 회의 메모장 (전환)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Toggle Noter — meeting notes with AI Extract (summary + action items) and reminders that fire while Notepatra is running. New note: Ctrl+Alt+M.</source>
        <translation>Noter 전환 — AI 추출(요약 + 작업 항목)과 Notepatra 실행 중에 알려 주는 미리 알림이 있는 회의 노트입니다. 새 노트: Ctrl+Alt+M.</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Diagram — Flow / ER / System (.npd)</source>
        <translation>다이어그램 — 순서도 / ER / 시스템 (.npd)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Author flow charts, ER diagrams and system designs in .npd text with a live canvas preview, AI generation, and PNG/SVG/PDF/HTML export.</source>
        <translation>순서도, ER 다이어그램, 시스템 설계를 .npd 텍스트로 작성하며 실시간 캔버스 미리 보기, AI 생성, PNG/SVG/PDF/HTML 내보내기를 지원합니다.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Password Generator — Passwords / Passphrases / SSH keys</source>
        <translation>비밀번호 생성기 — 비밀번호 / 암호 문구 / SSH 키</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate random passwords, word passphrases or SSH key pairs (Ed25519, ECDSA, RSA) from the OS random source, with a live entropy readout. Nothing is written to disk until you save a key, and the clipboard self-clears.</source>
        <translation>운영 체제의 난수 소스로 임의 비밀번호, 단어 암호 문구 또는 SSH 키 쌍(Ed25519, ECDSA, RSA)을 생성하고 엔트로피를 실시간으로 표시합니다. 키를 저장하기 전에는 디스크에 아무것도 기록되지 않으며 클립보드는 자동으로 지워집니다.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Hex Editor — View Binary</source>
        <translation>16진수 편집기 — 바이너리 보기</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Hex Editor</source>
        <translation>16진수 편집기</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Save the file first to view in hex mode.</source>
        <translation>16진수 모드로 보려면 먼저 파일을 저장하세요.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>How AI Assistant Works...</source>
        <translation>AI 어시스턴트 작동 방식...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>AI Assistant — How It Works</source>
        <translation>AI 어시스턴트 — 작동 방식</translation>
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
        <translation type="vanished">AI 어시스턴트 (Ollama 통합)

사전 요구 사항:
  1. Ollama 설치:  curl -fsSL https://ollama.com/install.sh | sh
  2. 모델 받기:    ollama pull qwen3.5:9b
  3. 서버 시작:    ollama serve

사용법:
  1. 편집기에서 코드 선택
  2. AI 패널 열기:  Ctrl+Shift+A
  3. 작업 클릭:
       설명        — 코드가 하는 일을 설명
       버그 찾기   — 문제를 찾아 수정 방법 제안
       리팩터링    — 코드를 더 깔끔하게 다시 작성
       테스트 작성 — 단위 테스트 생성
       주석 추가   — 코드에 주석 달기
       문서 생성   — docstring/JSDoc 추가
       최적화      — 성능 개선
       변환        — 다른 언어로 변환
  4. 또는 원하는 프롬프트 입력
  5. &apos;커서 위치에 삽입&apos; 또는 &apos;선택 영역 바꾸기&apos; 클릭

모델: qwen3.5:9b (기본값), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

모든 처리는 로컬에서 이루어집니다. 컴퓨터 밖으로 아무것도 나가지 않습니다.</translation>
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
        <translation>&lt;h2&gt;기본 제공 도구 행&lt;/h2&gt;
&lt;h3&gt;AI 어시스턴트&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;오른쪽 패널로 열리며 로컬 모델(Ollama, llama.cpp) 또는 AI 패널에서 추가한 클라우드 백엔드와 함께 동작합니다.&lt;/li&gt;
&lt;li&gt;코드 설명, 버그 찾기, 리팩터링, 테스트 생성, 주석 추가, 변환, 최적화, 문서 초안 작성에 사용하세요.&lt;/li&gt;
&lt;li&gt;클립 버튼으로 텍스트 파일, 이미지, PDF, Office 문서를 추가 프롬프트 컨텍스트로 첨부할 수 있습니다.&lt;/li&gt;
&lt;li&gt;마이크 버튼은 로컬 녹음과 &lt;code&gt;whisper&lt;/code&gt; CLI를 사용할 수 있을 때 음성 인식을 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;code&gt;초기화&lt;/code&gt; 버튼은 표시된 채팅과 어시스턴트 세션 상태를 지웁니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;AI 상호 작용 로그:&lt;/b&gt; 로컬이든 클라우드든 모든 AI 백엔드에 대한 모든 요청과 응답(Noter의 추출 포함)이 &lt;b&gt;도구 &amp;gt; AI 상호 작용 로그…&lt;/b&gt;에 7일 동안 기록됩니다. 자격 증명이 제거된, 찾아볼 수 있는 감사 테이블입니다. 기본적으로 켜져 있으며 해당 창의 &lt;b&gt;AI 상호 작용 기록&lt;/b&gt;에서 끌 수 있습니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;터미널&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;기본 제공 터미널 탭을 엽니다. 보통 현재 파일의 디렉터리에서 시작합니다.&lt;/li&gt;
&lt;li&gt;빌드 명령, git, 패키지 관리자, 간단한 셸 작업에 유용합니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;비교&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;비교 항목에서 파일 또는 탭을 나란히 비교할 수 있습니다.&lt;/li&gt;
&lt;li&gt;탐색 버튼으로 차이점 사이를 이동하고, &lt;code&gt;다시 비교&lt;/code&gt;는 변경 후 diff를 다시 계산합니다.&lt;/li&gt;
&lt;li&gt;수정된 행과 문자 수준의 편집이 따로 강조 표시되므로 변경된 줄과 변경된 문자를 모두 찾을 수 있습니다.&lt;/li&gt;
&lt;li&gt;잠금 토글로 창의 잠금을 해제하고 비교 모드에서 직접 수정한 다음 &lt;code&gt;다시 비교&lt;/code&gt;를 누르세요.&lt;/li&gt;
&lt;li&gt;개요 표시줄은 두 파일에서 차이점이 어디에 있는지 한눈에 보여 줍니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;JSON / HTML / SQL / 괄호&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;JSON 도구:&lt;/b&gt; 서식 지정, 압축, 잘못된 JSON 수정, 변경 전/후 출력 비교, 선택적으로 로컬 AI 수정을 사용할 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML 도구:&lt;/b&gt; 전용 도구 패널에서 HTML 위주 콘텐츠의 서식을 지정하고 정리합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL 포매터:&lt;/b&gt; 대문자/소문자 SQL 서식 지정과 변경 전/후 비교를 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;괄호 도구:&lt;/b&gt; 코드 정리를 위한 괄호 짝 맞추기와 구조 편집 도우미입니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;REST 및 Git&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;REST 클라이언트:&lt;/b&gt; &lt;code&gt;.http&lt;/code&gt; / &lt;code&gt;.rest&lt;/code&gt; 파일에서 &lt;code&gt;%9&lt;/code&gt;(도구 &amp;gt; 요청 보내기)를 누르면 캐럿 아래의 요청을 보냅니다. &lt;code&gt;{{variables}}&lt;/code&gt;, &lt;code&gt;http-client.env.json&lt;/code&gt;의 환경, cURL 가져오기 / cURL로 복사, 요청 기록을 지원합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Git 여백:&lt;/b&gt; 수정된 파일은 편집기 여백에 변경된 줄 표시가 바로 나타납니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;Noter&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;Ctrl+Alt+N&lt;/code&gt;(또는 아이콘 행, 또는 &lt;b&gt;도구 &amp;gt; Noter — 회의 메모장&lt;/b&gt;)으로 Noter를 전환합니다: 탭을 열고, 탭에 포커스가 있을 때 다시 누르면 닫습니다. Noter는 두 개의 창으로 된 회의용 작업 공간입니다(왼쪽에 노트 목록, 오른쪽에 편집기). 완전히 로컬에서 동작하며, 노트는 &lt;code&gt;~/Documents/Notepatra/Noter/&lt;/code&gt;에 저장되고 계정이나 봇이 없습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;+ Noter&lt;/b&gt;(또는 &lt;code&gt;Ctrl+Alt+M&lt;/code&gt;)로 노트를 만듭니다. 상단의 작은 도구 모음으로 &lt;b&gt;Action Items&lt;/b&gt; / &lt;b&gt;What I plan&lt;/b&gt; / &lt;b&gt;To-dos&lt;/b&gt; 섹션 제목과 확인란 글머리 기호를 삽입합니다. 확인란을 클릭하면 완료로 표시되고 줄에 취소선이 그어집니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;추출&lt;/b&gt;(하단 버튼 또는 &lt;code&gt;Ctrl+Alt+E&lt;/code&gt;)은 구성된 AI 백엔드로 노트를 처리하여 짧은 &lt;b&gt;요약&lt;/b&gt;과 &lt;b&gt;작업 항목, 결정 사항, 질문, 위험 요소&lt;/b&gt;를 반환합니다. 시간이 언급된 작업(&quot;내일 오전 10시에 빌드 배포&quot;)은 해당 날짜/시간이 미리 입력된 상태로 반환됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;미리 알림:&lt;/b&gt; 노트를 마우스 오른쪽 버튼으로 클릭하여 미리 알림을 설정하거나, 추출에서 작업 항목을 바로 예약하세요(각각 달력 + 시간 선택기 포함). 모든 미리 알림은 사이드바 가운데의 &lt;b&gt;미리 알림&lt;/b&gt; 섹션에 &lt;i&gt;기한 지남 / 오늘 / 이번 주 / 나중에&lt;/i&gt;로 그룹화되어 표시됩니다 — 클릭하면 노트가 열리고, 연필은 시간 변경, ✕는 삭제입니다. Notepatra가 실행 중이면 기한에 데스크톱 알림이 표시되며 Noter 탭이 열려 있을 필요는 없습니다. Notepatra가 닫혀 있는 동안 기한이 된 미리 알림은 다음 실행 시 하나의 알림으로 한꺼번에 표시됩니다. 추출을 다시 실행하면 이미 예약된 항목이 표시되어 중복되지 않습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Noter 바로 가기 키&lt;/b&gt;(Noter 탭에 포커스가 있을 때 동작): &lt;code&gt;Ctrl+Alt+M&lt;/code&gt; 새 노트, &lt;code&gt;Ctrl+Alt+J&lt;/code&gt; 노트 검색 상자로 이동(노트 간 빠른 전환), &lt;code&gt;Ctrl+Alt+E&lt;/code&gt; 추출, &lt;code&gt;Ctrl+Alt+T&lt;/code&gt; 사이드바의 미리 알림 섹션으로 이동, &lt;code&gt;Ctrl+Alt+B&lt;/code&gt; 사이드바 표시/숨기기, &lt;code&gt;Ctrl+Alt+P&lt;/code&gt; 현재 노트를 별도 창으로 분리, &lt;code&gt;F4&lt;/code&gt; 현재 줄의 확인란 전환. &lt;code&gt;Ctrl+Alt+N&lt;/code&gt;은 어디에서든 Noter 탭 자체를 전환합니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;비밀번호 생성기&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;아이콘 행(&lt;b&gt;AI&lt;/b&gt; 옆) 또는 &lt;b&gt;도구 &amp;gt; 비밀번호 생성기 — 비밀번호 / 암호 문구 / SSH 키&lt;/b&gt;로 전환합니다: 탭에 포커스가 있을 때 다시 누르면 닫힙니다. 완전히 오프라인으로 동작하며 단어 목록 다운로드, 네트워크 호출, 백엔드가 없습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;세 개의 페이지&lt;/b&gt;가 있으며 왼쪽 레일에서 &lt;code&gt;Alt+1&lt;/code&gt;, &lt;code&gt;Alt+2&lt;/code&gt;, &lt;code&gt;Alt+3&lt;/code&gt;으로 선택합니다. &lt;i&gt;비밀번호&lt;/i&gt;는 a-z, A-Z, 0-9와 셸에서 안전한 기호 집합에서 문자를 하나씩 뽑습니다(따옴표, 백슬래시, 백틱, 파이프는 제외되므로 비밀번호를 명령줄, YAML 파일, 연결 문자열에 붙여넣어도 깨지지 않습니다). 직접 문자를 추가하거나, 헷갈리는 문자 &lt;code&gt;0 O 1 l I&lt;/code&gt;를 제외하거나, 모든 집합에서 최소 한 문자씩 포함하도록 요구할 수 있습니다. &lt;i&gt;암호 문구&lt;/i&gt;는 2,048개 단어로 된 기본 제공 목록에서 단어를 이어 붙이므로 단어 하나는 정확히 11비트입니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SSH 키.&lt;/b&gt; OpenSSH 키 쌍을 생성합니다 — Ed25519(권장), ECDSA P-256 / P-384, RSA 3072 / 4096, 또는 RSA 2048(레거시) — 선택적 암호 문구는 &lt;code&gt;ssh-keygen&lt;/code&gt;과 같은 방식으로 개인 키를 암호화합니다. 주석은 의도적으로 &lt;b&gt;비워&lt;/b&gt; 둡니다: &lt;code&gt;ssh-keygen&lt;/code&gt;은 그곳에 &lt;code&gt;user@host&lt;/code&gt;를 넣어 키를 붙여넣는 모든 &lt;code&gt;authorized_keys&lt;/code&gt;에 사용자 이름과 컴퓨터 이름이 복사됩니다. 공개 키 줄과 SHA256 지문은 바로 표시되며, 개인 키는 &lt;b&gt;개인 키 표시&lt;/b&gt;를 선택할 때까지 숨겨집니다. &lt;b&gt;개인 키 저장…&lt;/b&gt;은 쓰기 전에 파일 권한을 &lt;code&gt;0600&lt;/code&gt;으로 설정하고, 덮어쓰기를 거부하며, 옆에 &lt;code&gt;.pub&lt;/code&gt;를 기록합니다. 생성은 UI 스레드 밖에서 수행되므로 RSA-4096은 창을 멈추지 않고 몇 초가 걸립니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;비트 수치는 실제 값입니다.&lt;/b&gt; 결과가 얼마나 복잡해 보이는지에 대한 추측이 아니라, 현재 설정으로 만들 수 있는 서로 다른 값의 개수에 대한 밑이 2인 로그입니다. &lt;b&gt;각 집합에서 최소 하나&lt;/b&gt;를 선택하면 수치가 약간 낮아지는데, 이 보장이 어떤 집합이 빠진 모든 비밀번호를 제외하기 때문이므로 올바른 동작입니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;아무것도 저장되지 않습니다.&lt;/b&gt; 이 탭은 편집기가 아니므로 표시되는 내용은 &lt;code&gt;session.json&lt;/code&gt;에 기록되지 않고, AI 백엔드로 전송되지 않으며, 연결된 MCP 클라이언트도 읽을 수 없습니다. &lt;b&gt;개인 키 저장…&lt;/b&gt;을 선택하지 않는 한 디스크에 아무것도 기록되지 않습니다. &lt;b&gt;복사&lt;/b&gt;는 값을 시스템 클립보드에 넣고 30초 후에 다시 지웁니다(그 사이에 다른 것을 복사한 경우 제외) — 이 지우기는 개인 키에는 적용되지만 공개 키에는 적용되지 않습니다. 파일에 넣고 싶다면 &lt;b&gt;편집기에 삽입&lt;/b&gt; 또는 &lt;b&gt;새 탭에서 열기&lt;/b&gt;를 사용하세요.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;난수&lt;/b&gt;는 비밀번호, 암호 문구, 키 모두 Rust 코어를 통해 운영 체제의 난수 소스에서 가져옵니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;미리 보기 창&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;보기 &amp;gt; 미리 보기 창&lt;/b&gt;(&lt;code&gt;%7&lt;/code&gt;, 또는 아이콘 행의 &lt;b&gt;미리 보기&lt;/b&gt;)은 편집기 옆에 현재 탭을 렌더링하는 창을 열며, 탭을 전환하면 따라갑니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Markdown&lt;/b&gt; 및 &lt;b&gt;HTML&lt;/b&gt; 탭은 입력하는 대로 실시간 렌더링됩니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;HTML 렌더링:&lt;/b&gt; Lite 에디션과 모든 macOS 빌드는 기본 렌더링(오래된 HTML과 CSS 일부만, 스크립트 없음)을 사용하며, 이때 머리글에 &lt;b&gt;HTML 미리 보기(기본)&lt;/b&gt;가 표시됩니다. Linux 및 Windows의 Full 에디션은 스크립트를 끄고 네트워크에서 아무것도 불러오지 않는 브라우저 엔진을 사용하며, 약 1.5 MB가 넘는 파일은 기본 렌더링으로 대체합니다. 머리글 아래 줄에 어떤 방식으로 보고 있는지 표시됩니다.&lt;/li&gt;
&lt;li&gt;창 머리글의 &lt;b&gt;브라우저에서 열기&lt;/b&gt;(HTML 탭 전용)는 저장된 파일을 기본 브라우저에서 열어 실제 페이지를 보여 줍니다. 마지막으로 저장된 버전이 표시되므로 먼저 저장하세요. 제목 없는 탭은 열기 전에 저장해야 합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Jupyter 노트북&lt;/b&gt;(&lt;code&gt;.ipynb&lt;/code&gt;)은 읽기 전용으로 표시됩니다: Markdown 및 코드 셀과 저장된 출력.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;SQL 노트북:&lt;/b&gt; &lt;code&gt;-- %%&lt;/code&gt; 줄로 나뉜 SQL 파일은 셀 목록이 됩니다. 저장된 연결을 선택한 다음 셀에서 &lt;b&gt;실행&lt;/b&gt;, &lt;b&gt;모두 실행&lt;/b&gt;을 누르거나, 편집기에서 &lt;code&gt;%8&lt;/code&gt;을 눌러 커서 위치의 셀을 실행하세요. 셀은 한 번에 하나씩 실행됩니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;데이터 분석가&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;AI 도크의 모드입니다: 도크를 열고(&lt;code&gt;%3&lt;/code&gt;) &lt;b&gt;데이터&lt;/b&gt;를 선택하세요. 데이터에 대해 평범한 말로 질문하면 어시스턴트가 CSV 파일과 저장된 데이터베이스 연결을 쿼리하고 채팅에 차트를 인라인으로 그립니다.&lt;/li&gt;
&lt;li&gt;데이터 모드에는 저장된 연결이 하나 이상 필요합니다. 데이터 행의 &lt;b&gt;연결 관리…&lt;/b&gt;에서 추가하세요: SQLite, PostgreSQL, MySQL 또는 SQL Server, 그리고 Full 에디션에서는 DuckDB.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;다이어그램&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;도구 &amp;gt; 다이어그램 — 순서도 / ER / 시스템 (.npd)&lt;/b&gt;(또는 아이콘 행의 &lt;b&gt;다이어그램&lt;/b&gt;)은 다이어그램 탭을 전환합니다: 한쪽에는 &lt;code&gt;.npd&lt;/code&gt; 텍스트, 다른 쪽에는 실시간 캔버스가 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;새로 만들기&lt;/b&gt;는 순서도, ER 다이어그램 또는 시스템 설계 템플릿에서 시작합니다. &lt;b&gt;AI 생성&lt;/b&gt;은 설명을 &lt;code&gt;.npd&lt;/code&gt;로 바꾸며 삽입하기 전에 검토할 수 있습니다. &lt;b&gt;Mermaid 가져오기&lt;/b&gt;는 붙여넣은 Mermaid 순서도를 변환합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;내보내기&lt;/b&gt;는 PNG, JPEG 또는 PDF로 쓰며, 빌드에 Qt SVG가 포함되어 있으면 SVG와 HTML도 지원합니다.&lt;/li&gt;
&lt;/ul&gt;

&lt;h3&gt;MCP 사이드카 (notepatra-mcp)&lt;/h3&gt;
&lt;ul&gt;
&lt;li&gt;&lt;code&gt;notepatra-mcp&lt;/code&gt;는 별도의 선택적 프로그램으로, Claude Desktop, Claude Code 및 기타 MCP 클라이언트가 열린 탭을 보고, 검색하고, Noter 노트를 읽고, 사용자의 승인을 받아 편집하고 저장할 수 있게 합니다.&lt;/li&gt;
&lt;li&gt;&lt;code&gt;cargo install notepatra-mcp&lt;/code&gt; 또는 릴리스 페이지에서 설치한 다음, 실행 중인 편집기와 통신하도록 &lt;code&gt;--socket&lt;/code&gt; 플래그를 사용하여 클라이언트에 등록하세요.&lt;/li&gt;
&lt;li&gt;로컬 전용입니다: 클라이언트가 stdio로 실행하며, 사용자별 로컬 소켓(Windows에서는 명명된 파이프)을 통해 Notepatra에 연결합니다.&lt;/li&gt;
&lt;li&gt;모든 쓰기는 Notepatra 안에 &lt;b&gt;승인 / 거부&lt;/b&gt; 카드를 표시하며, 응답하지 않으면 자동으로 거부됩니다. 자격 증명 파일(SSH 키, &lt;code&gt;.env&lt;/code&gt;, &lt;code&gt;*.pem&lt;/code&gt; 등)은 이를 통해 절대 읽을 수 없습니다.&lt;/li&gt;
&lt;li&gt;클라이언트별 설정 예제: &lt;a href=&quot;https://notepatra.org/mcp.html&quot;&gt;notepatra.org/mcp.html&lt;/a&gt;.&lt;/li&gt;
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
&lt;li&gt;&lt;b&gt;Tahni&lt;/b&gt;는 기본 제공 git 클라이언트입니다. 아이콘 행의 &lt;b&gt;Tahni&lt;/b&gt; 버튼, &lt;b&gt;도구 &amp;gt; Tahni&lt;/b&gt; 또는 &lt;code&gt;%1&lt;/code&gt;(으)로 현재 파일의 폴더에 대해 엽니다. 버전 저장, 브랜치 전환과 병합, 기록 보기, 푸시와 풀을 할 수 있으며 모든 작업은 &lt;b&gt;실행 취소&lt;/b&gt;할 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;code&gt;git&lt;/code&gt;을 실행하므로 git이 설치되어 있어야 합니다. &lt;b&gt;Git 활동&lt;/b&gt;에는 각 버튼이 실행한 git 명령이 표시되고, &lt;b&gt;내 터미널&lt;/b&gt;에서는 어떤 git 명령이든 입력할 수 있으며 패널이 그에 맞춰 업데이트됩니다.&lt;/li&gt;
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
        <translation>&lt;h2&gt;도구, 유틸리티, 패널&lt;/h2&gt;
&lt;ul&gt;
&lt;li&gt;&lt;b&gt;Markdown 도구:&lt;/b&gt; 선택 영역을 목록, 표, 제목, 링크, 코드 블록으로 변환합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;16진수 뷰어:&lt;/b&gt; 저장된 파일을 16진수 보기로 엽니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;해시 도구:&lt;/b&gt; MD5, SHA-1, SHA-256, SHA-512를 &lt;b&gt;유틸리티&lt;/b&gt;에서 사용할 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;Base64 도구:&lt;/b&gt; &lt;b&gt;유틸리티&lt;/b&gt; 메뉴에서 선택한 텍스트를 바로 인코딩하거나 디코딩합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;측정 도구:&lt;/b&gt; &lt;b&gt;유틸리티 &amp;gt; 측정&lt;/b&gt;에서 필요할 때 문서 눈금자와 십자선 픽셀 측정을 켜거나 끌 수 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;인코딩 도구:&lt;/b&gt; UTF-8, BOM, UTF-16, 레거시 인코딩, EOL 변환이 메뉴 표시줄 작업 흐름에 내장되어 있습니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;매크로:&lt;/b&gt; &lt;b&gt;매크로&lt;/b&gt; 메뉴에서 편집기 동작을 기록하고 재생합니다.&lt;/li&gt;
&lt;li&gt;&lt;b&gt;플러그인:&lt;/b&gt; 기본 제공 포매터 패널은 도구 메뉴에 있고, 플러그인 메뉴에는 설치한 호환 플러그인이 표시됩니다.&lt;/li&gt;
&lt;/ul&gt;

</translation>
    </message>
    <message>
        <location line="+2697"/>
        <source>Save as UTF-8</source>
        <translation>UTF-8로 저장</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>The file may be read-only, locked by another application, or you may lack write permission.</source>
        <translation>파일이 읽기 전용이거나, 다른 응용 프로그램에서 잠겨 있거나, 쓰기 권한이 없을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>The path may be invalid, the target drive read-only, or you may lack write permission.</source>
        <translation>경로가 잘못되었거나, 대상 드라이브가 읽기 전용이거나, 쓰기 권한이 없을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Close cancelled — your edits are still in the tab.</source>
        <translation>닫기를 취소했습니다 — 편집 내용은 탭에 그대로 있습니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Close cancelled.</source>
        <translation>닫기를 취소했습니다.</translation>
    </message>
    <message>
        <location line="+159"/>
        <source>Could not save the current changes first.</source>
        <translation>현재 변경 내용을 먼저 저장하지 못했습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not save the current changes first: %1</source>
        <translation>현재 변경 내용을 먼저 저장하지 못했습니다: %1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Nothing was renamed.</source>
        <translation>이름을 바꾸지 않았습니다.</translation>
    </message>
    <message>
        <location line="+103"/>
        <source>The other files are still saved.</source>
        <translation>다른 파일은 그대로 저장됩니다.</translation>
    </message>
    <message>
        <location line="+84"/>
        <source>Normali&amp;ze Unicode (NFC)</source>
        <translation>Unicode 정규화(NFC)(&amp;Z)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Unicode in the selection normalized to NFC</source>
        <translation>선택 영역의 Unicode를 NFC로 정규화했습니다</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unicode in the document normalized to NFC</source>
        <translation>문서의 Unicode를 NFC로 정규화했습니다</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The selection is already in NFC</source>
        <translation>선택 영역이 이미 NFC입니다</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The document is already in NFC</source>
        <translation>문서가 이미 NFC입니다</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Line Operations</source>
        <translation>줄 작업(&amp;L)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Move Line Do&amp;wn</source>
        <translation>줄 아래로 이동(&amp;W)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Sort Lexicographically Desce&amp;nding</source>
        <translation>사전순 내림차순 정렬(&amp;N)</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Delete lines that have no characters at all. Lines with only spaces or tabs stay.</source>
        <translation>문자가 전혀 없는 줄을 삭제합니다. 공백이나 탭만 있는 줄은 남습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Delete empty lines and lines that have only whitespace (spaces, tabs).</source>
        <translation>빈 줄과 공백 문자(공백, 탭)만 있는 줄을 삭제합니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Re&amp;verse Line Order</source>
        <translation>줄 순서 뒤집기(&amp;V)</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Uncomment Bl&amp;ock</source>
        <translation>블록 주석 해제(&amp;O)</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Space to T&amp;AB</source>
        <translation>공백을 탭으로(&amp;A)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Date (long)  — %1</source>
        <extracomment>%1 = an example long date (20 April 2026) as it will be inserted.</extracomment>
        <translation>날짜(길게)  — %1</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>&amp;Emoji &amp;&amp; Symbols...</source>
        <translation>이모지 &amp;&amp; 기호(&amp;E)...</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>This field is read-only.</source>
        <translation>이 필드는 읽기 전용입니다.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Toggle &amp;Unicode Code / Character</source>
        <extracomment>Shortcut Alt+X: no top-level menu (File, Edit, ...) may use X as its Alt letter.</extracomment>
        <translation>Unicode 코드/문자 전환(&amp;U)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Hex code before the caret (1F525 or U+1F525) to its character, or the character before the caret to its code</source>
        <translation>커서 앞의 16진수 코드(1F525 또는 U+1F525)를 문자로, 또는 커서 앞의 문자를 코드로 변환</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Phonetic T&amp;yping</source>
        <translation>음역 입력(&amp;Y)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&amp;Phonetic Typing</source>
        <translation>음역 입력(&amp;P)</translation>
    </message>
    <message>
        <location line="+226"/>
        <source>Show Control Characters and Line Breaks</source>
        <translation>제어 문자 및 줄 바꿈 표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Control characters such as ESC and BEL, and the line breaks that are not CR or LF: vertical tab, form feed, next line, line and paragraph separator</source>
        <translation>ESC, BEL 같은 제어 문자와 CR, LF가 아닌 줄 바꿈: 세로 탭, 폼 피드, 다음 줄, 줄 구분 기호와 단락 구분 기호</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Format Characters and Special Spaces</source>
        <translation>서식 문자 및 특수 공백 표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Zero-width and bidirectional formatting characters, the byte order mark, tag characters, and every space other than the plain one</source>
        <translation>너비가 0인 문자와 양방향 서식 문자, 바이트 순서 표시, 태그 문자, 그리고 일반 공백을 제외한 모든 공백</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Default-Ignorable Characters</source>
        <translation>기본 무시 가능 문자 표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Characters Unicode lets a font draw as nothing: variation selectors, Hangul fillers, joiners and the format characters among them</source>
        <translation>유니코드에서 글꼴이 아무것도 그리지 않아도 되는 문자: 이형 선택자, 한글 채움 문자, 결합 문자 및 그중의 서식 문자</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Symbol Labels</source>
        <translation>기호 레이블</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Short Name</source>
        <translation>약어</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Code Point</source>
        <translation>코드 포인트</translation>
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
        <translation>기본 제공 git 클라이언트인 Tahni를 엽니다: 버전 저장, 브랜치, 기록, 푸시와 풀. 모든 작업을 실행 취소할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+225"/>
        <source>On-Screen Keyboard</source>
        <translation>화상 키보드</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A keyboard for every supported language that types into the editor: click its keys, or type on yours through its layout.</source>
        <translation>지원되는 모든 언어용 키보드로, 편집기에 입력합니다: 키를 클릭하거나, 사용 중인 키보드로 이 배열에 따라 입력하세요.</translation>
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
        <translation>AI 어시스턴트 (Ollama 통합)

사전 요구 사항:
  1. Ollama 설치:  curl -fsSL https://ollama.com/install.sh | sh
  2. 모델 받기:    ollama pull qwen2.5-coder:3b
  3. 서버 시작:    ollama serve

사용법:
  1. 편집기에서 코드 선택
  2. AI 패널 열기:  Ctrl+Shift+A
  3. 작업 클릭:
       설명        — 코드가 하는 일을 설명
       버그 찾기   — 문제를 찾아 수정 방법 제안
       리팩터링    — 코드를 더 깔끔하게 다시 작성
       테스트 작성 — 단위 테스트 생성
       주석 추가   — 코드에 주석 달기
       문서 생성   — docstring/JSDoc 추가
       최적화      — 성능 개선
       변환        — 다른 언어로 변환
  4. 또는 원하는 프롬프트 입력
  5. &apos;커서 위치에 삽입&apos; 또는 &apos;선택 영역 바꾸기&apos; 클릭

모델: qwen2.5-coder:3b (기본값), llama3.2:3b, codellama:7b,
        deepseek-coder:6.7b, mistral:7b, phi3:mini

Ollama를 사용하면 모든 처리가 로컬에서 이루어집니다. 컴퓨터 밖으로 아무것도 나가지 않습니다.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>How REST Client Works...</source>
        <translation>REST 클라이언트 작동 방식...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>REST Client — How It Works</source>
        <translation>REST 클라이언트 — 작동 방식</translation>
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
        <translation>REST 클라이언트 (.http 파일)

편집기에서 HTTP 요청을 작성하세요:

  GET https://api.github.com/users/octocat
  Authorization: Bearer YOUR_TOKEN

  ###

  POST https://api.example.com/data
  Content-Type: application/json

  {&quot;name&quot;: &quot;test&quot;, &quot;value&quot;: 42}

사용법:
  1. 파일을 .http 또는 .rest로 저장
  2. 요청 안에 캐럿을 두고 %1 누르기
     (또는 녹색 표시를 클릭하거나, 마우스 오른쪽 버튼 &gt; 요청 보내기)
  3. REST 클라이언트 탭에 상태, 본문, 헤더가 표시됨

변수: @name = value 줄, 어디서나 {{name}}, 그리고
파일 옆의 http-client.env.json에 있는 환경.
###은 한 파일 안의 여러 요청을 구분합니다</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>F&amp;ormat</source>
        <translation>서식(&amp;O)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>E&amp;ncoding</source>
        <translation>인코딩(&amp;N)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Reinterpret bytes as</source>
        <translation>다음 인코딩으로 바이트 재해석</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Discard unsaved changes?</source>
        <translation>저장되지 않은 변경 내용을 버리시겠습니까?</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reinterpreting bytes as %1 will reload the file from disk and discard your unsaved edits.

Continue?</source>
        <translation>바이트를 %1(으)로 재해석하면 디스크에서 파일을 다시 불러오고 저장되지 않은 편집 내용이 버려집니다.

계속하시겠습니까?</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encoding error</source>
        <translation>인코딩 오류</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not reload the file as %1. The codec may not be available.</source>
        <translation>파일을 %1(으)로 다시 불러올 수 없습니다. 코덱을 사용할 수 없을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Convert to</source>
        <translation>다음으로 변환</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Cannot convert</source>
        <translation>변환할 수 없음</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Convert to UTF-8 (legacy shortcut)</source>
        <translation>UTF-8로 변환(레거시 바로 가기)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&amp;Language</source>
        <translation>언어(&amp;L)</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>SQL Dialects</source>
        <translation>SQL 방언</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>More Languages</source>
        <translation>기타 언어</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Settin&amp;gs</source>
        <translation>설정(&amp;G)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&amp;Preferences...</source>
        <translation>환경 설정(&amp;P)...</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Manage &amp;Fonts...</source>
        <translation>글꼴 관리(&amp;F)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Download premium open-source fonts (JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …) to use as the editor or UI font.</source>
        <translation>편집기 또는 UI 글꼴로 사용할 고급 오픈 소스 글꼴(JetBrains Mono, Fira Code, Cascadia Code, IBM Plex, Inter, Source Serif, …)을 다운로드합니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Theme</source>
        <translation>테마(&amp;T)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>System (follow OS)</source>
        <translation>시스템(OS 설정 따르기)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Light</source>
        <comment>theme</comment>
        <translation>밝게</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dark</source>
        <comment>theme</comment>
        <translation>어둡게</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Settings</source>
        <translation>탭 설정</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use Spaces</source>
        <translation>공백 사용</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Use Tabs</source>
        <translation>탭 사용</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Tab Width: %1</source>
        <translation>탭 너비: %1</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Util&amp;ities</source>
        <translation>유틸리티(&amp;I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Measurement</source>
        <translation>측정</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Document Rulers</source>
        <translation>문서 눈금자</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Crosshair Pixel Measure</source>
        <translation>십자선 픽셀 측정</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+7"/>
        <source>Hash</source>
        <translation>해시</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Base64 Encode</source>
        <translation>Base64 인코딩</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Base64 Decode</source>
        <translation>Base64 디코딩</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>URL Encode</source>
        <translation>URL 인코딩</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>URL Decode</source>
        <translation>URL 디코딩</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Format SQL</source>
        <translation>SQL 서식 지정</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Format SQL (lowercase)</source>
        <translation>SQL 서식 지정(소문자)</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Compare with File...</source>
        <translation>파일과 비교...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Select file to compare</source>
        <translation>비교할 파일 선택</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Current</source>
        <comment>compare pane: the current tab</comment>
        <translation>현재</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Compare Two Open Tabs...</source>
        <translation>열린 두 탭 비교...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+2782"/>
        <source>Compare</source>
        <translation>비교</translation>
    </message>
    <message>
        <location line="-2782"/>
        <source>Need at least 2 open tabs to compare.</source>
        <translation>비교하려면 탭이 2개 이상 열려 있어야 합니다.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Formatters</source>
        <translation>포매터</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>SQL Formatter (inbuilt)</source>
        <translation>SQL 포매터(기본 제공)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>SQL Formatter</source>
        <translation>SQL 포매터</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Compare (inbuilt)</source>
        <translation>비교(기본 제공)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Compare two files or tabs side by side, with every difference marked.</source>
        <translation>두 파일이나 탭을 나란히 비교하고 차이를 모두 표시합니다.</translation>
    </message>
    <message>
        <source>Working copy</source>
        <translation type="vanished">작업 사본</translation>
    </message>
    <message>
        <source>Resolve conflicts — %1</source>
        <translation type="vanished">충돌 해결 — %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>JSON Tools (inbuilt)</source>
        <translation>JSON 도구(기본 제공)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+252"/>
        <source>JSON Tools</source>
        <translation>JSON 도구</translation>
    </message>
    <message>
        <location line="-237"/>
        <location line="+261"/>
        <location line="+218"/>
        <source>Show thinking (slower, may break format)</source>
        <translation>생각 표시(느려지고 형식이 깨질 수 있음)</translation>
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
        <translation>AI 수정 (Ollama)</translation>
    </message>
    <message>
        <location line="-626"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>Before</source>
        <translation>변경 전</translation>
    </message>
    <message>
        <location line="-472"/>
        <location line="+254"/>
        <location line="+218"/>
        <source>After</source>
        <translation>변경 후</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>Empty input — paste JSON into the panel below first</source>
        <translation>입력이 비어 있습니다 — 먼저 아래 패널에 JSON을 붙여넣으세요</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+242"/>
        <location line="+218"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama가 실행 중이 아닙니다 — 시작하세요: ollama serve</translation>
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
        <translation>Ollama가 실행 중이 아닙니다.

설정:
  1. 설치:      curl -fsSL https://ollama.com/install.sh | sh
  2. 모델 받기: ollama pull qwen2.5:7b
  3. 시작:      ollama serve
  4. AI 수정을 다시 클릭</translation>
    </message>
    <message>
        <location line="-444"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>No models installed — run: ollama pull qwen2.5:7b</source>
        <translation>설치된 모델이 없습니다 — 실행하세요: ollama pull qwen2.5:7b</translation>
    </message>
    <message>
        <location line="-451"/>
        <source>Asking %1 to fix the JSON (with reasoning)...</source>
        <translation>%1에 JSON 수정을 요청하는 중(추론 포함)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the JSON...</source>
        <translation>%1에 JSON 수정을 요청하는 중...</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+240"/>
        <location line="+218"/>
        <source>Asking %1...
</source>
        <translation>%1에 요청하는 중...
</translation>
    </message>
    <message>
        <location line="-396"/>
        <location line="+233"/>
        <location line="+220"/>
        <source>AI Fixing...</source>
        <translation>AI 수정 중...</translation>
    </message>
    <message>
        <location line="-413"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>(model returned empty response after stripping)

Raw response:
%1</source>
        <translation>(정리 후 모델이 빈 응답을 반환했습니다)

원시 응답:
%1</translation>
    </message>
    <message>
        <location line="-441"/>
        <location line="+224"/>
        <location line="+218"/>
        <source>Failed: AI Fix returned an empty reply — try a different model or enable Show thinking</source>
        <translation>실패: AI 수정이 빈 답변을 반환했습니다 — 다른 모델을 사용하거나 생각 표시를 켜 보세요</translation>
    </message>
    <message>
        <location line="-436"/>
        <source>Failed: AI Fix — the model&apos;s reply is not valid JSON: %1 (the reply is shown below)</source>
        <translation>실패: AI 수정 — 모델의 답변이 올바른 JSON이 아닙니다: %1 (답변은 아래에 표시됨)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply is not valid JSON: %1</source>
        <translation>답변이 올바른 JSON이 아닙니다: %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <location line="+213"/>
        <location line="+214"/>
        <source>Done: AI Fix — %1 chars, %2 lines (%3). Click Show Diff to see changes.</source>
        <translation>완료: AI 수정 — %1자, %2줄(%3). 변경 내용을 보려면 차이 보기를 클릭하세요.</translation>
    </message>
    <message>
        <location line="-410"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Failed: AI Fix — %1</source>
        <translation>실패: AI 수정 — %1</translation>
    </message>
    <message>
        <location line="-420"/>
        <location line="+216"/>
        <location line="+205"/>
        <source>Error: %1

Is Ollama running? Try: ollama serve</source>
        <translation>오류: %1

Ollama가 실행 중인가요? 다음을 실행해 보세요: ollama serve</translation>
    </message>
    <message>
        <location line="-408"/>
        <source>HTML Tools (inbuilt)</source>
        <translation>HTML 도구(기본 제공)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+208"/>
        <source>HTML Tools</source>
        <translation>HTML 도구</translation>
    </message>
    <message>
        <location line="-157"/>
        <source>Empty input — paste HTML into the panel below first</source>
        <translation>입력이 비어 있습니다 — 먼저 아래 패널에 HTML을 붙여넣으세요</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix the HTML (with reasoning)...</source>
        <translation>%1에 HTML 수정을 요청하는 중(추론 포함)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix the HTML...</source>
        <translation>%1에 HTML 수정을 요청하는 중...</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>Not formatted: AI Fix — the formatter could not follow the model&apos;s HTML: %1 (the reply is shown below as is)</source>
        <translation>서식 지정 안 됨: AI 수정 — 포매터가 모델의 HTML을 처리할 수 없습니다: %1 (답변은 아래에 그대로 표시됨)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reply not formatted: %1</source>
        <translation>답변의 서식을 지정하지 못했습니다: %1</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Bracket Tools (inbuilt)</source>
        <translation>괄호 도구(기본 제공)</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+192"/>
        <source>Bracket Tools</source>
        <translation>괄호 도구</translation>
    </message>
    <message>
        <location line="-144"/>
        <source>Empty input — paste code into the panel below first</source>
        <translation>입력이 비어 있습니다 — 먼저 아래 패널에 코드를 붙여넣으세요</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Asking %1 to fix brackets (with reasoning)...</source>
        <translation>%1에 괄호 수정을 요청하는 중(추론 포함)...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Asking %1 to fix brackets...</source>
        <translation>%1에 괄호 수정을 요청하는 중...</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>Pl&amp;ugins</source>
        <translation>플러그인(&amp;U)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>(no user plugins installed)</source>
        <translation>(설치된 사용자 플러그인 없음)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run: %1 v%2</source>
        <translation>실행: %1 v%2</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Open Plugins Folder</source>
        <translation>플러그인 폴더 열기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How to Write a Plugin...</source>
        <translation>플러그인 작성 방법...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Write a Plugin</source>
        <translation>플러그인 작성</translation>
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
        <translation>Notepatra 플러그인 API

myplugin.cpp 만들기:

  extern &quot;C&quot; {
    const char* notepatra_plugin_name() { return &quot;Name&quot;; }
    char* notepatra_plugin_run(const char* text, int len) {
      // transform text, return malloc&apos;d result
    }
  }

컴파일:  %1
넣을 위치:  %2/
Notepatra를 다시 시작하세요.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>&amp;Macro</source>
        <translation>매크로(&amp;M)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Start &amp;Recording</source>
        <translation>기록 시작(&amp;R)</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro recording started...</source>
        <translation>매크로 기록을 시작했습니다...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>S&amp;top Recording</source>
        <translation>기록 중지(&amp;T)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Macro recording stopped.</source>
        <translation>매크로 기록을 중지했습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&amp;Playback</source>
        <translation>재생(&amp;P)</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+13"/>
        <source>No macro recorded.</source>
        <translation>기록된 매크로가 없습니다.</translation>
    </message>
    <message>
        <location line="-7"/>
        <source>Macro played.</source>
        <translation>매크로를 재생했습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Run &amp;Multiple Times...</source>
        <translation>여러 번 실행(&amp;M)...</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Run Macro Multiple Times</source>
        <translation>매크로 여러 번 실행</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Number of times to run:</source>
        <translation>실행 횟수:</translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>Macro played %n time(s).</source>
        <translation>
            <numerusform>매크로를 %n회 재생했습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+232"/>
        <source>

GIT
  %1Tahni (versions, branches, Undo)</source>
        <translation>

GIT
  %1Tahni(버전, 브랜치, 실행 취소)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;%3 file extensions · %4 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number, %3 = file extension count, %4 = lexer count.</extracomment>
        <translation>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;AI 시대를 위해 만든 최초의 편집기.&lt;/p&gt;&lt;p&gt;Linux, macOS, Windows용 초고속 네이티브 코드 편집기.&lt;br&gt;네이티브 C++ + Rust. Electron 없음.&lt;br&gt;파일 확장자 %3개 · 언어 렉서 %4개. 플러그인 시스템. 2 GB 파일.&lt;br&gt;AI 백엔드 6개 — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. 원격 분석 없음.&lt;/p&gt;&lt;p&gt;웹사이트: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;소스: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;구상: &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Claude로 제작.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+2434"/>
        <source>Typing: %1</source>
        <extracomment>Status bar while phonetic typing is on; %1 = the language in its own script.</extracomment>
        <translation>음역 입력: %1</translation>
    </message>
    <message>
        <source>Macro played %1 time(s).</source>
        <translation type="vanished">매크로를 %1회 재생했습니다.</translation>
    </message>
    <message>
        <location line="-2698"/>
        <source>&amp;Save Current Macro...</source>
        <translation>현재 매크로 저장(&amp;S)...</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>No macro to save.</source>
        <translation>저장할 매크로가 없습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+10"/>
        <source>Save Macro</source>
        <translation>매크로 저장</translation>
    </message>
    <message>
        <location line="-10"/>
        <location line="+17"/>
        <source>Macro Files (*.macro);;All Files (*)</source>
        <comment>file dialog filters: translate the words only; keep the (*.macro) and (*) patterns, the ;; separator, and add no other ASCII parentheses</comment>
        <translation>매크로 파일 (*.macro);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>Macro saved to %1</source>
        <translation>매크로를 %1에 저장했습니다</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Could not write to %1</source>
        <translation>%1에 쓸 수 없습니다</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Load Macro...</source>
        <translation>매크로 불러오기(&amp;L)...</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+4"/>
        <location line="+12"/>
        <source>Load Macro</source>
        <translation>매크로 불러오기</translation>
    </message>
    <message>
        <location line="-12"/>
        <source>Could not read %1</source>
        <translation>%1을(를) 읽을 수 없습니다</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Macro loaded from %1</source>
        <translation>%1에서 매크로를 불러왔습니다</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Invalid macro file.</source>
        <translation>잘못된 매크로 파일입니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&amp;Run</source>
        <translation>실행(&amp;R)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run...</source>
        <translation>실행...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run</source>
        <translation>실행</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Command:</source>
        <translation>명령:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open Containing Folder</source>
        <translation>포함 폴더 열기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open in Terminal</source>
        <translation>터미널에서 열기</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>&amp;Window</source>
        <translation>창(&amp;W)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Windows...</source>
        <translation>창 목록...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Windows</source>
        <comment>dialog title: list of open tabs</comment>
        <translation>창 목록</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>&amp;Help</source>
        <translation>도움말(&amp;H)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Feature and Tool Guide...</source>
        <translation>기능 및 도구 가이드...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notepatra Help Guide</source>
        <translation>Notepatra 도움말 가이드</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the built-in help guide to Notepatra&apos;s features and tools</source>
        <translation>Notepatra의 기능과 도구에 대한 기본 제공 도움말 가이드 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Documentation</source>
        <translation>설명서</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Open the online documentation at notepatra.org/docs.html</source>
        <translation>notepatra.org/docs.html에서 온라인 설명서 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show Welcome Tab</source>
        <translation>시작 탭 표시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the Welcome tab (or switch to it if it is already open)</source>
        <translation>시작 탭 열기(이미 열려 있으면 해당 탭으로 전환)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>How the AI Assistant works…</source>
        <translation>AI 어시스턴트 작동 방식…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>How the AI Assistant works</source>
        <translation>AI 어시스턴트 작동 방식</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>&lt;h3&gt;Notepatra AI is local-first&lt;/h3&gt;&lt;p&gt;By default, your code &lt;b&gt;never leaves your machine&lt;/b&gt;. No mandatory API key, no telemetry. The default backend is local (Ollama / llama.cpp).&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;You can &lt;em&gt;opt in&lt;/em&gt; to cloud LLMs (OpenAI, OpenRouter, Anthropic-via-proxy, Gemini-via-OpenRouter, etc.) via the OpenAI-compatible backend — those requests leave your machine if you choose them.&lt;/p&gt;&lt;p&gt;Pick a backend in &lt;b&gt;Settings → Preferences → AI&lt;/b&gt;:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt; (easiest) — install from &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;, run &lt;code&gt;ollama serve&lt;/code&gt;, pull a small model: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt; (most control) — grab any &lt;code&gt;.gguf&lt;/code&gt; from &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt; and run &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI-compat&lt;/b&gt; — works with LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter, or OpenAI itself. Paste the base URL (and API key if needed).&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;Once a backend is reachable, the AI panel model dropdown auto-populates and you can click &lt;b&gt;Explain / Find Bugs / Refactor / Write Tests&lt;/b&gt; or type a custom prompt.&lt;/p&gt;&lt;p&gt;For CPU-only / 16 GB laptops, Notepatra auto-picks the smallest installed model: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;Shortcut: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;Full docs: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</source>
        <translation>&lt;h3&gt;Notepatra AI는 로컬 우선입니다&lt;/h3&gt;&lt;p&gt;기본적으로 코드는 &lt;b&gt;컴퓨터 밖으로 절대 나가지 않습니다&lt;/b&gt;. 필수 API 키도, 원격 분석도 없습니다. 기본 백엔드는 로컬(Ollama / llama.cpp)입니다.&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px;&apos;&gt;OpenAI 호환 백엔드를 통해 클라우드 LLM(OpenAI, OpenRouter, 프록시를 통한 Anthropic, OpenRouter를 통한 Gemini 등)을 &lt;em&gt;선택적으로&lt;/em&gt; 사용할 수 있습니다 — 이를 선택하면 해당 요청은 컴퓨터 밖으로 전송됩니다.&lt;/p&gt;&lt;p&gt;&lt;b&gt;설정 → 환경 설정 → AI&lt;/b&gt;에서 백엔드를 선택하세요:&lt;/p&gt;&lt;ul&gt;&lt;li&gt;&lt;b&gt;Ollama&lt;/b&gt;(가장 쉬움) — &lt;a href=&apos;https://ollama.com&apos;&gt;ollama.com&lt;/a&gt;에서 설치하고 &lt;code&gt;ollama serve&lt;/code&gt;를 실행한 다음 작은 모델을 받으세요: &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;.&lt;/li&gt;&lt;li&gt;&lt;b&gt;llama.cpp&lt;/b&gt;(가장 세밀한 제어) — &lt;a href=&apos;https://huggingface.co&apos;&gt;huggingface.co&lt;/a&gt;에서 &lt;code&gt;.gguf&lt;/code&gt; 파일을 받아 &lt;code&gt;llama-server -m model.gguf --port 8080&lt;/code&gt;을 실행하세요.&lt;/li&gt;&lt;li&gt;&lt;b&gt;OpenAI 호환&lt;/b&gt; — LM Studio, Jan, vLLM, KoboldCpp, llamafile, text-generation-webui, OpenRouter 또는 OpenAI 자체와 함께 동작합니다. 기본 URL(필요하면 API 키도)을 붙여넣으세요.&lt;/li&gt;&lt;/ul&gt;&lt;p&gt;백엔드에 연결되면 AI 패널의 모델 드롭다운이 자동으로 채워지며, &lt;b&gt;설명 / 버그 찾기 / 리팩터링 / 테스트 작성&lt;/b&gt;을 클릭하거나 원하는 프롬프트를 입력할 수 있습니다.&lt;/p&gt;&lt;p&gt;CPU 전용 / 16 GB 노트북에서는 Notepatra가 설치된 가장 작은 모델을 자동으로 선택합니다: qwen2.5-coder:3b → qwen2.5:3b → gemma2:2b → gemma3:4b → llama3.2:3b.&lt;/p&gt;&lt;p&gt;바로 가기 키: &lt;b&gt;%1&lt;/b&gt;&lt;/p&gt;&lt;p&gt;전체 설명서: &lt;a href=&apos;https://notepatra.org/docs.html#ai-overview&apos;&gt;notepatra.org/docs.html#ai-overview&lt;/a&gt;&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Explains Notepatra&apos;s three AI backends: Ollama, llama.cpp, OpenAI-compat.</source>
        <translation>Notepatra의 세 가지 AI 백엔드(Ollama, llama.cpp, OpenAI 호환)를 설명합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+4"/>
        <source>Keyboard Shortcuts</source>
        <translation>바로 가기 키</translation>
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
        <translation>파일
  Ctrl+N          새로 만들기
  Ctrl+O          열기
  Ctrl+S          저장
  Ctrl+Shift+S    다른 이름으로 저장
  Ctrl+W          닫기
  Ctrl+P          인쇄

편집
  Ctrl+Z          실행 취소
  Ctrl+Y          다시 실행
  Ctrl+D          줄 복제
  Ctrl+Shift+K    줄 삭제
  Ctrl+Shift+Up   줄 위로 이동
  Ctrl+Shift+Down 줄 아래로 이동
  Ctrl+/          주석 전환
  Ctrl+Shift+U    대문자
  Ctrl+U          소문자

검색
  Ctrl+F          찾기
  %1바꾸기
  Ctrl+Shift+F    파일에서 찾기
  F3              다음 찾기
  Shift+F3        이전 찾기
  Ctrl+G          줄로 이동
  Ctrl+B          짝이 맞는 괄호로 이동
  Ctrl+F2         책갈피 전환
  F2              다음 책갈피

보기
  %2전체 화면
  Ctrl+=          확대
  Ctrl+-          축소
  Ctrl+0          확대/축소 초기화
  Alt+0           모두 접기
  Alt+Shift+0     모두 펼치기

패널
  %3터미널
  %4AI 어시스턴트
  Ctrl+Shift+R    REST 클라이언트
  %5요청 보내기(.http)
  Ctrl+Shift+E    파일 탐색기
  Ctrl+Shift+M    매크로 기록(매크로 메뉴)

탭
  Ctrl+Tab        다음 탭
  Ctrl+Shift+Tab  이전 탭
  가운데 클릭     탭 닫기
  두 번 클릭      새 탭(빈 영역에서)</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>

TYPING
  %1Phonetic Typing on/off</source>
        <translation>

입력
  %1음역 입력 켜기/끄기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>
  %1On-Screen Keyboard</source>
        <translation>
  %1화상 키보드</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>

INSERT
  %1Emoji &amp; Symbols
  %2Hex code &lt;-&gt; character (as in Word)</source>
        <translation>

삽입
  %1이모지 및 기호
  %2코드(16진수) &lt;-&gt; 문자(Word와 같음)</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Check for Updates...</source>
        <translation>업데이트 확인...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Notepatra on GitHub</source>
        <translation>GitHub의 Notepatra</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Latest Release...</source>
        <translation>최신 릴리스...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Report an Issue...</source>
        <translation>문제 보고...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>About Notepatra</source>
        <translation>Notepatra 정보</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>About %1</source>
        <translation>%1 정보</translation>
    </message>
    <message>
        <source>&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;The first editor built for the AI era.&lt;/p&gt;&lt;p&gt;A blazing-fast native code editor for Linux, macOS, and Windows.&lt;br&gt;Native C++ + Rust. No Electron.&lt;br&gt;238 file extensions · 82 language lexers. Plugin system. 2 GB files.&lt;br&gt;6 AI backends — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. Zero telemetry.&lt;/p&gt;&lt;p&gt;🌐 Website: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 Source: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;Envisioned by &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Built with Claude.&lt;/p&gt;</source>
        <extracomment>%1 = product name, %2 = version number.</extracomment>
        <translation type="vanished">&lt;h2 style=&apos;margin:0 0 6px 0;&apos;&gt;%1 v%2&lt;/h2&gt;&lt;p style=&apos;color:#888; margin:0 0 14px 0;&apos;&gt;AI 시대를 위해 만든 최초의 편집기.&lt;/p&gt;&lt;p&gt;Linux, macOS, Windows용 초고속 네이티브 코드 편집기.&lt;br&gt;네이티브 C++ + Rust. Electron 없음.&lt;br&gt;파일 확장자 238개 · 언어 렉서 82개. 플러그인 시스템. 2 GB 파일.&lt;br&gt;AI 백엔드 6개 — Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI. 원격 분석 없음.&lt;/p&gt;&lt;p&gt;🌐 웹사이트: &lt;a href=&apos;https://notepatra.org&apos;&gt;notepatra.org&lt;/a&gt;&lt;br&gt;💻 소스: &lt;a href=&apos;https://github.com/singhpratech/notepatra&apos;&gt;github.com/singhpratech/notepatra&lt;/a&gt;&lt;/p&gt;&lt;p style=&apos;color:#888; font-size:11px; margin-top:14px;&apos;&gt;구상: &lt;a href=&apos;https://theaivibe.org/about&apos;&gt;Prateek Singh&lt;/a&gt;. Claude로 제작.&lt;/p&gt;</translation>
    </message>
    <message>
        <location line="+87"/>
        <source>Noter reminder</source>
        <translation>Noter 미리 알림</translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>Noter — %n reminder(s) fired while you were away</source>
        <translation>
            <numerusform>Noter — 자리를 비운 동안 미리 알림 %n개가 울렸습니다</numerusform>
        </translation>
    </message>
    <message>
        <location line="+3"/>
        <source>
…and %1 more</source>
        <translation>
…외 %1개</translation>
    </message>
    <message>
        <location line="+70"/>
        <source>Diagram</source>
        <translation>다이어그램</translation>
    </message>
    <message>
        <source>No editor tab to insert into — open a file first.</source>
        <translation type="vanished">삽입할 편집기 탭이 없습니다 — 먼저 파일을 여세요.</translation>
    </message>
    <message>
        <source>Inserted into &quot;%1&quot;. It is an editor buffer now — it will be written to the session file if you leave it open.</source>
        <translation type="vanished">&quot;%1&quot;에 삽입했습니다. 이제 편집기 버퍼이므로 열어 두면 세션 파일에 기록됩니다.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Opened as an editor tab. This is no longer covered by the generator&apos;s guarantees — an unsaved buffer is written to the session file and its contents reach the AI context.</source>
        <translation>편집기 탭으로 열었습니다. 이제 생성기의 보장이 적용되지 않습니다 — 저장되지 않은 버퍼는 세션 파일에 기록되며 그 내용이 AI 컨텍스트에 포함됩니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Password Generator</source>
        <translation>비밀번호 생성기</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Built-in Tools</source>
        <translation>기본 제공 도구</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Search</source>
        <comment>toolbar button</comment>
        <translation>검색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Recursively search file names + contents (Ctrl+Shift+G)</source>
        <translation>파일 이름 + 내용을 재귀적으로 검색 (Ctrl+Shift+G)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle AI Assistant dock (%1) — ON / OFF</source>
        <translation>AI 어시스턴트 도크 전환 (%1) — 켜기 / 끄기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Password</source>
        <comment>toolbar button</comment>
        <translation>비밀번호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Password Generator — passwords, passphrases and SSH keys, offline — ON / OFF</source>
        <translation>비밀번호 생성기 전환 — 비밀번호, 암호 문구, SSH 키, 오프라인 — 켜기 / 끄기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Terminal</source>
        <comment>toolbar button</comment>
        <translation>터미널</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the built-in terminal</source>
        <translation>기본 제공 터미널 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Tahni, the git client: branches, history, commit, push and pull</source>
        <translation>git 클라이언트 Tahni 열기: 브랜치, 기록, 커밋, 푸시, 풀</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compare</source>
        <comment>toolbar button</comment>
        <translation>비교</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Compare</source>
        <translation>비교 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open JSON Tools</source>
        <translation>JSON 도구 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open HTML Tools</source>
        <translation>HTML 도구 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open SQL Formatter</source>
        <translation>SQL 포매터 열기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Brackets</source>
        <comment>toolbar button</comment>
        <translation>괄호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open Bracket Tools</source>
        <translation>괄호 도구 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open REST Client</source>
        <translation>REST 클라이언트 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Toggle Noter — meeting thinkpad (Ctrl+Alt+N) — ON / OFF</source>
        <translation>Noter 전환 — 회의 메모장 (Ctrl+Alt+N) — 켜기 / 끄기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Diagram</source>
        <comment>toolbar button</comment>
        <translation>다이어그램</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Diagram — flow / ER / system (.npd) — ON / OFF</source>
        <translation>다이어그램 전환 — 순서도 / ER / 시스템 (.npd) — 켜기 / 끄기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Preview</source>
        <comment>toolbar button</comment>
        <translation>미리 보기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle Preview — Markdown / HTML / .ipynb / SQL cells (%1) — ON / OFF</source>
        <translation>미리 보기 전환 — Markdown / HTML / .ipynb / SQL 셀 (%1) — 켜기 / 끄기</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Open a file first</source>
        <translation>먼저 파일을 여세요</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Select code first, then press Ctrl+I</source>
        <translation>먼저 코드를 선택한 다음 Ctrl+I를 누르세요</translation>
    </message>
    <message>
        <location line="+101"/>
        <source>Unsaved edits from the last session were not replayed: %1.</source>
        <translation>지난 세션의 저장되지 않은 편집 내용을 다시 적용하지 않았습니다: %1.</translation>
    </message>
    <message>
        <location line="+265"/>
        <source>Another Notepatra window is restoring your saved session — this window opened separately and won&apos;t auto-save the session.</source>
        <translation>다른 Notepatra 창에서 저장된 세션을 복원하고 있습니다 — 이 창은 별도로 열렸으므로 세션을 자동 저장하지 않습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>The previous Notepatra session didn&apos;t finish restoring — likely a file in your tab list hung on open.
Your tab list is preserved at:
%1
To retry, remove the problematic entry from that file, then rename it back to session.json.</source>
        <translation>이전 Notepatra 세션의 복원이 완료되지 않았습니다 — 탭 목록의 파일 하나가 열리는 중에 멈췄을 가능성이 있습니다.
탭 목록은 다음 위치에 보존되어 있습니다:
%1
다시 시도하려면 해당 파일에서 문제가 되는 항목을 제거한 다음 이름을 다시 session.json으로 바꾸세요.</translation>
    </message>
    <message>
        <location line="+88"/>
        <source>The latest edits of tab &quot;%1&quot; were not replayed: %2.</source>
        <translation>탭 &quot;%1&quot;의 최근 편집 내용을 다시 적용하지 않았습니다: %2.</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>Session tab dropped — file could not be read: %1</source>
        <translation>세션 탭을 제외했습니다 — 파일을 읽을 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+86"/>
        <source>Session tab dropped — file no longer exists: %1</source>
        <translation>세션 탭을 제외했습니다 — 파일이 더 이상 없습니다: %1</translation>
    </message>
    <message>
        <location line="+145"/>
        <source>…and %1 more</source>
        <translation>…외 %1개</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Notepatra — startup notices</source>
        <translation>Notepatra — 시작 알림</translation>
    </message>
    <message>
        <location line="+202"/>
        <source>File Deleted</source>
        <translation>파일 삭제됨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action took &quot;%1&quot; out of the folder.

Keep this file in editor?</source>
        <translation>Git 작업으로 &quot;%1&quot;이(가) 폴더에서 빠졌습니다.

이 파일을 편집기에 유지하시겠습니까?</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The file &quot;%1&quot; has been deleted by another program.

Keep this file in editor?</source>
        <translation>&quot;%1&quot; 파일이 다른 프로그램에 의해 삭제되었습니다.

이 파일을 편집기에 유지하시겠습니까?</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>File Changed</source>
        <translation>파일 변경됨</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Git action changed &quot;%1&quot;, and its tab has changes you have not saved.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>Git 작업으로 &quot;%1&quot;이(가) 변경되었으며, 해당 탭에 저장하지 않은 변경 내용이 있습니다.

다시 불러오시겠습니까?

  예 = 디스크에서 다시 불러오기(변경 내용 손실)
  아니요 = 현재 버전 유지</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The file &quot;%1&quot; has been modified by another program.

Do you want to reload it?

  Yes = Reload from disk (lose your changes)
  No = Keep your version</source>
        <translation>&quot;%1&quot; 파일이 다른 프로그램에 의해 수정되었습니다.

다시 불러오시겠습니까?

  예 = 디스크에서 다시 불러오기(변경 내용 손실)
  아니요 = 현재 버전 유지</translation>
    </message>
    <message>
        <location line="+167"/>
        <source>Clear Recent Files</source>
        <translation>최근 파일 목록 지우기</translation>
    </message>
    <message>
        <location line="+76"/>
        <location line="+435"/>
        <source>Open file(s)</source>
        <translation>파일 열기</translation>
    </message>
    <message>
        <location line="-431"/>
        <location line="+435"/>
        <source>Open folder</source>
        <translation>폴더 열기</translation>
    </message>
    <message>
        <location line="-424"/>
        <location line="+435"/>
        <source>Workspace: %1</source>
        <translation>작업 영역: %1</translation>
    </message>
    <message>
        <location line="-432"/>
        <location line="+435"/>
        <source>Workspace set to %1 — enable Coding mode in the AI dock (%2) to browse it.</source>
        <translation>작업 영역을 %1(으)로 설정했습니다 — 찾아보려면 AI 도크(%2)에서 코딩 모드를 켜세요.</translation>
    </message>
    <message>
        <location line="-364"/>
        <source>Tab %1: %2</source>
        <extracomment>Compare picker entry: %1 = tab number, %2 = tab or file name.</extracomment>
        <translation>탭 %1: %2</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab %1: %2 ● untitled</source>
        <translation>탭 %1: %2 ● 제목 없음</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Tab %1: %2 ● unsaved</source>
        <translation>탭 %1: %2 ● 저장되지 않음</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Open at least 1 file first.</source>
        <translation>먼저 파일을 1개 이상 여세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Browse file from disk...</source>
        <translation>디스크에서 파일 찾아보기...</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 — Select LEFT file</source>
        <translation>%1 — 왼쪽 파일 선택</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Left side:</source>
        <translation>왼쪽:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 — Select RIGHT file</source>
        <translation>%1 — 오른쪽 파일 선택</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Right side:</source>
        <translation>오른쪽:</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Select LEFT file</source>
        <translation>왼쪽 파일 선택</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Select RIGHT file</source>
        <translation>오른쪽 파일 선택</translation>
    </message>
    <message>
        <location line="+286"/>
        <source>Welcome</source>
        <translation>시작 화면</translation>
    </message>
    <message>
        <location line="+132"/>
        <location line="+50"/>
        <location line="+28"/>
        <location line="+15"/>
        <location line="+18"/>
        <source>Check for Updates</source>
        <translation>업데이트 확인</translation>
    </message>
    <message>
        <location line="-107"/>
        <source>&lt;b&gt;Secure connection unavailable on this system.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra can&apos;t reach GitHub over HTTPS because the OpenSSL runtime isn&apos;t present. Open the release page in your browser to download the latest version manually.</source>
        <translation>&lt;b&gt;이 시스템에서는 보안 연결을 사용할 수 없습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;OpenSSL 런타임이 없어 Notepatra가 HTTPS로 GitHub에 연결할 수 없습니다. 브라우저에서 릴리스 페이지를 열어 최신 버전을 직접 다운로드하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+54"/>
        <source>Open Releases Page</source>
        <translation>릴리스 페이지 열기</translation>
    </message>
    <message>
        <location line="-53"/>
        <location line="+54"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="-9"/>
        <source>&lt;b&gt;Could not reach GitHub.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Reason: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</source>
        <extracomment>%1 = the network error, %2 = a one-sentence hint.</extracomment>
        <translation>&lt;b&gt;GitHub에 연결할 수 없습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;원인: &lt;code&gt;%1&lt;/code&gt;&lt;br&gt;&lt;br&gt;%2</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This looks like a TLS/SSL problem — the OpenSSL runtime may be missing. Open the Releases page in your browser to download manually.</source>
        <translation>TLS/SSL 문제로 보입니다 — OpenSSL 런타임이 없을 수 있습니다. 브라우저에서 릴리스 페이지를 열어 직접 다운로드하세요.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Check your internet connection and try again.</source>
        <translation>인터넷 연결을 확인하고 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>GitHub returned an unexpected response. Try again later.</source>
        <translation>GitHub에서 예기치 않은 응답을 반환했습니다. 나중에 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>GitHub returned a response with no release tag.</source>
        <translation>GitHub에서 릴리스 태그가 없는 응답을 반환했습니다.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>You&apos;re on the latest version.

Notepatra v%1</source>
        <translation>최신 버전을 사용하고 있습니다.

Notepatra v%1</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;A new version of Notepatra is available.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Installed: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;Latest:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;Click &lt;b&gt;Download&lt;/b&gt; to open the release page in your browser.</source>
        <translation>&lt;b&gt;Notepatra의 새 버전을 사용할 수 있습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;설치됨: &lt;code&gt;v%1&lt;/code&gt;&lt;br&gt;최신:&amp;nbsp;&amp;nbsp;&amp;nbsp;&amp;nbsp; &lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;브라우저에서 릴리스 페이지를 열려면 &lt;b&gt;다운로드&lt;/b&gt;를 클릭하세요.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Update Available</source>
        <translation>업데이트 사용 가능</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Download</source>
        <translation>다운로드</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Release Notes</source>
        <translation>릴리스 노트</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Later</source>
        <translation>나중에</translation>
    </message>
    <message>
        <location line="-4182"/>
        <source>Word wrap stays off for files over %1 MB: wrapping them would make the editor freeze.</source>
        <translation>%1 MB를 넘는 파일에서는 자동 줄 바꿈이 꺼진 상태로 유지됩니다. 줄 바꿈을 하면 편집기가 멈춥니다.</translation>
    </message>
    <message>
        <location line="+2713"/>
        <source>The unsaved text of tab &quot;%1&quot; could not be restored: its recovery file is missing.</source>
        <translation>탭 &quot;%1&quot;의 저장되지 않은 텍스트를 복원하지 못했습니다. 복구 파일이 없습니다.</translation>
    </message>
    <message>
        <location filename="../src/mainwindow_gittool.cpp" line="-37"/>
        <source>Resolve conflicts - %1</source>
        <translation>충돌 해결 - %1</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>All conflicts resolved. Save the file, then press Mark resolved in Tahni.</source>
        <translation>모든 충돌을 해결했습니다. 파일을 저장한 다음 Tahni에서 [해결됨으로 표시]를 누르세요.</translation>
    </message>
</context>
<context>
    <name>McpBridge</name>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+560"/>
        <source>The text is %1 characters long; the preview leaves out %2 characters in the middle.</source>
        <translation>텍스트 길이가 %1자입니다. 미리 보기에서는 가운데 %2자를 생략합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>
[... %1 characters not shown ...]
</source>
        <translation>
[... %1자 생략 ...]
</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>The text is %1 lines (%2 characters) long; the preview leaves out %3 lines in the middle.</source>
        <translation>텍스트가 %1줄(%2자)입니다. 미리 보기에서는 가운데 %3줄을 생략합니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>
[... %1 lines not shown ...]
</source>
        <translation>
[... %1줄 생략 ...]
</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>... and %1 more</source>
        <translation>... 외 %1개</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>[code points: %1]</source>
        <extracomment>Approval card: %1 lists the branch name&apos;s characters as U+XXXX code points.</extracomment>
        <translation>[코드 포인트: %1]</translation>
    </message>
    <message>
        <location line="+1757"/>
        <source>insert %1 chars into &apos;%2&apos; at line %3, col %4</source>
        <translation>&apos;%2&apos;의 %3줄 %4열에 %1자 삽입</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>insert %1 chars into &apos;%2&apos; at the cursor</source>
        <translation>&apos;%2&apos;의 커서 위치에 %1자 삽입</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty text)</source>
        <translation>(빈 텍스트)</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>replace the selection in &apos;%1&apos; with %2 chars</source>
        <translation>&apos;%1&apos;의 선택 영역을 %2자로 바꾸기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(delete the selection)</source>
        <translation>(선택 영역 삭제)</translation>
    </message>
    <message>
        <location line="+97"/>
        <source>replace every &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>&apos;%3&apos;에서 모든 &apos;%1&apos;을(를) &apos;%2&apos;(으)로 바꾸기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first &apos;%1&apos; with &apos;%2&apos; in &apos;%3&apos;</source>
        <translation>&apos;%3&apos;에서 첫 번째 &apos;%1&apos;을(를) &apos;%2&apos;(으)로 바꾸기</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1890"/>
        <source>Find:
</source>
        <extracomment>Card preview heading; the text to find follows on the next line.</extracomment>
        <translation>찾기:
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

바꿀 내용:
</translation>
    </message>
    <message>
        <location line="-1889"/>
        <source>(nothing: the match is deleted)</source>
        <translation>(없음: 일치 항목이 삭제됨)</translation>
    </message>
    <message>
        <location line="+106"/>
        <source>OVERWRITE — save &apos;%1&apos; to %2</source>
        <translation>덮어쓰기 — &apos;%1&apos;을(를) %2에 저장</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>save &apos;%1&apos; to %2</source>
        <translation>&apos;%1&apos;을(를) %2에 저장</translation>
    </message>
    <message>
        <location line="+329"/>
        <source>create note &apos;%1&apos; (%2 chars)</source>
        <translation>노트 &apos;%1&apos; 만들기(%2자)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(empty body)</source>
        <translation>(빈 본문)</translation>
    </message>
    <message>
        <location line="+41"/>
        <source>append %1 chars to &apos;%2&apos;</source>
        <translation>&apos;%2&apos;에 %1자 추가</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>set reminder on &apos;%1&apos; for %2</source>
        <translation>&apos;%1&apos;에 %2 미리 알림 설정</translation>
    </message>
    <message>
        <location line="+82"/>
        <location line="+377"/>
        <location line="+101"/>
        <location line="+1626"/>
        <source>OVERWRITE existing file: %1</source>
        <translation>기존 파일 덮어쓰기: %1</translation>
    </message>
    <message>
        <location line="-2101"/>
        <source>export &apos;%1&apos; as %2 to %3</source>
        <translation>&apos;%1&apos;을(를) %2 형식으로 %3에 내보내기</translation>
    </message>
    <message>
        <location line="+131"/>
        <source>REPLACE the diagram source of &apos;%1&apos; with %2 chars (the canvas re-renders)</source>
        <translation>&apos;%1&apos;의 다이어그램 소스를 %2자로 바꾸기(캔버스가 다시 렌더링됨)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>(empty source)</source>
        <translation>(빈 소스)</translation>
    </message>
    <message>
        <location line="+240"/>
        <source>export query results from &apos;%1&apos; to %2</source>
        <translation>&apos;%1&apos;의 쿼리 결과를 %2(으)로 내보내기</translation>
    </message>
    <message>
        <location line="+100"/>
        <source>export a chart as %1 to %2</source>
        <translation>차트를 %1 형식으로 %2에 내보내기</translation>
    </message>
    <message>
        <location line="+194"/>
        <source>close_tab: close &apos;%1&apos; and DISCARD its unsaved changes (they will be lost)</source>
        <translation>close_tab: &apos;%1&apos;을(를) 닫고 저장되지 않은 변경 내용을 버림(변경 내용이 손실됨)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>close_tab: close &apos;%1&apos;. This kind of tab cannot report whether it holds unsaved work; anything typed or running in it is lost</source>
        <translation>close_tab: &apos;%1&apos; 닫기. 이 종류의 탭은 저장되지 않은 작업이 있는지 알릴 수 없으므로, 입력했거나 실행 중인 내용이 모두 손실됩니다</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk</source>
        <translation type="vanished">save_all: 수정된 파일 %1개를 디스크에 저장</translation>
    </message>
    <message>
        <source>save_all: save %1 modified file(s) to disk (%2 untitled tab(s) skipped)</source>
        <translation type="vanished">save_all: 수정된 파일 %1개를 디스크에 저장(제목 없는 탭 %2개 건너뜀)</translation>
    </message>
    <message>
        <source>%1 in &apos;%2&apos;: %1 the last %3 edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %3 a count.</extracomment>
        <translation type="vanished">&apos;%2&apos;에서 %1: 마지막 편집 %3개를 %1</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the selection</source>
        <extracomment>%2 is a line operation name (kept in English).</extracomment>
        <translation>&apos;%1&apos;에서 transform_lines: 선택 영역에 %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>transform_lines in &apos;%1&apos;: %2 on the whole document</source>
        <translation>&apos;%1&apos;에서 transform_lines: 문서 전체에 %2</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the selection</source>
        <extracomment>%2 is a case mode name: upper, lower, proper, sentence or invert (kept in English).</extracomment>
        <translation>&apos;%1&apos;에서 convert_case: 선택 영역에 %2 case</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>convert_case in &apos;%1&apos;: %2 case on the whole document</source>
        <translation>&apos;%1&apos;에서 convert_case: 문서 전체에 %2 case</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>comment_lines in &apos;%1&apos;: %2 %3 comments on lines %4-%5</source>
        <extracomment>%2 is toggle, comment or uncomment; %3 is line or block (both kept in English).</extracomment>
        <translation>&apos;%1&apos;에서 comment_lines: %4-%5줄에 %2 %3 주석</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>line_edit in &apos;%1&apos;: %2 line %3</source>
        <extracomment>%2 is duplicate, delete, move_up or move_down (kept in English).</extracomment>
        <translation>&apos;%1&apos;에서 line_edit: %3줄 %2</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, converting every existing line ending</source>
        <extracomment>%2 is CRLF, LF or CR.</extracomment>
        <translation>&apos;%1&apos;에서 set_eol: 줄 끝 문자를 %2(으)로, 기존의 모든 줄 끝 문자 변환</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_eol in &apos;%1&apos;: line endings to %2, for new lines only</source>
        <translation>&apos;%1&apos;에서 set_eol: 줄 끝 문자를 %2(으)로, 새 줄에만 적용</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>set_encoding in &apos;%1&apos;: save as %2 from now on (the text is unchanged; the tab becomes modified)</source>
        <translation>&apos;%1&apos;에서 set_encoding: 지금부터 %2(으)로 저장(텍스트는 변경되지 않으며 탭이 수정됨 상태가 됨)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2 (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>&apos;%1&apos;에서 set_encoding: %2(으)로 디코딩하여 디스크에서 다시 불러오기(주의: 저장되지 않은 변경 내용이 손실됩니다)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set_encoding in &apos;%1&apos;: RELOAD from disk decoded as %2</source>
        <translation>&apos;%1&apos;에서 set_encoding: %2(으)로 디코딩하여 디스크에서 다시 불러오기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>reload_tab: reload &apos;%1&apos; from disk (UNSAVED CHANGES WILL BE LOST)</source>
        <translation>reload_tab: 디스크에서 &apos;%1&apos; 다시 불러오기(주의: 저장되지 않은 변경 내용이 손실됩니다)</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder (its unsaved changes are saved first)</source>
        <translation>rename_file: 같은 폴더에서 %1의 이름을 &apos;%2&apos;(으)로 바꾸기(저장되지 않은 변경 내용을 먼저 저장)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>rename_file: rename %1 to &apos;%2&apos; in the same folder</source>
        <translation>rename_file: 같은 폴더에서 %1의 이름을 &apos;%2&apos;(으)로 바꾸기</translation>
    </message>
    <message>
        <location line="+321"/>
        <source>regex</source>
        <extracomment>Search-mode flag on an approval card, listed with commas before &quot;match&quot;.</extracomment>
        <translation>정규식</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>literal</source>
        <translation>리터럴</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>case-sensitive</source>
        <translation>대/소문자 구분</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>case-insensitive</source>
        <translation>대/소문자 무시</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>whole word</source>
        <translation>단어 단위</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>replace every %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <extracomment>%1 is a comma-separated list of search flags (regex, case-sensitive, ...).</extracomment>
        <translation>&apos;%2&apos;와(과) 일치하는 모든 항목(%1)을 &apos;%3&apos;(으)로 바꾸기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>replace the first %1 match of &apos;%2&apos; with &apos;%3&apos;</source>
        <translation>&apos;%2&apos;와(과) 일치하는 첫 번째 항목(%1)을 &apos;%3&apos;(으)로 바꾸기</translation>
    </message>
    <message>
        <source>apply_edit in %1 open tab(s): %2 (%3 match(es) in total)</source>
        <translation type="vanished">열린 탭 %1개에서 apply_edit: %2 (총 %3개 일치)</translation>
    </message>
    <message>
        <source>apply_edit in &apos;%1&apos;: %2 (%3 match(es))</source>
        <translation type="vanished">&apos;%1&apos;에서 apply_edit: %2 (%3개 일치)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>(nothing: each match is deleted)</source>
        <translation>(없음: 각 일치 항목이 삭제됨)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>

Matches per tab:
</source>
        <translation>

탭별 일치 항목:
</translation>
    </message>
    <message>
        <location line="+203"/>
        <source>AI tool (MCP) requests: %1</source>
        <extracomment>Approval card heading; %1 describes the requested change.</extracomment>
        <translation>AI 도구(MCP) 요청: %1</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>Approve</source>
        <translation>승인</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Deny</source>
        <translation>거부</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>Auto-deny in %1:%2</source>
        <translation>%1:%2 후 자동 거부</translation>
    </message>
    <message>
        <source>git add in %1: stage %2 file(s)</source>
        <translation type="vanished">%1에서 git add: 파일 %2개 스테이징</translation>
    </message>
    <message>
        <source>git reset in %1: unstage %2 file(s) (the working copy is kept)</source>
        <translation type="vanished">%1에서 git reset: 파일 %2개 스테이징 취소(작업 사본은 유지됨)</translation>
    </message>
    <message>
        <source>git checkout -- in %1: discard the uncommitted changes in %2 file(s)</source>
        <translation type="vanished">%1에서 git checkout --: 파일 %2개의 커밋되지 않은 변경 내용 버리기</translation>
    </message>
    <message>
        <source>Data loss: the working-tree changes in these files are thrown away and cannot be recovered. Each file goes back to its staged (or last committed) content; staged changes are kept and untracked files are never touched.</source>
        <translation type="vanished">데이터 손실: 이 파일들의 작업 트리 변경 내용이 버려지며 복구할 수 없습니다. 각 파일은 스테이징된(또는 마지막으로 커밋된) 내용으로 돌아갑니다. 스테이징된 변경 내용은 유지되며 추적되지 않는 파일은 절대 건드리지 않습니다.</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge_git.cpp" line="+381"/>
        <source>Staged files on the credential deny-list: %1</source>
        <translation>자격 증명 차단 목록에 있는 스테이징된 파일: %1</translation>
    </message>
    <message>
        <source>git commit on branch &apos;%1&apos; in %2: %3 staged file(s); hooks run</source>
        <translation type="vanished">%2의 &apos;%1&apos; 브랜치에서 git commit: 스테이징된 파일 %3개, 후크 실행</translation>
    </message>
    <message numerus="yes">
        <location line="-77"/>
        <source>discard the uncommitted changes (staged and unstaged) in %n file(s) in %1</source>
        <translation>
            <numerusform>%1에서 파일 %n개의 커밋되지 않은 변경 내용(스테이징됨 및 스테이징 안 됨)을 버림</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>and delete %n untracked file(s)</source>
        <translation>
            <numerusform>그리고 추적되지 않는 파일 %n개 삭제</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Deleted:</source>
        <translation>삭제 대상:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Data loss risk: the uncommitted changes in these files are thrown away (staged ones too). A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>데이터 손실 위험: 이 파일들의 커밋되지 않은 변경 내용(스테이징된 것 포함)이 버려집니다. 안전 사본이 보관되므로 Tahni의 [실행 취소](또는 git_undo)로 되살릴 수 있습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>git commit --amend on branch &apos;%1&apos; in %2: replace the last commit (%n staged file(s) added); hooks run</source>
        <translation>
            <numerusform>%2의 &apos;%1&apos; 브랜치에서 git commit --amend: 마지막 커밋을 대체합니다(스테이징된 파일 %n개 추가). 후크가 실행됩니다</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Message:
%1

Staged files:
%2</source>
        <translation>메시지:
%1

스테이징된 파일:
%2</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3 and switch to it</source>
        <translation>%3에서 &apos;%2&apos;의 현재 커밋에 &apos;%1&apos; 브랜치를 만들고 전환</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create branch &apos;%1&apos; at the current commit of &apos;%2&apos; in %3</source>
        <translation>%3에서 &apos;%2&apos;의 현재 커밋에 &apos;%1&apos; 브랜치 만들기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3 and switch to it</source>
        <translation>%3에서 &apos;%2&apos; 위치에 &apos;%1&apos; 브랜치를 만들고 전환</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create branch &apos;%1&apos; at &apos;%2&apos; in %3</source>
        <translation>%3에서 &apos;%2&apos; 위치에 &apos;%1&apos; 브랜치 만들기</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos; (git refuses if it would overwrite local changes; open files reload from disk)</source>
        <translation>%1에서 브랜치 전환: &apos;%2&apos; -&gt; &apos;%3&apos; (로컬 변경 내용을 덮어쓰게 되면 git이 거부함, 열린 파일은 디스크에서 다시 불러옴)</translation>
    </message>
    <message numerus="yes">
        <location line="+79"/>
        <source>git stash push in %1: set aside the changes in %n tracked file(s) (untracked files stay)</source>
        <translation>
            <numerusform>%1에서 git stash push: 추적 중인 파일 %n개의 변경 내용을 잠시 치워 둠(추적되지 않는 파일은 그대로)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+33"/>
        <source>git stash drop in %1: delete stash@{%2} (&apos;%3&apos;)</source>
        <translation>%1에서 git stash drop: stash@{%2}(&apos;%3&apos;) 삭제</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>A copy is kept, so Undo in Tahni (or git_undo) can bring the stash back.</source>
        <translation>사본이 보관되므로 Tahni의 [실행 취소](또는 git_undo)로 스태시를 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>%2에서 git stash %1: stash@{%3}(&apos;%4&apos;)을(를) 다시 적용하고 깔끔하게 적용되면 삭제</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply stash@{%3} (&apos;%4&apos;) and keep it</source>
        <translation>%2에서 git stash %1: stash@{%3}(&apos;%4&apos;)을(를) 다시 적용하고 유지</translation>
    </message>
    <message numerus="yes">
        <location line="+39"/>
        <source>git fetch --all --prune in %1: download what is new from %n remote(s) (network; your files and branches do not change)</source>
        <translation>
            <numerusform>%1에서 git fetch --all --prune: 원격 %n개에서 새 내용을 내려받음(네트워크 사용, 파일과 브랜치는 바뀌지 않음)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+372"/>
        <source>undo in %1: %2</source>
        <translation>%1에서 실행 취소: %2</translation>
    </message>
    <message numerus="yes">
        <location line="+390"/>
        <source>rewrite history of &apos;%1&apos; in %2: the newest %n commit(s) become %3</source>
        <translation>
            <numerusform>%2에서 &apos;%1&apos;의 기록 다시 쓰기: 최신 커밋 %n개가 %3이(가) 됩니다</numerusform>
        </translation>
    </message>
    <message>
        <source>Commit ids change. A backup is kept, so Undo in the Git tool (or git_undo) puts the history back.</source>
        <translation type="vanished">커밋 ID가 바뀝니다. 백업이 보관되므로 Git 도구의 [실행 취소](또는 git_undo)로 기록을 되돌릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commit ids change. A backup is kept, so Undo in Tahni (or git_undo) puts the history back.</source>
        <translation>커밋 ID가 바뀝니다. 백업이 보관되므로 Tahni의 [실행 취소](또는 git_undo)로 기록을 되돌릴 수 있습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>%n of these commits are already on the server.</source>
        <translation>
            <numerusform>이 커밋 중 %n개는 이미 서버에 있습니다.</numerusform>
        </translation>
    </message>
    <message>
        <location line="+36"/>
        <source>git merge --no-ff &apos;%1&apos; into &apos;%2&apos; in %3 (always makes a merge commit; stops on conflicts)</source>
        <translation>%3에서 git merge --no-ff: &apos;%1&apos;을(를) &apos;%2&apos;(으)로 병합(항상 병합 커밋을 만듦, 충돌 시 중지)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git merge &apos;%1&apos; into &apos;%2&apos; in %3 (stops on conflicts)</source>
        <translation>%3에서 git merge: &apos;%1&apos;을(를) &apos;%2&apos;(으)로 병합(충돌 시 중지)</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>git revert %1 in %2: add a new commit on &apos;%3&apos; that undoes it (stops on conflicts)</source>
        <translation>%2에서 git revert %1: &apos;%3&apos;에 이를 취소하는 새 커밋 추가(충돌 시 중지)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git cherry-pick %1 in %2: copy it onto &apos;%3&apos; as a new commit (stops on conflicts)</source>
        <translation>%2에서 git cherry-pick %1: 새 커밋으로 &apos;%3&apos;에 복사(충돌 시 중지)</translation>
    </message>
    <message numerus="yes">
        <location line="+70"/>
        <source>mark %n file(s) as resolved in %1 (git add)</source>
        <translation>
            <numerusform>%1에서 파일 %n개를 해결됨으로 표시(git add)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+16"/>
        <source>resolve %n conflicted file(s) in %1 by keeping our side (the current branch)</source>
        <translation>
            <numerusform>%1에서 충돌한 파일 %n개를 우리 쪽(현재 브랜치)을 유지하여 해결</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+3"/>
        <source>resolve %n conflicted file(s) in %1 by keeping their side (the incoming change)</source>
        <translation>
            <numerusform>%1에서 충돌한 파일 %n개를 상대 쪽(들어오는 변경)을 유지하여 해결</numerusform>
        </translation>
    </message>
    <message>
        <location line="+4"/>
        <source>The other side&apos;s changes in these files are dropped. Undo in Tahni (or git_undo) brings them back.</source>
        <translation>이 파일들에서 다른 쪽의 변경 내용은 버려집니다. Tahni의 [실행 취소](또는 git_undo)로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>continue the %1 in progress in %2</source>
        <translation>%2에서 진행 중인 %1 계속</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>abort the %1 in progress in %2 and go back to how things were before it started</source>
        <translation>%2에서 진행 중인 %1을(를) 중단하고 시작 전 상태로 되돌림</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Changes made while resolving are thrown away. A safety copy of your files is kept.</source>
        <translation>해결하는 동안 만든 변경 내용은 버려집니다. 파일의 안전 사본은 보관됩니다.</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>create tag &apos;%1&apos; at %2 in %3</source>
        <translation>%3에서 %2에 태그 &apos;%1&apos; 만들기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>create annotated tag &apos;%1&apos; at %2 in %3</source>
        <translation>%3에서 %2에 주석 태그 &apos;%1&apos; 만들기</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>delete tag &apos;%1&apos; in %2 (only here, not on the server)</source>
        <translation>%2에서 태그 &apos;%1&apos; 삭제(여기에서만, 서버에서는 삭제 안 함)</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>git push %1 tag &apos;%2&apos; from %3 (network)</source>
        <translation>%3에서 git push %1(으)로 태그 &apos;%2&apos; 푸시(네트워크 사용)</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>check that %1 answers (git ls-remote; network; nothing changes)</source>
        <translation>%1이(가) 응답하는지 확인(git ls-remote, 네트워크 사용, 아무것도 바뀌지 않음)</translation>
    </message>
    <message>
        <location line="+39"/>
        <source>git remote add &apos;%1&apos; %2 in %3</source>
        <translation>%3에서 git remote add &apos;%1&apos; %2</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>point remote &apos;%1&apos; at %2 in %3</source>
        <translation>%3에서 원격 &apos;%1&apos;이(가) %2을(를) 가리키게 함</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>rename remote &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>%3에서 원격 &apos;%1&apos;의 이름을 &apos;%2&apos;(으)로 바꿈</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>remove remote &apos;%1&apos; from %2</source>
        <translation>%2에서 원격 &apos;%1&apos; 제거</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Its remote-tracking branches go too. Undo in Tahni (or git_undo) adds it back.</source>
        <translation>해당 원격 추적 브랜치도 함께 제거됩니다. Tahni의 [실행 취소](또는 git_undo)로 다시 추가할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+82"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3 and switch to it</source>
        <translation>%3에서 &apos;%2&apos;을(를) 추적하는 로컬 브랜치 &apos;%1&apos;을(를) 만들고 전환</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>create local branch &apos;%1&apos; tracking &apos;%2&apos; in %3</source>
        <translation>%3에서 &apos;%2&apos;을(를) 추적하는 로컬 브랜치 &apos;%1&apos; 만들기</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>git push -u %1 %2 in %3: publish &apos;%2&apos; and link it (network; never forced)</source>
        <translation>%3에서 git push -u %1 %2: &apos;%2&apos;을(를) 게시하고 연결(네트워크 사용, 강제 푸시 안 함)</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>delete branch &apos;%1&apos; on the server &apos;%2&apos; (from %3; network)</source>
        <translation>서버 &apos;%2&apos;의 &apos;%1&apos; 브랜치 삭제(%3에서, 네트워크 사용)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Notepatra has no copy of this branch, so it cannot be restored afterwards.</source>
        <translation>Notepatra에 이 브랜치의 사본이 없으므로 나중에 복원할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>It goes for everyone using the server. Undo in Tahni (or git_undo) can upload it again.</source>
        <translation>서버를 사용하는 모든 사람에게서 사라집니다. Tahni의 [실행 취소](또는 git_undo)로 다시 업로드할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+65"/>
        <source>rename branch &apos;%1&apos; to &apos;%2&apos; in %3</source>
        <translation>%3에서 &apos;%1&apos; 브랜치 이름을 &apos;%2&apos;(으)로 바꿈</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>delete branch &apos;%1&apos; in %2, even if it has commits no other branch has (it was at %3)</source>
        <translation>%2에서 &apos;%1&apos; 브랜치 삭제(다른 브랜치에 없는 커밋이 있어도 삭제, %3에 있었음)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>delete branch &apos;%1&apos; in %2 (it was at %3)</source>
        <translation>%2에서 &apos;%1&apos; 브랜치 삭제(%3에 있었음)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Its last commit is kept, so Undo in Tahni (or git_undo) can bring the branch back.</source>
        <translation>마지막 커밋이 보관되므로 Tahni의 [실행 취소](또는 git_undo)로 브랜치를 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>link branch &apos;%1&apos; to &apos;%2&apos; in %3 (pull and push use it)</source>
        <translation>%3에서 &apos;%1&apos; 브랜치를 &apos;%2&apos;에 연결(풀과 푸시에서 사용)</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git reset --%1 in %2: move &apos;%3&apos; to %4</source>
        <translation>%2에서 git reset --%1: &apos;%3&apos;을(를) %4(으)로 이동</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Commits that leave the branch:</source>
        <translation>브랜치에서 빠지는 커밋:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Uncommitted changes thrown away:</source>
        <translation>버려지는 커밋되지 않은 변경 내용:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss risk: uncommitted changes in tracked files are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>데이터 손실 위험: 추적 중인 파일의 커밋되지 않은 변경 내용이 버려집니다. 안전 사본이 보관되므로 Tahni의 [실행 취소](또는 git_undo)로 되살릴 수 있습니다.</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>set your git name and email for every repository (global) to %1 &lt;%2&gt;</source>
        <translation>모든 저장소(전역)의 git 이름과 이메일을 %1 &lt;%2&gt;(으)로 설정</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>set your git name and email for %3 to %1 &lt;%2&gt;</source>
        <translation>%3의 git 이름과 이메일을 %1 &lt;%2&gt;(으)로 설정</translation>
    </message>
    <message>
        <location line="+94"/>
        <source>git clone %1 into %2 (network)</source>
        <translation>git clone: %1을(를) %2에 복제(네트워크 사용)</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>git init in %1: start keeping versions of this folder</source>
        <translation>%1에서 git init: 이 폴더의 버전 보관 시작</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included</source>
        <translation type="vanished">%1에서 git stash push -u: 파일 %2개의 변경 내용을 따로 보관(추적되지 않는 파일 포함)</translation>
    </message>
    <message>
        <source>git stash push -u in %1: set aside the changes in %2 file(s), untracked ones included (&apos;%3&apos;)</source>
        <extracomment>%3 is the stash message the client supplied.</extracomment>
        <translation type="vanished">%1에서 git stash push -u: 파일 %2개의 변경 내용을 따로 보관(추적되지 않는 파일 포함) (&apos;%3&apos;)</translation>
    </message>
    <message>
        <location line="-1846"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and drop it if it applies cleanly</source>
        <extracomment>%1 is the git stash action, pop or apply (kept in English).</extracomment>
        <translation>%2에서 git stash %1: 최근 스태시(stash@{0})를 다시 적용하고 충돌 없이 적용되면 삭제</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>git stash %1 in %2: re-apply the latest stash (stash@{0}) and keep it</source>
        <translation>%2에서 git stash %1: 최근 스태시(stash@{0})를 다시 적용하고 유지</translation>
    </message>
    <message>
        <location line="-37"/>
        <location line="+1160"/>
        <source>Message:
</source>
        <translation>메시지:
</translation>
    </message>
    <message>
        <source>git fetch from remote &apos;%1&apos; in %2 (network)</source>
        <translation type="vanished">%2에서 원격 &apos;%1&apos;로부터 git fetch (네트워크)</translation>
    </message>
    <message>
        <location line="-1005"/>
        <source>git pull --ff-only: fast-forward &apos;%1&apos; to &apos;%2&apos; in %3 (network; refused if the branches diverged)</source>
        <translation>git pull --ff-only: %3에서 &apos;%1&apos;을(를) &apos;%2&apos;(으)로 빨리 감기 (네트워크, 브랜치가 갈라졌으면 거부됨)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git pull: merge &apos;%2&apos; into &apos;%1&apos; in %3 (network; may create a merge commit or stop on conflicts)</source>
        <translation>git pull: %3에서 &apos;%2&apos;을(를) &apos;%1&apos;(으)로 병합(네트워크 사용, 병합 커밋이 만들어지거나 충돌 시 중지될 수 있음)</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>git push -u: send &apos;%1&apos; to &apos;%2&apos; in %3 and link them (network; never forced)</source>
        <translation>git push -u: %3에서 &apos;%1&apos;을(를) &apos;%2&apos;(으)로 보내고 연결(네트워크 사용, 강제 푸시 안 함)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>git push: send &apos;%1&apos; to &apos;%2&apos; in %3 (network; never forced)</source>
        <translation>git push: %3에서 &apos;%1&apos;을(를) &apos;%2&apos;(으)로 보내기 (네트워크, 강제 푸시 안 함)</translation>
    </message>
    <message>
        <location filename="../src/mcp_bridge.cpp" line="+243"/>
        <source>stage hunk %1 of %2 (%3) into the git index</source>
        <translation>%2의 헝크 %1(%3)을(를) git 인덱스에 스테이징</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>revert hunk %1 of %2 (%3) in the working copy</source>
        <translation>작업 사본에서 %2의 헝크 %1(%3) 되돌리기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Data loss: the lines this hunk added or changed are removed from the file and cannot be recovered.</source>
        <translation>데이터 손실: 이 헝크가 추가하거나 변경한 줄이 파일에서 제거되며 복구할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+60"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking both sides (ours, then theirs), then save the file</source>
        <translation>%2의 충돌 %1(%3-%4줄)을 양쪽 모두(ours, 그다음 theirs) 사용하여 해결한 후 파일 저장</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>resolve conflict %1 in %2 (lines %3-%4) taking %5, then save the file</source>
        <extracomment>%5 is ours or theirs (kept in English).</extracomment>
        <translation>%2의 충돌 %1(%3-%4줄)을 %5 사용하여 해결한 후 파일 저장</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>(the region becomes empty)</source>
        <translation>(영역이 비게 됨)</translation>
    </message>
    <message>
        <location line="+74"/>
        <source>unknown</source>
        <extracomment>Shown on an approval card when a reminder&apos;s due time is unknown.</extracomment>
        <translation>알 수 없음</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>delete the reminder on note &apos;%1&apos; (due %2)</source>
        <translation>노트 &apos;%1&apos;의 미리 알림 삭제(기한 %2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>dismiss the reminder on note &apos;%1&apos; (due %2); it will not fire again</source>
        <translation>노트 &apos;%1&apos;의 미리 알림 해제(기한 %2). 다시 울리지 않음</translation>
    </message>
    <message>
        <source>snooze the reminder on note &apos;%1&apos; for %2 minute(s), until %3</source>
        <translation type="vanished">노트 &apos;%1&apos;의 미리 알림을 %2분 동안 다시 알림(%3까지)</translation>
    </message>
    <message numerus="yes">
        <location line="-1244"/>
        <source>save_all: save %n modified file(s) to disk</source>
        <translation>
            <numerusform>save_all: 수정된 파일 %n개를 디스크에 저장</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>save_all: save %1 to disk (%2 skipped)</source>
        <extracomment>%1 = &quot;N modified file(s)&quot;, %2 = &quot;N untitled tab(s)&quot;.</extracomment>
        <translation>save_all: %1을(를) 디스크에 저장(%2 건너뜀)</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n modified file(s)</source>
        <translation>
            <numerusform>수정된 파일 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n untitled tab(s)</source>
        <translation>
            <numerusform>제목 없는 탭 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+47"/>
        <source>%1 in &apos;%2&apos;: %1 the last %n edit(s)</source>
        <extracomment>%1 is the verb name undo or redo (kept in English), %2 the tab, %n the number of edits.</extracomment>
        <translation>
            <numerusform>&apos;%2&apos;에서 %1: 마지막 편집 %n개를 %1</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>apply_edit in %1 open tab(s): %2 (%n match(es) in total)</source>
        <extracomment>%1 = number of open tabs, %2 = the edit; %n = matches in total.</extracomment>
        <translation type="vanished">
            <numerusform>열린 탭 %1개에서 apply_edit: %2 (총 %n개 일치)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+467"/>
        <source>apply_edit in %1: %2 (%n match(es) in total)</source>
        <extracomment>%1 = &quot;N open tab(s)&quot;, %2 = the edit; %n = matches in total.</extracomment>
        <translation>
            <numerusform>%1에서 apply_edit: %2 (총 %n개 일치)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n open tab(s)</source>
        <translation>
            <numerusform>열린 탭 %n개</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+4"/>
        <source>apply_edit in &apos;%1&apos;: %2 (%n match(es))</source>
        <translation>
            <numerusform>&apos;%1&apos;에서 apply_edit: %2 (%n개 일치)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge_git.cpp" line="-676"/>
        <source>git add in %1: stage %n file(s)</source>
        <translation>
            <numerusform>%1에서 git add: 파일 %n개 스테이징</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+34"/>
        <source>git reset in %1: unstage %n file(s) (the working copy is kept)</source>
        <translation>
            <numerusform>%1에서 git reset: 파일 %n개 스테이징 취소(작업 사본은 유지됨)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>git checkout -- in %1: discard the uncommitted changes in %n file(s)</source>
        <translation type="vanished">
            <numerusform>%1에서 git checkout --: 파일 %n개의 커밋되지 않은 변경 내용 버리기</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+163"/>
        <source>git commit on branch &apos;%1&apos; in %2: %n staged file(s); hooks run</source>
        <translation>
            <numerusform>%2의 &apos;%1&apos; 브랜치에서 git commit: 스테이징된 파일 %n개, 후크 실행</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+149"/>
        <source>switch branch in %1: &apos;%2&apos; -&gt; &apos;%3&apos;, throwing away the uncommitted changes in %n file(s) (open files reload from disk)</source>
        <translation>
            <numerusform>%1에서 브랜치 전환: &apos;%2&apos; -&gt; &apos;%3&apos;, 파일 %n개의 커밋되지 않은 변경 내용을 버림(열린 파일은 디스크에서 다시 불러옴)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Data loss risk: uncommitted changes are thrown away. A safety copy is kept, so Undo in Tahni (or git_undo) can bring them back.</source>
        <translation>데이터 손실 위험: 커밋되지 않은 변경 내용이 버려집니다. 안전 사본이 보관되므로 Tahni의 [실행 취소](또는 git_undo)로 되살릴 수 있습니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+57"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included</source>
        <translation>
            <numerusform>%1에서 git stash push -u: 파일 %n개의 변경 내용을 따로 보관(추적되지 않는 파일 포함)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+5"/>
        <source>git stash push -u in %1: set aside the changes in %n file(s), untracked ones included (&apos;%2&apos;)</source>
        <translation>
            <numerusform>%1에서 git stash push -u: 파일 %n개의 변경 내용을 따로 보관(추적되지 않는 파일 포함) (&apos;%2&apos;)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mcp_bridge.cpp" line="+725"/>
        <source>snooze the reminder on note &apos;%1&apos; for %n minute(s), until %2</source>
        <translation>
            <numerusform>노트 &apos;%1&apos;의 미리 알림을 %n분 동안 다시 알림(%2까지)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+47"/>
        <source>rename note &apos;%1&apos; to &apos;%2&apos; (the file is renamed to match)</source>
        <translation>노트 &apos;%1&apos;의 이름을 &apos;%2&apos;(으)로 바꾸기(파일 이름도 함께 바뀜)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>move note &apos;%1&apos; to the Noter Trash (restore_note brings it back)</source>
        <translation>노트 &apos;%1&apos;을(를) Noter 휴지통으로 이동(restore_note로 되돌릴 수 있음)</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>restore note &apos;%1&apos; from the Noter Trash to the Inbox</source>
        <translation>노트 &apos;%1&apos;을(를) Noter 휴지통에서 Inbox 폴더로 복원</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This cannot be undone: the note and its backup copies are deleted from disk.</source>
        <translation>되돌릴 수 없습니다: 노트와 백업 사본이 디스크에서 삭제됩니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>permanently delete note &apos;%1&apos; from the Noter Trash</source>
        <translation>Noter 휴지통에서 노트 &apos;%1&apos;을(를) 영구 삭제</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>export note &apos;%1&apos; as %2 to %3 (images go to a .assets folder next to it)</source>
        <translation>노트 &apos;%1&apos;을(를) %2 형식으로 %3에 내보내기(이미지는 옆의 .assets 폴더에 저장)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>export note &apos;%1&apos; as %2 to %3</source>
        <translation>노트 &apos;%1&apos;을(를) %2 형식으로 %3에 내보내기</translation>
    </message>
    <message>
        <location line="+243"/>
        <source>change preference %1: %2 -&gt; %3 (applied to every open editor and saved)</source>
        <extracomment>%1 is a preference key (kept in English); %2 and %3 the old and new values.</extracomment>
        <translation>환경 설정 %1 변경: %2 -&gt; %3 (열린 모든 편집기에 적용되고 저장됨)</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>set the workspace folder to %1 (was: %2). Read tools such as search_project and the git tools then see the files under it.</source>
        <translation>작업 영역 폴더를 %1(으)로 설정(이전: %2). 그러면 search_project 같은 읽기 도구와 git 도구가 그 아래의 파일을 볼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>none</source>
        <comment>no previous workspace folder</comment>
        <translation>없음</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>driver %1, database %2</source>
        <extracomment>Approval card: a saved database connection. %1 is a Qt SQL driver name.</extracomment>
        <translation>드라이버 %1, 데이터베이스 %2</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>driver %1, database %2, host %3</source>
        <extracomment>Approval card: a saved database connection. %3 is host or host:port.</extracomment>
        <translation>드라이버 %1, 데이터베이스 %2, 호스트 %3</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>This changes data in the database. Notepatra cannot undo it.</source>
        <translation>데이터베이스의 데이터를 변경합니다. Notepatra는 이를 되돌릴 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>run SQL on connection &apos;%1&apos; (%2): 1 statement</source>
        <translation>연결 &apos;%1&apos;(%2)에서 SQL 실행: 문 1개</translation>
    </message>
    <message>
        <location line="+48"/>
        <source>delete the saved database connection &apos;%1&apos; (%2). The database itself is not touched.</source>
        <translation>저장된 데이터베이스 연결 &apos;%1&apos;(%2) 삭제. 데이터베이스 자체는 변경되지 않습니다.</translation>
    </message>
    <message>
        <location line="+110"/>
        <source>The saved password and connection options are cleared because the server or account changes; the user re-enters them in Manage Connections.</source>
        <translation>서버 또는 계정이 바뀌므로 저장된 비밀번호와 연결 옵션이 지워집니다. 사용자가 연결 관리에서 다시 입력합니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>add the database connection &apos;%1&apos; (no password is stored; the user enters it in Manage Connections)</source>
        <translation>데이터베이스 연결 &apos;%1&apos; 추가(비밀번호는 저장되지 않으며 사용자가 연결 관리에서 입력함)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>update the database connection &apos;%1&apos;</source>
        <translation>데이터베이스 연결 &apos;%1&apos; 업데이트</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+4"/>
        <source>loopback: this machine</source>
        <translation>루프백: 이 컴퓨터</translation>
    </message>
    <message>
        <location line="-1"/>
        <source>resolved by DNS when sent</source>
        <translation>보낼 때 DNS로 확인됨</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>link-local network address</source>
        <translation>링크 로컬 네트워크 주소</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>private network address</source>
        <translation>사설 네트워크 주소</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>public address</source>
        <translation>공인 주소</translation>
    </message>
    <message>
        <location line="+150"/>
        <source>send HTTP %1 to %2://%3%4%5</source>
        <extracomment>%1 is the HTTP method; %2://%3%4%5 together form the URL (scheme, host, :port, path).</extracomment>
        <translation>%2://%3%4%5(으)로 HTTP %1 보내기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Host: %1 (%2)</source>
        <extracomment>%2 says what kind of address the host is (loopback, private network, ...).</extracomment>
        <translation>호스트: %1 (%2)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Query string: %1 characters (not shown)</source>
        <translation>쿼리 문자열: %1자(표시 안 함)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Headers: %1</source>
        <translation>헤더: %1</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>none</source>
        <comment>no HTTP headers</comment>
        <translation>없음</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Body: %1 bytes</source>
        <translation>본문: %1바이트</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Variables from: the .http file only (no environment)</source>
        <translation>변수 출처: .http 파일만(환경 없음)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Variables from: environment &apos;%1&apos; and the .http file</source>
        <translation>변수 출처: 환경 &apos;%1&apos; 및 .http 파일</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Exactly this request is sent: variables were resolved for this card and are not resolved again. Redirects are not followed; 30 s timeout. The REST Client tab shows the response; its own request fields are left as they are.</source>
        <translation>정확히 이 요청이 전송됩니다: 변수는 이 카드를 위해 이미 치환되었으며 다시 치환되지 않습니다. 리디렉션을 따라가지 않으며 시간 제한은 30초입니다. REST 클라이언트 탭에 응답이 표시되며, 탭의 요청 필드는 그대로 유지됩니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>History keeps the request as written ({{variables}} unexpanded) with secrets as &lt;redacted&gt;: secret headers (Authorization, Cookie, any *key* header), URL user-info and token-like query values, and secret-named fields of a JSON or form body; any other body is kept only if it is under 4 KB of text.</source>
        <translation>기록에는 요청이 작성된 그대로({{variables}} 미확장) 저장되며 비밀 정보는 &lt;redacted&gt;로 저장됩니다: 비밀 헤더(Authorization, Cookie, 이름에 key가 포함된 헤더), URL 사용자 정보와 토큰 같은 쿼리 값, JSON 또는 양식 본문의 비밀 이름 필드. 그 밖의 본문은 텍스트 4 KB 미만일 때만 유지됩니다.</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>clear the recent files list (%1 entries; the files themselves are not touched)</source>
        <translation>최근 파일 목록 지우기(항목 %1개, 파일 자체는 변경되지 않음)</translation>
    </message>
</context>
<context>
    <name>MergeHelperWidget</name>
    <message>
        <location filename="../src/merge_helper_widget.cpp" line="+122"/>
        <source>ours</source>
        <comment>git merge: our side of a conflict</comment>
        <translation>현재 쪽(ours)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>theirs</source>
        <comment>git merge: their side of a conflict</comment>
        <translation>상대 쪽(theirs)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Conflict %1/%2 — %3 ↔ %4 (line %5)</source>
        <translation>충돌 %1/%2 — %3 ↔ %4 (%5줄)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Take ours</source>
        <translation>현재 쪽(ours) 사용</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take theirs</source>
        <translation>상대 쪽(theirs) 사용</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Take both</source>
        <translation>양쪽 모두 사용</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Jump →</source>
        <translation>이동 →</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>▼ Conflict %1/%2  —  ours: %3   theirs: %4</source>
        <translation>▼ 충돌 %1/%2  —  현재 쪽: %3   상대 쪽: %4</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>incoming</source>
        <translation>들어오는 변경</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Merge helper — no editor attached.</source>
        <translation>병합 도우미 — 연결된 편집기가 없습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(unsaved buffer)</source>
        <translation>(저장되지 않은 버퍼)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✓ %1 — no remaining conflicts</source>
        <translation>✓ %1 — 남은 충돌 없음</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Resolve conflicts in %1 — %2 remaining</source>
        <translation>%1의 충돌 해결 — %2개 남음</translation>
    </message>
</context>
<context>
    <name>MermaidImport</name>
    <message>
        <location filename="../src/diagram/mermaid_import.cpp" line="+168"/>
        <source>Supported: Mermaid flowcharts, i.e. text that starts with &quot;flowchart&quot; or &quot;graph&quot; (TD, TB, BT, LR or RL).</source>
        <translation>지원 형식: Mermaid 순서도, 즉 &quot;flowchart&quot; 또는 &quot;graph&quot;(TD, TB, BT, LR 또는 RL)로 시작하는 텍스트입니다.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>there is no Mermaid text to import</source>
        <translation>가져올 Mermaid 텍스트가 없습니다</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Mermaid &quot;%1&quot; diagrams cannot be imported. %2</source>
        <extracomment>%1 = a Mermaid diagram type (sequenceDiagram, ...), %2 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>Mermaid &quot;%1&quot; 다이어그램은 가져올 수 없습니다. %2</translation>
    </message>
    <message>
        <location line="+148"/>
        <source>the Mermaid flowchart has no nodes or edges to import</source>
        <translation>Mermaid 순서도에 가져올 노드나 연결선이 없습니다</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>found no Mermaid flowchart nodes or edges to import. %1</source>
        <extracomment>%1 = the &quot;Supported: ...&quot; sentence.</extracomment>
        <translation>가져올 Mermaid 순서도 노드나 연결선을 찾지 못했습니다. %1</translation>
    </message>
</context>
<context>
    <name>NotebookRender</name>
    <message>
        <location filename="../src/notebook_render.cpp" line="+185"/>
        <source>invalid notebook JSON: %1</source>
        <translation>잘못된 노트북 JSON: %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>invalid notebook JSON: top level is not an object</source>
        <translation>잘못된 노트북 JSON: 최상위 수준이 개체가 아닙니다</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>unsupported nbformat %1 (only nbformat 4 is supported)</source>
        <translation>지원하지 않는 nbformat %1(nbformat 4만 지원됨)</translation>
    </message>
    <message>
        <location line="+83"/>
        <source>(empty notebook)</source>
        <translation>(빈 노트북)</translation>
    </message>
</context>
<context>
    <name>NotepatraFontPack::Installer</name>
    <message>
        <location filename="../src/fontpack.cpp" line="+229"/>
        <source>blocked by cloud-free policy — copy the font file into %1 manually</source>
        <translation>클라우드 없는 빌드 정책에 의해 차단됨 — 글꼴 파일을 %1에 직접 복사하세요</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>cancelled</source>
        <translation>취소됨</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>payload too small (%1 bytes) — upstream may have returned an error page</source>
        <translation>페이로드가 너무 작습니다(%1바이트) — 업스트림이 오류 페이지를 반환했을 수 있습니다</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>SHA-256 mismatch — expected %1, got %2</source>
        <translation>SHA-256 불일치 — 예상 %1, 실제 %2</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>could not write %1: %2</source>
        <translation>%1을(를) 쓸 수 없습니다: %2</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Qt rejected the font file (corrupt or unsupported format)</source>
        <translation>Qt가 글꼴 파일을 거부했습니다(손상되었거나 지원하지 않는 형식)</translation>
    </message>
</context>
<context>
    <name>NotepatraPlugins</name>
    <message>
        <location filename="../src/plugin_loader.cpp" line="+45"/>
        <source>Renders Vega-Lite charts (bar / line / scatter / area / composite) inline in the chat transcript. Powered by QtWebEngine + vega-embed — Linux &amp; Windows Full builds only (macOS Full is DuckDB-only, no inline Vega rendering).</source>
        <translation>채팅 기록에 Vega-Lite 차트(막대 / 선 / 분산형 / 영역 / 복합)를 인라인으로 렌더링합니다. QtWebEngine + vega-embed 기반 — Linux 및 Windows Full 빌드 전용(macOS Full은 DuckDB만 포함하며 인라인 Vega 렌더링 없음).</translation>
    </message>
</context>
<context>
    <name>NpTextField</name>
    <message>
        <location filename="../src/text_field.cpp" line="+165"/>
        <source>The result does not fit in this field.</source>
        <translation>결과가 이 필드에 들어가지 않습니다.</translation>
    </message>
</context>
<context>
    <name>NppStatusBar</name>
    <message>
        <location filename="../src/statusbar.cpp" line="+45"/>
        <source>length : %1   lines : %2   words : %3</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count, %3 = word count.</extracomment>
        <translation>길이 : %1   줄 : %2   단어 : %3</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>length : %1   lines : %2</source>
        <extracomment>Status bar: %1 = document length in characters, %2 = line count.</extracomment>
        <translation>길이 : %1   줄 : %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="-3129"/>
        <location filename="../src/statusbar.cpp" line="+10"/>
        <source>Windows (CR LF)</source>
        <translation>Windows 형식 (CR LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Unix (LF)</source>
        <translation>Unix 형식 (LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Macintosh (CR)</source>
        <translation>Macintosh 형식 (CR)</translation>
    </message>
    <message>
        <location filename="../src/statusbar.cpp" line="+1"/>
        <source>Plain Text</source>
        <translation>일반 텍스트</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Normal text</source>
        <comment>status bar: language of a new tab</comment>
        <translation>일반 텍스트</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+101"/>
        <source>Click to change language</source>
        <translation>클릭하여 언어 변경</translation>
    </message>
    <message>
        <location line="-82"/>
        <source>Modified (unsaved) lines · saved-this-session lines</source>
        <translation>수정된(저장되지 않은) 줄 · 이번 세션에서 저장된 줄</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Phonetic typing is on. Click to change the language or turn it off</source>
        <translation>음역 입력이 켜져 있습니다. 언어를 바꾸거나 끄려면 클릭하세요</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change line endings</source>
        <translation>클릭하여 줄 끝 문자 변경</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Click to change encoding</source>
        <translation>클릭하여 인코딩 변경</translation>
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
        <translation>줄 : %1   열 : %2   위치 : %3</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>%1   |   Sel : %2 | %3</source>
        <extracomment>Status bar: %1 = cursor position text, %2 = selected characters, %3 = selected lines.</extracomment>
        <translation>%1   |   선택 : %2 | %3</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>%1 modified  ·  %2 saved</source>
        <extracomment>Status bar: lines modified and not saved, lines saved this session.</extracomment>
        <translation>%1줄 수정됨  ·  %2줄 저장됨</translation>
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
        <translation>클라우드 없는 빌드에서 %1을(를) 거부했습니다 — 이 버전(notepatra-local-ai)에서는 localhost / 사설 네트워크 LLM 엔드포인트만 허용됩니다.</translation>
    </message>
    <message>
        <location line="+163"/>
        <source>Authentication failed (HTTP %1) — your API key is invalid, expired, or lacks access to this model. Open the AI panel ⚙ and paste a valid key.</source>
        <translation>인증 실패(HTTP %1) — API 키가 잘못되었거나 만료되었거나 이 모델에 대한 접근 권한이 없습니다. AI 패널의 ⚙을 열고 올바른 키를 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Payment required (HTTP 402) — your account is out of credits. Top up at your provider, or pick a free model.</source>
        <translation>결제 필요(HTTP 402) — 계정의 크레딧이 소진되었습니다. 공급자에서 충전하거나 무료 모델을 선택하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Not found (HTTP 404) — check the model name and backend URL in the AI panel.</source>
        <translation>찾을 수 없음(HTTP 404) — AI 패널에서 모델 이름과 백엔드 URL을 확인하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Rate limited (HTTP 429) — too many requests; wait a moment and try again.</source>
        <translation>요청 한도 초과(HTTP 429) — 요청이 너무 많습니다. 잠시 기다린 후 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Provider server error (HTTP %1) — the AI service failed; try again shortly.</source>
        <translation>공급자 서버 오류(HTTP %1) — AI 서비스가 실패했습니다. 잠시 후 다시 시도하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Request failed (HTTP %1).</source>
        <translation>요청 실패(HTTP %1).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Request failed.</source>
        <translation>요청 실패.</translation>
    </message>
    <message>
        <location line="+95"/>
        <source>Failed to re-send OpenAI-compat request</source>
        <translation>OpenAI 호환 요청을 다시 보내지 못했습니다</translation>
    </message>
    <message>
        <location line="+69"/>
        <source>The window is your Context limit of %1 tokens.</source>
        <translation>창 크기는 설정한 컨텍스트 한도인 %1토큰입니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the app&apos;s default of %1 tokens for local models.</source>
        <translation>창 크기는 로컬 모델용 앱 기본값인 %1토큰입니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The window is the model&apos;s own, %1 tokens.</source>
        <translation>창 크기는 모델 자체의 크기인 %1토큰입니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Raise the Context limit in AI Settings: the model is trained on %1 tokens.</source>
        <translation>AI 설정에서 컨텍스트 한도를 높이세요: 이 모델은 %1토큰으로 학습되었습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Pick a model with a larger context window.</source>
        <translation>컨텍스트 창이 더 큰 모델을 선택하세요.</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>Switch to Chat mode (not Coding or Data), which sends no tool definitions.</source>
        <translation>채팅 모드(코딩이나 데이터가 아님)로 전환하세요. 채팅 모드는 도구 정의를 보내지 않습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Send less with your message: a shorter question, or a smaller selection or file.</source>
        <translation>메시지와 함께 보내는 양을 줄이세요: 더 짧은 질문, 또는 더 작은 선택 영역이나 파일.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.</source>
        <translation>모델 목록 옆의 새로 고침 버튼을 누르면 기본 추정치부터 다시 시작합니다: 서버가 이전 요청을 추정치보다 많이 계산해서 추정치를 %1배로 늘렸습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, the tool definitions, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>다음 요청 전에 이번 턴을 중지했습니다: 서버가 이 모델의 프롬프트를 추정치보다 많이 계산하며, 이제 시스템 프롬프트, 도구 정의, 메시지, 이번 턴의 단계를 최대한 줄여도 약 %1토큰이 필요해, 응답용 공간을 남긴 뒤 창에 남는 크기를 넘습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This turn was stopped before its next request: the server counts this model&apos;s prompts higher than estimated, and now the system prompt, your message and this turn&apos;s steps, shortened as far as they go, need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>다음 요청 전에 이번 턴을 중지했습니다: 서버가 이 모델의 프롬프트를 추정치보다 많이 계산하며, 이제 시스템 프롬프트, 메시지, 이번 턴의 단계를 최대한 줄여도 약 %1토큰이 필요해, 응답용 공간을 남긴 뒤 창에 남는 크기를 넘습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>This request was not sent: the system prompt, the tool definitions and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>이 요청은 전송되지 않았습니다: 시스템 프롬프트, 도구 정의, 메시지에 약 %1토큰이 필요해, 응답용 공간을 남긴 뒤 창에 남는 크기를 넘습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.</source>
        <translation>이 요청은 전송되지 않았습니다: 시스템 프롬프트와 메시지에 약 %1토큰이 필요해, 응답용 공간을 남긴 뒤 창에 남는 크기를 넘습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>To fix it, do one of these:</source>
        <translation>해결하려면 다음 중 하나를 하세요:</translation>
    </message>
    <message>
        <location line="+46"/>
        <location line="+214"/>
        <location line="+346"/>
        <source>Network manager unavailable</source>
        <translation>네트워크 관리자를 사용할 수 없습니다</translation>
    </message>
    <message>
        <location line="-548"/>
        <location line="+322"/>
        <location line="+67"/>
        <location line="+107"/>
        <location line="+157"/>
        <location line="+34"/>
        <source>Invalid backend URL: %1</source>
        <translation>잘못된 백엔드 URL: %1</translation>
    </message>
    <message>
        <location line="-683"/>
        <source>Cloud-free build refused %1 — pick a local backend (Ollama / llama.cpp).</source>
        <translation>클라우드 없는 빌드에서 %1을(를) 거부했습니다 — 로컬 백엔드(Ollama / llama.cpp)를 선택하세요.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Failed to start network request</source>
        <translation>네트워크 요청을 시작하지 못했습니다</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ollama not running. Start it: ollama serve</source>
        <translation>Ollama가 실행 중이 아닙니다. 시작하세요: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running on %1. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>%1에서 llama-server가 실행 중이 아닙니다. 시작하세요: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+1467"/>
        <source>No local-AI server reachable at %1</source>
        <translation>%1에서 연결 가능한 로컬 AI 서버가 없습니다</translation>
    </message>
    <message>
        <location line="-1456"/>
        <source>Backend returned malformed JSON: %1</source>
        <translation>백엔드가 잘못된 JSON을 반환했습니다: %1</translation>
    </message>
    <message>
        <location line="+281"/>
        <source>Failed to start chat request</source>
        <translation>채팅 요청을 시작하지 못했습니다</translation>
    </message>
    <message>
        <location line="+67"/>
        <source>Failed to start generate request</source>
        <translation>생성 요청을 시작하지 못했습니다</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>Failed to start OpenAI-compat request</source>
        <translation>OpenAI 호환 요청을 시작하지 못했습니다</translation>
    </message>
    <message>
        <location line="+151"/>
        <source>Failed to start tool-result continuation</source>
        <translation>도구 결과 후속 요청을 시작하지 못했습니다</translation>
    </message>
    <message>
        <location line="+38"/>
        <source>Failed to start OpenAI-compat continuation</source>
        <translation>OpenAI 호환 후속 요청을 시작하지 못했습니다</translation>
    </message>
    <message>
        <location line="+85"/>
        <source>The server sent a single line of more than %1 MB without ending it; the reply was stopped.</source>
        <translation>서버가 %1MB를 넘는 한 줄을 끝내지 않고 보내서 응답을 중지했습니다.</translation>
    </message>
    <message>
        <location line="+449"/>
        <source>The server reported an error: %1</source>
        <translation>서버가 오류를 보고했습니다: %1</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on.</source>
        <translation>모델이 도구를 요청한 뒤 응답이 끝나기 전에 AI 서버와의 연결이 끊어졌습니다(%1). 턴이 끝났습니다. 계속하려면 다시 질문하세요.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The AI server ended its reply without sending anything.</source>
        <translation>AI 서버가 아무것도 보내지 않고 응답을 끝냈습니다.</translation>
    </message>
    <message>
        <location line="+113"/>
        <source>The server&apos;s reply was not an Ollama stream (HTTP %1).</source>
        <extracomment>%1 = HTTP status code</extracomment>
        <translation>서버 응답이 Ollama 스트림이 아니었습니다(HTTP %1).</translation>
    </message>
    <message>
        <location line="+102"/>
        <source>Connection failed</source>
        <translation>연결 실패</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama not running. Start it with: ollama serve</source>
        <translation>Ollama가 실행 중이 아닙니다. 다음으로 시작하세요: ollama serve</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>llama-server not running. Start it: llama-server -m &lt;model.gguf&gt; --port 8080</source>
        <translation>llama-server가 실행 중이 아닙니다. 시작하세요: llama-server -m &lt;model.gguf&gt; --port 8080</translation>
    </message>
</context>
<context>
    <name>OllamaStatus</name>
    <message>
        <location filename="../src/ollamastatus.h" line="+33"/>
        <source>Checking Ollama...</source>
        <translation>Ollama 확인 중...</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Model:</source>
        <translation>모델:</translation>
    </message>
    <message numerus="yes">
        <location line="+36"/>
        <source>Ollama running (%n model(s))</source>
        <translation>
            <numerusform>Ollama 실행 중(모델 %n개)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Ollama not running</source>
        <translation>Ollama가 실행 중이 아님</translation>
    </message>
</context>
<context>
    <name>PasswordGen</name>
    <message>
        <location filename="../src/passwordgen_core.cpp" line="+199"/>
        <source>Quantum-safe</source>
        <translation>양자 내성</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Very weak</source>
        <translation>매우 약함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Weak</source>
        <translation>약함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Fair</source>
        <translation>보통</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Strong</source>
        <translation>강함</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Excellent</source>
        <translation>매우 강함</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Use at least %1 words.</source>
        <translation>%1개 이상의 단어를 사용하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use at most %1 words.</source>
        <translation>%1개 이하의 단어를 사용하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The built-in wordlist is unavailable.</source>
        <translation>기본 제공 단어 목록을 사용할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1.</source>
        <translation>길이는 %1 이상이어야 합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Length must be at most %1.</source>
        <translation>길이는 %1 이하여야 합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Pick at least one character set.</source>
        <translation>문자 집합을 하나 이상 선택하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>The selected character set has only one character.</source>
        <translation>선택한 문자 집합에 문자가 하나뿐입니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Length must be at least %1 — one character for each of the %1 sets in use (your custom characters count as one).</source>
        <translation>길이는 %1 이상이어야 합니다 — 사용 중인 %1개 집합마다 한 문자씩 필요합니다(사용자 지정 문자는 하나로 계산).</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Length %1 is too short to reliably include one character from each of the %2 selected sets — raise the length or untick &quot;At least one from each set&quot;.</source>
        <translation>길이 %1은(는) 선택한 %2개 집합에서 각각 한 문자씩 안정적으로 포함하기에 너무 짧습니다 — 길이를 늘리거나 &quot;각 집합에서 최소 하나&quot;를 선택 해제하세요.</translation>
    </message>
</context>
<context>
    <name>PasswordGenPanel</name>
    <message>
        <location filename="../src/passwordgen.cpp" line="+190"/>
        <source>Press Generate.</source>
        <translation>생성을 누르세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>The generated value or values, one per line.

Read-only. Values never wrap: a wrapped password is ambiguous about whether the break is a character, so a long one scrolls sideways instead.</source>
        <translation>생성된 값(한 줄에 하나씩).

읽기 전용. 값은 줄 바꿈되지 않습니다: 줄 바꿈된 비밀번호는 끊어진 부분이 문자인지 애매하므로, 긴 값은 대신 가로로 스크롤됩니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Copy</source>
        <translation>복사</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy to the clipboard. It is cleared again after 30 seconds unless you copy something else first.</source>
        <translation>클립보드에 복사합니다. 그 전에 다른 것을 복사하지 않으면 30초 후에 다시 지워집니다.</translation>
    </message>
    <message>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112+ excellent.</source>
        <translation type="vanished">현재 설정이 만들어 내는 엔트로피 비트 수 — 생성할 수 있는 서로 다른 값의 개수에 대한 밑이 2인 로그입니다.

이것은 점수가 아니라 개수입니다. 화면의 비밀번호를 보고 얼마나 복잡해 보이는지 추측하는 것이 아니라, 비밀번호를 뽑아낸 공간의 크기를 측정합니다.

구간: 40 미만 매우 약함 · 40-59 약함 · 60-79 보통 · 80-111 강함 · 112 이상 매우 강함.</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Generate this many independent passwords at once.</source>
        <translation>독립적인 비밀번호를 한 번에 이만큼 생성합니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>How many:</source>
        <translation>개수:</translation>
    </message>
    <message>
        <location line="+34"/>
        <source>Generate</source>
        <translation>생성</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Generate a fresh value with the current settings.

Changing any setting also regenerates automatically, so what is on screen always matches the bits figure above.</source>
        <translation>현재 설정으로 새 값을 생성합니다.

설정을 바꿔도 자동으로 다시 생성되므로 화면의 값은 항상 위의 비트 수치와 일치합니다.</translation>
    </message>
    <message>
        <source>Insert into editor</source>
        <translation type="vanished">편집기에 삽입</translation>
    </message>
    <message>
        <source>Insert at the caret of the editor tab you were last in.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">마지막으로 사용한 편집기 탭의 캐럿 위치에 삽입합니다.

편집기 버퍼에 들어가면 더 이상 이 패널의 보장이 적용되지 않습니다 — 저장되지 않은 버퍼는 세션 파일에 기록되며 그 내용이 AI 컨텍스트에 포함됩니다.</translation>
    </message>
    <message>
        <source>Open in new tab</source>
        <translation type="vanished">새 탭에서 열기</translation>
    </message>
    <message>
        <source>Open the whole batch as a new untitled editor tab.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation type="vanished">전체 결과를 제목 없는 새 편집기 탭으로 엽니다.

편집기 버퍼에 들어가면 더 이상 이 패널의 보장이 적용되지 않습니다 — 저장되지 않은 버퍼는 세션 파일에 기록되며 그 내용이 AI 컨텍스트에 포함됩니다.</translation>
    </message>
    <message>
        <location line="-83"/>
        <source>How many bits of entropy these settings produce — the base-2 logarithm of the number of distinct values they can generate.

This is a count, not a score. It does not look at the password on screen and guess how complicated it seems; it measures the size of the space it was drawn from.

Bands: under 40 very weak · 40-59 weak · 60-79 fair · 80-111 strong · 112-255 excellent · 256+ quantum-safe.</source>
        <translation>현재 설정이 만들어 내는 엔트로피 비트 수 — 생성할 수 있는 서로 다른 값의 개수에 대한 밑이 2인 로그입니다.

이것은 점수가 아니라 개수입니다. 화면의 비밀번호를 보고 얼마나 복잡해 보이는지 추측하는 것이 아니라, 비밀번호를 뽑아낸 공간의 크기를 측정합니다.

구간: 40 미만 매우 약함 · 40-59 약함 · 60-79 보통 · 80-111 강함 · 112-255 매우 강함 · 256 이상 양자 내성.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>A quantum computer doesn&apos;t make a random password easy to guess. The best known attack (Grover&apos;s search) halves its strength in bits: 256 bits keeps 128, as much as a 128-bit key has today.

It matters most for a password whose hash could be stolen and attacked offline. 256 bits or more is marked Quantum-safe.</source>
        <translation>양자 컴퓨터가 있어도 무작위 비밀번호를 쉽게 추측할 수 있게 되지는 않습니다. 알려진 가장 좋은 공격(Grover 탐색)은 강도를 비트 수 기준으로 절반으로 줄입니다: 256비트는 128비트가 남으며, 이는 오늘날 128비트 키와 같은 수준입니다.

이는 해시가 도난당해 오프라인으로 공격받을 수 있는 비밀번호에 가장 중요합니다. 256비트 이상은 &quot;양자 내성&quot;으로 표시됩니다.</translation>
    </message>
    <message>
        <location line="+71"/>
        <location line="+817"/>
        <source>Insert into a new tab</source>
        <translation>새 탭에 삽입</translation>
    </message>
    <message>
        <location line="-816"/>
        <source>Opens the value (the whole batch) as a new untitled editor tab. It never goes into a file you have open.

Once it is in an editor buffer it is no longer covered by this panel&apos;s guarantees — an unsaved buffer is written to the session file, and its contents reach the AI context.</source>
        <translation>값(전체 결과)을 제목 없는 새 편집기 탭으로 엽니다. 열려 있는 파일에는 들어가지 않습니다.

편집기 버퍼에 들어가면 더 이상 이 패널의 보장이 적용되지 않습니다 — 저장되지 않은 버퍼는 세션 파일에 기록되며 그 내용이 AI 컨텍스트에 포함됩니다.</translation>
    </message>
    <message>
        <location line="+71"/>
        <source>Password</source>
        <translation>비밀번호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Draw single characters from the sets you tick.
Highest entropy per character; hardest to type by hand.

Alt+1</source>
        <translation>선택한 집합에서 문자를 하나씩 뽑습니다.
문자당 엔트로피가 가장 높지만 손으로 입력하기는 가장 어렵습니다.

Alt+1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+186"/>
        <location line="+489"/>
        <source>Passphrase</source>
        <translation>암호 문구</translation>
    </message>
    <message>
        <location line="-674"/>
        <source>Join whole words from a built-in word list.
Lower entropy per character but far easier to type, read aloud and remember.

Alt+2</source>
        <translation>기본 제공 단어 목록의 단어를 이어 붙입니다.
문자당 엔트로피는 낮지만 입력하고, 소리 내어 읽고, 기억하기가 훨씬 쉽습니다.

Alt+2</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+633"/>
        <source>SSH key</source>
        <translation>SSH 키</translation>
    </message>
    <message>
        <location line="-632"/>
        <source>Generate an OpenSSH key pair to put in authorized_keys.
Nothing reaches the disk until you choose Save.

Alt+3</source>
        <translation>authorized_keys에 넣을 OpenSSH 키 쌍을 생성합니다.
저장을 선택하기 전에는 디스크에 아무것도 기록되지 않습니다.

Alt+3</translation>
    </message>
    <message>
        <location line="+80"/>
        <source>Characters</source>
        <translation>문자</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Settings for the random-characters mode: how long the password is, and which characters it may be built from.</source>
        <translation>임의 문자 모드 설정: 비밀번호 길이와 사용할 수 있는 문자.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Length</source>
        <translation>길이</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many characters to generate, from %1 to %2.

Length buys entropy faster than adding character sets does: one extra character is worth about 6.5 bits at the default alphabet.</source>
        <translation>생성할 문자 수(%1~%2).

문자 집합을 추가하는 것보다 길이를 늘리는 것이 엔트로피를 더 빨리 높입니다: 기본 문자 집합에서 한 문자는 약 6.5비트입니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <location line="+91"/>
        <source>Quantum-safe</source>
        <translation>양자 내성</translation>
    </message>
    <message>
        <location line="-89"/>
        <source>Sets the shortest length that reaches 256 bits with the character sets chosen: 128 bits are left even against a quantum computer.</source>
        <translation>선택한 문자 집합으로 256비트에 도달하는 가장 짧은 길이로 설정합니다: 양자 컴퓨터에 대해서도 128비트가 남습니다.</translation>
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
        <translation>기호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 lowercase letters a-z.</source>
        <translation>소문자 a-z 26개를 포함합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 26 uppercase letters A-Z.</source>
        <translation>대문자 A-Z 26개를 포함합니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Include the 10 digits 0-9.</source>
        <translation>숫자 0-9 10개를 포함합니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>%1

Quotes, backslash, backtick and pipe are left out so a password survives being pasted into a shell command, a YAML file or a connection string.</source>
        <translation>%1

따옴표, 백슬래시, 백틱, 파이프는 제외되므로 비밀번호를 셸 명령, YAML 파일, 연결 문자열에 붙여넣어도 깨지지 않습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Also:</source>
        <translation>추가:</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Extra characters to draw from, beyond the sets above.</source>
        <translation>위 집합 외에 추가로 사용할 문자입니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>extra characters</source>
        <translation>추가 문자</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Any additional characters to draw from. Whitespace, control and invisible formatting characters are ignored, as is anything outside the Basic Multilingual Plane.</source>
        <translation>추가로 사용할 문자입니다. 공백, 제어 문자, 보이지 않는 서식 문자와 기본 다국어 평면(BMP) 밖의 문자는 무시됩니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Exclude look-alikes (0 O 1 l I)</source>
        <translation>비슷한 문자 제외 (0 O 1 l I)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Leave out the five glyphs that get misread off a screen or a printout: zero, capital O, one, lowercase L and capital i.

Costs a little entropy — the alphabet shrinks — but worth it for anything you will read aloud or type from paper.</source>
        <translation>화면이나 인쇄물에서 잘못 읽히기 쉬운 다섯 글자를 제외합니다: 숫자 0, 대문자 O, 숫자 1, 소문자 L, 대문자 I.

문자 집합이 줄어 엔트로피가 약간 감소하지만, 소리 내어 읽거나 종이를 보고 입력할 값에는 그만한 가치가 있습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>At least one from each set</source>
        <translation>각 집합에서 최소 하나</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Guarantees every selected set appears. This narrows the set of possible passwords, so the entropy shown above drops slightly when it is on — that is correct, not a display bug.</source>
        <translation>선택한 모든 집합의 문자가 포함되도록 보장합니다. 가능한 비밀번호의 범위가 좁아지므로 켜면 위에 표시된 엔트로피가 약간 낮아집니다 — 표시 오류가 아니라 올바른 동작입니다.</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Settings for the passphrase mode: how many words to join, and how to join them.</source>
        <translation>암호 문구 모드 설정: 이어 붙일 단어 수와 연결 방법.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Words</source>
        <translation>단어</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>How many words to join, from %1 to %2.

Each word is worth exactly %3 bits, so the total is simply words × %3.</source>
        <translation>이어 붙일 단어 수(%1~%2).

단어 하나는 정확히 %3비트이므로 합계는 단순히 단어 수 × %3입니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Sets the fewest words that reach 256 bits: 128 bits are left even against a quantum computer.</source>
        <translation>256비트에 도달하는 가장 적은 단어 수로 설정합니다: 양자 컴퓨터에 대해서도 128비트가 남습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Separator</source>
        <translation>구분 기호</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>What to put between the words.

The separator adds no entropy — it is fixed, not chosen at random — but it makes the phrase far easier to read and to type correctly.</source>
        <translation>단어 사이에 넣을 문자입니다.

구분 기호는 임의로 선택되지 않고 고정되므로 엔트로피를 추가하지 않지만, 문구를 훨씬 읽기 쉽고 정확하게 입력하기 쉽게 만듭니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>hyphen  -</source>
        <translation>하이픈  -</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>period  .</source>
        <translation>마침표  .</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>underscore  _</source>
        <translation>밑줄  _</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>space</source>
        <translation>공백</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>none</source>
        <translation>없음</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Capitalise each word</source>
        <translation>각 단어의 첫 글자 대문자</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Upper-case the first letter of every word.

Adds no entropy — the change is applied to every word, so it is not a random choice — but some sites demand a capital letter.</source>
        <translation>모든 단어의 첫 글자를 대문자로 바꿉니다.

모든 단어에 적용되어 임의 선택이 아니므로 엔트로피를 추가하지 않지만, 대문자를 요구하는 사이트가 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Append two digits</source>
        <translation>숫자 두 자리 추가</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Add a random two-digit group on the end.

Worth log2(100) ≈ 6.6 bits, and satisfies the sites that insist on a digit.</source>
        <translation>끝에 임의의 두 자리 숫자를 추가합니다.

log2(100) ≈ 6.6비트이며, 숫자를 요구하는 사이트의 조건을 충족합니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>%1 words in the built-in list — %2 bits per word. The list ships with Notepatra; no dictionary file is read at runtime.</source>
        <translation>기본 제공 목록의 단어 %1개 — 단어당 %2비트. 목록은 Notepatra에 포함되어 있으며 실행 중에 사전 파일을 읽지 않습니다.</translation>
    </message>
    <message>
        <location line="+35"/>
        <source>Even %1 words can&apos;t reach 256 bits with these settings.</source>
        <translation>이 설정으로는 %1개 단어로도 256비트에 도달할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>These character sets can&apos;t reach 256 bits within %1 characters. Add another set.</source>
        <translation>이 문자 집합으로는 %1자 이내에서 256비트에 도달할 수 없습니다. 다른 집합을 추가하세요.</translation>
    </message>
    <message>
        <location line="+50"/>
        <source>%1 bits · %2</source>
        <translation>%1비트 · %2</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 bits against a quantum computer</source>
        <translation>양자 컴퓨터 기준 %1비트</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Drawing from %1 characters. This panel writes nothing to disk; a copied password is taken back off the clipboard after %2 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>%1개 문자에서 뽑습니다. 이 패널은 디스크에 아무것도 쓰지 않습니다. 복사한 비밀번호는 %2초 후 클립보드에서 다시 지워지지만, 클립보드 기록 도구에는 자체 사본이 남을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>This panel writes nothing to disk; a copied passphrase is taken back off the clipboard after %1 seconds, though a clipboard-history tool may still keep its own copy.</source>
        <translation>이 패널은 디스크에 아무것도 쓰지 않습니다. 복사한 암호 문구는 %1초 후 클립보드에서 다시 지워지지만, 클립보드 기록 도구에는 자체 사본이 남을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>Could not generate with these settings.</source>
        <translation>이 설정으로는 생성할 수 없습니다.</translation>
    </message>
    <message>
        <location line="+176"/>
        <source>Copied — clipboard clears in %1 seconds.</source>
        <translation>복사했습니다 — %1초 후 클립보드가 지워집니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Ed25519 — recommended</source>
        <translation>Ed25519 — 권장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>256-bit key, ~128-bit security</source>
        <translation>256비트 키, 약 128비트 보안</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The default for new keys. Small (one short line in authorized_keys), fast to sign with, and constant-time by construction. Supported by OpenSSH 6.5 and newer, which is everything shipped since 2014.</source>
        <translation>새 키의 기본값입니다. 작고(authorized_keys에서 짧은 한 줄), 서명이 빠르며, 구조적으로 상수 시간에 동작합니다. 2014년 이후 출시된 모든 버전인 OpenSSH 6.5 이상에서 지원됩니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>ECDSA P-256</source>
        <translation>ECDSA P-256 곡선</translation>
    </message>
    <message>
        <location line="+1"/>
        <location line="+11"/>
        <source>~128-bit security</source>
        <translation>약 128비트 보안</translation>
    </message>
    <message>
        <location line="-10"/>
        <source>Pick this only when a policy names a NIST curve — a FIPS-constrained environment, or a smartcard that offers nothing else. Ed25519 is the better key everywhere else.</source>
        <translation>정책에서 NIST 곡선을 지정하는 경우에만 선택하세요 — FIPS 제약 환경이나 다른 방식을 지원하지 않는 스마트카드 등. 그 밖의 모든 경우에는 Ed25519가 더 나은 키입니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>ECDSA P-384</source>
        <translation>ECDSA P-384 곡선</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~192-bit security</source>
        <translation>약 192비트 보안</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The larger NIST curve, for the same FIPS-constrained case as P-256 when a policy asks for more than 128-bit strength.</source>
        <translation>더 큰 NIST 곡선으로, P-256과 같은 FIPS 제약 환경에서 정책이 128비트보다 높은 강도를 요구할 때 사용합니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>RSA 3072</source>
        <translation>RSA 3072비트</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Use RSA only for an old server or a hardware token that cannot do Ed25519. 3072 bits is the size that matches Ed25519&apos;s strength. Generating it takes a moment.</source>
        <translation>Ed25519를 지원하지 않는 오래된 서버나 하드웨어 토큰에만 RSA를 사용하세요. 3072비트는 Ed25519의 강도에 해당하는 크기입니다. 생성에 잠시 시간이 걸립니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 4096</source>
        <translation>RSA 4096비트</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~140-bit security</source>
        <translation>약 140비트 보안</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Larger RSA, for the same old-server case. The extra bits buy little over 3072 and cost noticeably more time to generate and to verify on every connection.</source>
        <translation>같은 오래된 서버용의 더 큰 RSA입니다. 추가 비트는 3072에 비해 이점이 적고, 생성과 매 연결 시 검증에 눈에 띄게 더 많은 시간이 걸립니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>RSA 2048 — legacy</source>
        <translation>RSA 2048비트 — 레거시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>~112-bit security</source>
        <translation>약 112비트 보안</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. At about 112-bit strength it is weaker than the 128 bits of the other choices; do not pick it for a key you will keep.</source>
        <translation>아직 발급할 가치가 있는 가장 작은 RSA 크기이며, 더 큰 키를 거부하는 하드웨어에만 사용하세요. 강도가 약 112비트로 다른 선택지의 128비트보다 약하므로 계속 사용할 키에는 선택하지 마세요.</translation>
    </message>
    <message>
        <location line="+140"/>
        <source>Opens the PUBLIC key as a new untitled editor tab, never into a file you have open. The private key is never handed to an editor buffer.</source>
        <translation>공개 키를 제목 없는 새 편집기 탭으로 열며, 열려 있는 파일에는 절대 넣지 않습니다. 개인 키는 절대 편집기 버퍼에 전달되지 않습니다.</translation>
    </message>
    <message>
        <source>The smallest RSA size still worth issuing, and only for hardware that refuses anything bigger. Below 112-bit strength; do not pick it for a key you will keep.</source>
        <translation type="vanished">아직 발급할 가치가 있는 가장 작은 RSA 크기이며, 더 큰 키를 거부하는 하드웨어에만 사용하세요. 112비트 강도 미만이므로 계속 사용할 키에는 선택하지 마세요.</translation>
    </message>
    <message>
        <location line="-104"/>
        <source>Settings for a new OpenSSH key pair: which algorithm, what comment to label it with, and whether the private key is encrypted with a passphrase.</source>
        <translation>새 OpenSSH 키 쌍 설정: 알고리즘, 레이블로 붙일 주석, 개인 키를 암호 문구로 암호화할지 여부.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Which signature algorithm the key uses. Hover an entry in the list for when to pick it.

Ed25519 unless something forces your hand.</source>
        <translation>키에 사용할 서명 알고리즘입니다. 목록의 항목에 마우스를 올리면 언제 선택하면 되는지 표시됩니다.

특별한 이유가 없다면 Ed25519를 사용하세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Key type</source>
        <translation>키 유형</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>optional — e.g. work-laptop</source>
        <translation>선택 사항 — 예: work-laptop</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A label stored in the public key, and in every authorized_keys file you paste it into.

ssh-keygen defaults this to user@host. This panel deliberately does not, so your username and machine name are not copied onto every server you use.</source>
        <translation>공개 키와, 공개 키를 붙여넣는 모든 authorized_keys 파일에 저장되는 레이블입니다.

ssh-keygen은 기본값으로 user@host를 사용합니다. 이 패널은 의도적으로 그렇게 하지 않으므로 사용자 이름과 컴퓨터 이름이 사용하는 모든 서버에 복사되지 않습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Comment</source>
        <translation>주석</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Encrypts the private key on disk (aes256-ctr with bcrypt-pbkdf, the same as ssh-keygen).

Without one, anyone who can read the file can log in as you.</source>
        <translation>디스크의 개인 키를 암호화합니다(ssh-keygen과 동일한 aes256-ctr 및 bcrypt-pbkdf).

암호 문구가 없으면 파일을 읽을 수 있는 사람은 누구나 사용자로 로그인할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Type the passphrase again. A key you cannot unlock is a key you have lost, so Generate stays off until these two match.</source>
        <translation>암호 문구를 다시 입력하세요. 잠금을 해제할 수 없는 키는 잃어버린 키와 같으므로, 두 값이 일치할 때까지 생성이 비활성화됩니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Confirm</source>
        <translation>암호 문구 확인</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show</source>
        <translation>표시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal both passphrase fields so you can check what you typed.</source>
        <translation>입력한 내용을 확인할 수 있도록 두 암호 문구 필드를 모두 표시합니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Leave empty for an unencrypted key — fine for automation, not for a laptop.</source>
        <translation>암호화하지 않은 키는 비워 두세요 — 자동화에는 괜찮지만 노트북에는 적합하지 않습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <location line="+201"/>
        <source>Generate key</source>
        <translation>키 생성</translation>
    </message>
    <message>
        <location line="-198"/>
        <source>Generate a fresh key pair with the settings above.

Unlike the password pages this never runs on its own: changing a setting clears the result instead, so a key you are still using cannot be replaced under you.</source>
        <translation>위 설정으로 새 키 쌍을 생성합니다.

비밀번호 페이지와 달리 자동으로 실행되지 않습니다: 설정을 바꾸면 결과가 지워지므로, 사용 중인 키가 모르는 사이에 바뀌지 않습니다.</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Public key</source>
        <translation>공개 키</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The authorized_keys line. This half is meant to be handed out — paste it into a server, a Git host or a colleague&apos;s message.</source>
        <translation>authorized_keys 줄입니다. 키 쌍 중 이쪽은 공개용입니다 — 서버, Git 호스트 또는 동료에게 보내는 메시지에 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Copy public key</source>
        <translation>공개 키 복사</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy the authorized_keys line. This one is not taken back off the clipboard — a public key is meant to be pasted.</source>
        <translation>authorized_keys 줄을 복사합니다. 공개 키는 붙여넣기용이므로 클립보드에서 다시 지우지 않습니다.</translation>
    </message>
    <message>
        <source>Insert the PUBLIC key at the caret of the editor tab you were last in. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">마지막으로 사용한 편집기 탭의 캐럿 위치에 공개 키를 삽입합니다. 개인 키는 절대 편집기 버퍼에 전달되지 않습니다.</translation>
    </message>
    <message>
        <source>Open the PUBLIC key as a new untitled editor tab. The private key is never handed to an editor buffer.</source>
        <translation type="vanished">공개 키를 제목 없는 새 편집기 탭으로 엽니다. 개인 키는 절대 편집기 버퍼에 전달되지 않습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Fingerprint</source>
        <translation>지문</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256 fingerprint, in the same form ssh-keygen -l prints. Compare it against what the server shows to be sure you installed the key you meant to.</source>
        <translation>ssh-keygen -l이 출력하는 것과 같은 형식의 SHA256 지문입니다. 서버에 표시되는 지문과 비교하여 의도한 키를 설치했는지 확인하세요.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Save private key…</source>
        <translation>개인 키 저장…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Write the private key and its .pub companion to disk. Nothing has reached the disk before this.

An existing file is never overwritten — pick another name instead.</source>
        <translation>개인 키와 짝을 이루는 .pub 파일을 디스크에 씁니다. 이 작업 전에는 디스크에 아무것도 기록되지 않았습니다.

기존 파일은 절대 덮어쓰지 않습니다 — 대신 다른 이름을 선택하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show private key</source>
        <translation>개인 키 표시</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Reveal the private key text. It stays hidden by default so it cannot end up in a screenshot or a screen share by accident.</source>
        <translation>개인 키 텍스트를 표시합니다. 실수로 스크린샷이나 화면 공유에 노출되지 않도록 기본적으로 숨겨져 있습니다.</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Anyone who can read this can log in as you.</source>
        <translation>이 내용을 읽을 수 있는 사람은 누구나 사용자로 로그인할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>The private key, in OpenSSH format. Treat it the way you would treat a password.</source>
        <translation>OpenSSH 형식의 개인 키입니다. 비밀번호처럼 다루세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy private key</source>
        <translation>개인 키 복사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the private key. It is taken back off the clipboard after %1 seconds unless you copy something else first.</source>
        <translation>개인 키를 복사합니다. 그 전에 다른 것을 복사하지 않으면 %1초 후 클립보드에서 다시 지워집니다.</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>Public key copied.</source>
        <translation>공개 키를 복사했습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Private key copied — clipboard clears in %1 seconds.</source>
        <translation>개인 키를 복사했습니다 — %1초 후 클립보드가 지워집니다.</translation>
    </message>
    <message>
        <location line="+31"/>
        <location line="+36"/>
        <source>Generating…</source>
        <translation>생성 중…</translation>
    </message>
    <message>
        <location line="-24"/>
        <source>Generated in Rust from the OS random source (getrandom). Nothing is written to disk until you choose Save. An unencrypted private key is only as secret as the file it lives in.

%1: %2.</source>
        <translation>운영 체제의 난수 소스(getrandom)를 사용하여 Rust에서 생성했습니다. 저장을 선택하기 전에는 디스크에 아무것도 기록되지 않습니다. 암호화되지 않은 개인 키는 그 키가 저장된 파일만큼만 안전합니다.

%1: %2.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>The passphrase and its confirmation do not match — Generate stays off until they do.</source>
        <translation>암호 문구와 확인 값이 일치하지 않습니다 — 일치할 때까지 생성이 비활성화됩니다.</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Key generation failed.</source>
        <translation>키 생성에 실패했습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Key ready. Nothing has been written to disk.</source>
        <translation>키가 준비되었습니다. 디스크에는 아무것도 기록되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+81"/>
        <source>Generate a key first.</source>
        <translation>먼저 키를 생성하세요.</translation>
    </message>
    <message>
        <location line="-75"/>
        <source>%1 already exists. Pick another name — a key file is never overwritten.</source>
        <translation>%1이(가) 이미 있습니다. 다른 이름을 선택하세요 — 키 파일은 절대 덮어쓰지 않습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Could not create %1: %2</source>
        <translation>%1을(를) 만들 수 없습니다: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not restrict the permissions on %1, so nothing was written.</source>
        <translation>%1의 권한을 제한할 수 없어 아무것도 쓰지 않았습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+8"/>
        <source>Could not write %1: %2</source>
        <translation>%1을(를) 쓸 수 없습니다: %2</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Wrote %1 but could not create %2: %3</source>
        <translation>%1을(를) 썼지만 %2을(를) 만들 수 없습니다: %3</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Wrote %1 but could not write %2: %3</source>
        <translation>%1을(를) 썼지만 %2을(를) 쓸 수 없습니다: %3</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Saved %1 and %2.</source>
        <translation>%1 및 %2을(를) 저장했습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Check the file&apos;s permissions — OpenSSH refuses a private key other users can read.</source>
        <translation>파일 권한을 확인하세요 — OpenSSH는 다른 사용자가 읽을 수 있는 개인 키를 거부합니다.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Save private key</source>
        <translation>개인 키 저장</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>All Files (*)</source>
        <translation>모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Clipboard cleared.</source>
        <translation>클립보드를 지웠습니다.</translation>
    </message>
</context>
<context>
    <name>PreferencesDialog</name>
    <message>
        <location filename="../src/preferences.cpp" line="+79"/>
        <source>Preferences</source>
        <translation>환경 설정</translation>
    </message>
    <message>
        <location line="+20"/>
        <source>Language</source>
        <translation>언어</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Interface language:</source>
        <translation>인터페이스 언어:</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Numbers:</source>
        <extracomment>Preferences &gt; General &gt; Language: which digits numbers are shown with.</extracomment>
        <translation>숫자:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Devanagari (१२३)</source>
        <extracomment>Numbers option: Devanagari digits; keep the sample digits as they are.</extracomment>
        <translation>데바나가리(१२३)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>English (123)</source>
        <extracomment>Numbers option: the digits 0-9; keep the sample digits as they are.</extracomment>
        <translation>영어(123)</translation>
    </message>
    <message>
        <source>Takes effect the next time Notepatra starts.</source>
        <translation type="vanished">Notepatra를 다음에 시작할 때 적용됩니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Typing language:</source>
        <translation>음역 입력 언어:</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>%1 turns phonetic typing on and off.</source>
        <extracomment>Preferences &gt; General &gt; Language: %1 = the key that turns phonetic typing on and off.</extracomment>
        <translation>%1 키로 음역 입력을 켜고 끕니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Turn on typing automatically in text</source>
        <extracomment>Preferences &gt; General &gt; Language: phonetic typing turns itself on where you write text.</extracomment>
        <translation>텍스트에서 음역 입력 자동으로 켜기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>On in plain text and Markdown, the Find boxes, the AI prompt and Noter; off in code files and in number, path and password fields. %1 still turns it on or off where you are.</source>
        <extracomment>Tooltip of &quot;Turn on typing automatically in text&quot;; %1 = the key that turns typing on and off.</extracomment>
        <translation>일반 텍스트와 Markdown, 찾기 상자, AI 프롬프트, Noter에서는 켜지고, 코드 파일과 숫자·경로·암호 필드에서는 꺼집니다. %1 키로 현재 위치에서 켜고 끌 수 있습니다.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Toolbar</source>
        <translation>도구 모음</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Hide toolbar</source>
        <translation>도구 모음 숨기기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Tab Bar</source>
        <translation>탭 표시줄</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Double-click to close tab</source>
        <translation>두 번 클릭하여 탭 닫기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show close button on each tab</source>
        <translation>각 탭에 닫기 버튼 표시</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Startup</source>
        <translation>시작</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show Welcome tab on startup (when no session files to restore)</source>
        <translation>시작할 때 시작 탭 표시(복원할 세션 파일이 없을 때)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Accessibility</source>
        <translation>접근성</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Screen-reader support:</source>
        <translation>화면 읽기 프로그램 지원:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Automatic</source>
        <translation>자동</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Always on</source>
        <translation>항상 켜기</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Automatic gives a screen reader the full text of each editor while the system reports one running, and keeps very large files fast otherwise. Choose Always on if your assistive technology is not detected; typing in very large files is then slower.</source>
        <translation>자동은 시스템이 화면 읽기 프로그램이 실행 중이라고 알리는 동안 각 편집기의 전체 텍스트를 화면 읽기 프로그램에 제공하고, 그 밖에는 매우 큰 파일도 빠르게 유지합니다. 보조 기술이 감지되지 않으면 항상 켜기를 선택하세요. 이 경우 매우 큰 파일에서는 입력이 느려집니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>General</source>
        <translation>일반</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Font</source>
        <translation>글꼴</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Family:</source>
        <translation>글꼴 패밀리:</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Show all fonts</source>
        <translation>모든 글꼴 표시</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Size:</source>
        <translation>크기:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Anti-aliased (smooth) font rendering</source>
        <translation>앤티앨리어싱(부드러운) 글꼴 렌더링</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Caret</source>
        <translation>캐럿</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Width:</source>
        <translation>너비:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Highlight current line</source>
        <translation>현재 줄 강조 표시</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Word wrap</source>
        <translation>자동 줄 바꿈</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Auto-indent</source>
        <translation>자동 들여쓰기</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Right-margin guide</source>
        <translation>오른쪽 여백 안내선</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Show vertical line at column</source>
        <translation>다음 열에 세로선 표시</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Large files</source>
        <translation>대용량 파일</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Memory limit for opening a file:</source>
        <translation>파일을 열 때의 메모리 한도:</translation>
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
        <translation>기본값은 2 GB입니다. Notepatra는 이보다 큰 파일도 열 수 있지만, 불러오려면 그만큼의 여유 RAM이 필요하므로 먼저 확인을 요청합니다. 컴퓨터의 메모리가 넉넉하면 한도를 높이세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Editing</source>
        <translation>편집</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Fold margin style</source>
        <translation>접기 여백 스타일</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Boxed tree (default)</source>
        <extracomment>one of the fold-margin marker styles listed in this combo box</extracomment>
        <translation>상자형 트리(기본값)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle tree</source>
        <translation>원형 트리</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Plain</source>
        <translation>단순</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Boxed</source>
        <translation>상자형</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Circle</source>
        <translation>원형</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>None (no folding)</source>
        <translation>없음(접기 안 함)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Display line numbers</source>
        <translation>줄 번호 표시</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display bookmark margin</source>
        <translation>책갈피 여백 표시</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display indent guides</source>
        <translation>들여쓰기 안내선 표시</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Display document rulers (horizontal + vertical)</source>
        <translation>문서 눈금자 표시(가로 + 세로)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Show crosshair overlay (caret guide)</source>
        <translation>십자선 오버레이 표시(캐럿 안내선)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Margins</source>
        <translation>여백</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Tab settings</source>
        <translation>탭 설정</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Tab size (columns):</source>
        <translation>탭 크기(열):</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Replace tabs with spaces</source>
        <translation>탭을 공백으로 바꾸기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Use tab character</source>
        <translation>탭 문자 사용</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Tab Settings</source>
        <translation>탭 설정</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Enable auto-completion</source>
        <translation>자동 완성 사용</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Trigger after N characters:</source>
        <extracomment>N stands for the number chosen in the spin box next to this label</extracomment>
        <translation>N자 입력 후 표시:</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Auto-Completion</source>
        <translation>자동 완성</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Default line ending for new documents</source>
        <translation>새 문서의 기본 줄 끝 문자</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Windows (CR LF)</source>
        <translation>Windows 형식 (CR LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Unix (LF)</source>
        <translation>Unix 형식 (LF)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Macintosh (CR — classic Mac OS)</source>
        <translation>Macintosh 형식 (CR — 클래식 Mac OS)</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>New Document</source>
        <translation>새 문서</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>AI Backend</source>
        <translation>AI 백엔드</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Ollama — ollama serve (default, auto-detect)</source>
        <translation>Ollama — ollama serve (기본값, 자동 감지)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>llama.cpp — llama-server --port 8080 (loads GGUF directly)</source>
        <translation>llama.cpp — llama-server --port 8080 (GGUF를 직접 불러옴)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Custom OpenAI-compatible endpoint — set Base URL + key below</source>
        <translation>사용자 지정 OpenAI 호환 엔드포인트 — 아래에 기본 URL + 키 설정</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Base URL:</source>
        <translation>기본 URL:</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Leave empty to use the default for the chosen backend</source>
        <translation>선택한 백엔드의 기본값을 사용하려면 비워 두세요</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>API Key:</source>
        <translation>API 키:</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Optional — only needed for OpenAI / OpenRouter / authed endpoints</source>
        <translation>선택 사항 — OpenAI / OpenRouter / 인증이 필요한 엔드포인트에만 필요</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Looking for OpenRouter, OpenAI, Azure, or Ollama Cloud? Add those in the AI panel — open it and use its Settings (gear) button to enter the API key. Cloud backends are configured there so your keys stay in one place.</source>
        <translation>OpenRouter, OpenAI, Azure, Ollama Cloud를 찾으시나요? 이들은 AI 패널에서 추가하세요 — 패널을 열고 설정(톱니바퀴) 버튼으로 API 키를 입력하면 됩니다. 키를 한곳에서 관리할 수 있도록 클라우드 백엔드는 그곳에서 구성합니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>AI</source>
        <translation>AI</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Invalid Base URL</source>
        <translation>잘못된 기본 URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Base URL does not look like a valid http(s) URL.

Example: https://api.openai.com/v1
Or leave empty to use the default for the chosen backend.</source>
        <translation>기본 URL이 올바른 http(s) URL이 아닌 것 같습니다.

예: https://api.openai.com/v1
또는 선택한 백엔드의 기본값을 사용하려면 비워 두세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Insecure Base URL</source>
        <translation>안전하지 않은 기본 URL</translation>
    </message>
    <message>
        <location line="-73"/>
        <source>The Base URL uses http:// to a public host. Your API key would be sent in plaintext and visible to anyone on the network path.

Use https:// or leave the Base URL empty.</source>
        <translation>기본 URL이 공용 호스트에 http://를 사용합니다. API 키가 평문으로 전송되어 네트워크 경로상의 누구에게나 노출됩니다.

https://를 사용하거나 기본 URL을 비워 두세요.</translation>
    </message>
    <message>
        <location line="-446"/>
        <source>This Base URL uses plain http://: your API key and chat prompts would travel unencrypted, readable by anyone on the network between you and this host.</source>
        <extracomment>Before &quot;You are about to send your API key...&quot;, for a Base URL starting with http://.</extracomment>
        <translation>이 기본 URL은 암호화되지 않은 http://를 사용합니다. API 키와 채팅 프롬프트가 암호화되지 않은 채 전송되어, 사용자와 이 호스트 사이 네트워크의 누구나 읽을 수 있습니다.</translation>
    </message>
    <message>
        <location line="+523"/>
        <source>Non-vendor Base URL</source>
        <translation>공급업체가 아닌 기본 URL</translation>
    </message>
    <message>
        <location line="-530"/>
        <source>You are about to send your API key and chat prompts to a non-vendor host:

    %1

Only continue if you explicitly trust this host. A malicious &quot;faster mirror&quot; URL is a known way to harvest API keys.

Continue?</source>
        <translation>API 키와 채팅 프롬프트를 공급업체가 아닌 호스트로 보내려고 합니다:

    %1

이 호스트를 명시적으로 신뢰하는 경우에만 계속하세요. 악의적인 &quot;더 빠른 미러&quot; URL은 API 키를 수집하는 알려진 수법입니다.

계속하시겠습니까?</translation>
    </message>
</context>
<context>
    <name>PreviewPane</name>
    <message>
        <location filename="../src/preview_pane.cpp" line="+81"/>
        <source>Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks (cells separated by -- %%).</source>
        <translation>미리 보기에서는 Markdown, HTML, Jupyter 노트북(.ipynb), SQL 노트북(-- %%로 구분된 셀)을 표시합니다.</translation>
    </message>
    <message>
        <location line="+57"/>
        <location line="+239"/>
        <source>Preview</source>
        <translation>미리 보기</translation>
    </message>
    <message>
        <location line="-232"/>
        <source>Open in browser</source>
        <translation>브라우저에서 열기</translation>
    </message>
    <message>
        <location line="+92"/>
        <source>Save the file to open it in a browser</source>
        <translation>브라우저에서 열려면 파일을 저장하세요</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Open the saved file in your default browser. It shows the last saved version; unsaved edits are not included.</source>
        <translation>저장된 파일을 기본 브라우저에서 엽니다. 마지막으로 저장된 버전이 표시되며 저장되지 않은 편집 내용은 포함되지 않습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open the saved file in your default browser</source>
        <translation>저장된 파일을 기본 브라우저에서 열기</translation>
    </message>
    <message>
        <location line="+127"/>
        <source>untitled</source>
        <translation>제목 없음</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Markdown preview — %1</source>
        <translation>Markdown 미리 보기 — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>HTML preview — %1</source>
        <translation>HTML 미리 보기 — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Notebook — %1</source>
        <translation>노트북 — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>SQL notebook — %1</source>
        <translation>SQL 노트북 — %1</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>This file is too large to preview.</source>
        <translation>이 파일은 너무 커서 미리 볼 수 없습니다.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Scripts are off and nothing is loaded from the network. Use Open in browser to run the page.</source>
        <translation>스크립트가 꺼져 있고 네트워크에서 아무것도 불러오지 않습니다. 페이지를 실행하려면 브라우저에서 열기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>This file is too large for the full preview, so basic rendering is shown. Use Open in browser for the real page.</source>
        <translation>이 파일은 전체 미리 보기에 너무 커서 기본 렌더링으로 표시됩니다. 실제 페이지를 보려면 브라우저에서 열기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Basic rendering: modern CSS and scripts are not shown. Use Open in browser for the real page.</source>
        <translation>기본 렌더링: 최신 CSS와 스크립트는 표시되지 않습니다. 실제 페이지를 보려면 브라우저에서 열기를 사용하세요.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Cannot render this notebook: %1</source>
        <translation>이 노트북을 렌더링할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>HTML preview (basic) — %1</source>
        <translation>HTML 미리 보기(기본) — %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearch</name>
    <message>
        <source>🔍 Project Search</source>
        <translation type="vanished">🔍 프로젝트 검색</translation>
    </message>
    <message>
        <location filename="../src/projectsearch.cpp" line="+810"/>
        <source>Error: %1</source>
        <translation>오류: %1</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Project Search</source>
        <translation>프로젝트 검색</translation>
    </message>
    <message>
        <location line="+31"/>
        <source>Close Project Search</source>
        <translation>프로젝트 검색 닫기</translation>
    </message>
    <message>
        <location line="+16"/>
        <location line="+16"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.</source>
        <translation>파일 이름 + 내용을 스트리밍 검색합니다. 일치 항목을 두 번 클릭하면 해당 줄로 이동합니다.</translation>
    </message>
    <message>
        <location line="-5"/>
        <source>Stream search across file names + contents. Double-click a match to jump to that line.  ·  Each row shows match=N% — 100% means your full phrase is on that line; lower % means some of your words are missing.</source>
        <translation>파일 이름 + 내용을 스트리밍 검색합니다. 일치 항목을 두 번 클릭하면 해당 줄로 이동합니다.  ·  각 행에 일치=N%가 표시됩니다 — 100%는 입력한 문구 전체가 그 줄에 있다는 뜻이고, 낮을수록 일부 단어가 빠져 있다는 뜻입니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search any text — words, phrases like &quot;import os&quot;, or regex patterns…</source>
        <translation>아무 텍스트나 검색 — 단어, &quot;import os&quot; 같은 문구 또는 정규식 패턴…</translation>
    </message>
    <message>
        <location line="+12"/>
        <source>Folder:</source>
        <translation>폴더:</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Browse…</source>
        <translation>찾아보기…</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Search in folder</source>
        <translation>폴더에서 검색</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Files:</source>
        <translation>파일:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>*.py, *.js, *.cpp  (empty = all files)</source>
        <translation>*.py, *.js, *.cpp  (비우면 모든 파일)</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Match case</source>
        <translation>대/소문자 구분</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Tick to make the search case-sensitive (Apple ≠ apple).
Default OFF — most casual searches don&apos;t care about case.</source>
        <translation>검색에서 대/소문자를 구분하려면 선택하세요(Apple ≠ apple).
기본값은 꺼짐 — 일반적인 검색은 대부분 대/소문자를 신경 쓰지 않습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Whole word</source>
        <translation>단어 단위로</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Match the query only when it appears as a whole word — surrounded
by non-word characters (or start/end of line).

Example: &apos;log&apos; will match &apos;log(x)&apos; but NOT &apos;logger&apos; or &apos;catalog&apos;.</source>
        <translation>검색어가 하나의 완전한 단어로 나타날 때만 일치합니다 — 앞뒤가
단어가 아닌 문자(또는 줄의 시작/끝)로 둘러싸인 경우.

예: &apos;log&apos;는 &apos;log(x)&apos;와 일치하지만 &apos;logger&apos;나 &apos;catalog&apos;와는 일치하지 않습니다.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Regex</source>
        <translation>정규식</translation>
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
        <translation>검색어를 정규식(PCRE 스타일)으로 해석합니다.

예:
   \bclass\s+\w+   — class 키워드 다음에 식별자
   TODO|FIXME|XXX    — 세 표시 중 하나
   ^\s*import\s     — 줄 시작의 import 문

정규식을 켜면 단어 단위로와 모든 단어 일치는 무시되며,
정규식 패턴이 그대로 사용됩니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Match all words</source>
        <translation>모든 단어 일치</translation>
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
        <translation>기본값은 꺼짐 — 검색어를 정확한 문구로 검색합니다.

선택하면 검색어를 공백으로 나누어
모든 단어가 순서와 줄에 관계없이 포함된 파일을 찾습니다.

예: 이 옵션을 켜면 &apos;Create abcd&apos;는 &apos;CREATE OR ALTER
PROCEDURE sp_abcd&apos;와 일치합니다.

입력한 문구가 그대로 포함된 파일은 결과의 맨 위에
표시되고, 단어가 흩어져 있는 파일은
그 아래에 표시됩니다.

정규식을 켜면 무시됩니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Also match file names</source>
        <translation>파일 이름도 일치</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>A file appears in the results if EITHER its name OR its contents
match the query. Tick this when you&apos;re not sure whether to search
by filename or by file body.

Example: &apos;utils&apos; will find utils.py (name match) AND any file that
mentions the word &apos;utils&apos; inside (content match).</source>
        <translation>이름 또는 내용 중 하나가 검색어와 일치하면
파일이 결과에 표시됩니다. 파일 이름으로 검색할지
파일 본문으로 검색할지 확실하지 않을 때 선택하세요.

예: &apos;utils&apos;는 utils.py(이름 일치)와 파일 안에서
&apos;utils&apos;라는 단어를 언급하는 모든 파일(내용 일치)을 찾습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Include binary files</source>
        <translation>이진 파일 포함</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>By default binary files (images, archives, compiled objects,
PDFs) are skipped for speed — they contain bytes that aren&apos;t
human-readable text. Tick to force-search them too (slow on
large media folders).</source>
        <translation>기본적으로 이진 파일(이미지, 압축 파일, 컴파일된 개체,
PDF)은 속도를 위해 건너뜁니다 — 사람이 읽을 수 있는 텍스트가 아닌
바이트를 포함하기 때문입니다. 이 파일도 강제로 검색하려면 선택하세요(대용량
미디어 폴더에서는 느림).</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Search</source>
        <translation>검색</translation>
    </message>
    <message>
        <location line="+12"/>
        <location line="+490"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="-483"/>
        <source>Clear history</source>
        <translation>기록 지우기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove every stacked search session</source>
        <translation>쌓인 모든 검색 세션 제거</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>Enter a query to start.</source>
        <translation>검색어를 입력하여 시작하세요.</translation>
    </message>
    <message>
        <location line="+89"/>
        <source>Copy location (path:line:col)</source>
        <translation>위치 복사(경로:줄:열)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy full path</source>
        <translation>전체 경로 복사</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Copy match line text</source>
        <translation>일치하는 줄 텍스트 복사</translation>
    </message>
    <message>
        <location line="+147"/>
        <source>⚠ Enter something to search for.</source>
        <translation>⚠ 검색할 내용을 입력하세요.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>⚠ Folder does not exist: %1</source>
        <translation>⚠ 폴더가 없습니다: %1</translation>
    </message>
    <message>
        <location line="+51"/>
        <source>&quot;%1&quot;  %2 — searching… · %3 · %4</source>
        <translation>&quot;%1&quot;  %2 — 검색 중… · %3 · %4</translation>
    </message>
    <message numerus="yes">
        <location line="+142"/>
        <source>&lt;b&gt;Found %1 across %n file(s).&lt;/b&gt;</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>&lt;b&gt;파일 %n개에서 %1를 찾았습니다.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+332"/>
        <source>No matches — scanned %n file(s), %1 lines in %2.</source>
        <translation>
            <numerusform>일치 항목 없음 — 파일 %n개, %1줄을 %2 동안 검색했습니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+9"/>
        <source>⏸ Stopped at user request — showing %1 across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>⏸ 사용자 요청으로 중지됨 — 파일 %n개에서 %1 표시 · %2줄 검색 · %3. 더 많은 결과를 보려면 다시 검색하세요.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+7"/>
        <source>✓ %1 across %n file(s) · scanned %2, %3 lines in %4.</source>
        <extracomment>%1 = &quot;N match(es)&quot;, %2 = &quot;N file(s)&quot; scanned.</extracomment>
        <translation>
            <numerusform>✓ 파일 %n개에서 %1 · %2, %3줄을 %4 동안 검색했습니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+30"/>
        <source>No matches · scanned %n file(s) in %1.</source>
        <translation>
            <numerusform>일치 항목 없음 · 파일 %n개를 %1 동안 검색했습니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Stopped at your request · kept %1 across %n file(s) · %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>요청에 따라 중지됨 · 파일 %n개에서 %1 유지 · %2.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+6"/>
        <source>Found %1 across %n file(s) in %2.</source>
        <extracomment>%1 = &quot;N match(es)&quot;.</extracomment>
        <translation>
            <numerusform>%2 동안 파일 %n개에서 %1를 찾았습니다.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>&lt;b&gt;Found %1 matches across %n file(s).&lt;/b&gt;</source>
        <translation type="vanished">
            <numerusform>&lt;b&gt;파일 %n개에서 일치 항목 %1개를 찾았습니다.&lt;/b&gt;</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-385"/>
        <source>Scanned %1 of %2 files (%3%). %n file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation>
            <numerusform>파일 %2개 중 %1개를 검색했습니다(%3%). 남은 파일 %n개.&lt;br&gt;&lt;br&gt;계속하면 500&amp;nbsp;MB 이상의 RAM을 사용하고 시간이 더 걸릴 수 있습니다. 어떻게 하시겠습니까?</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>⏸ Stopped at user request — showing %1 matches across %n file(s) · %2 lines scanned · %3. Search again to see more results.</source>
        <translation type="vanished">
            <numerusform>⏸ 사용자 요청으로 중지됨 — 파일 %n개에서 일치 항목 %1개 표시 · %2줄 검색 · %3. 더 많은 결과를 보려면 다시 검색하세요.</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <source>✓ %1 matches across %n file(s) · scanned %2 files, %3 lines in %4.</source>
        <translation type="vanished">
            <numerusform>✓ 파일 %n개에서 일치 항목 %1개 · 파일 %2개, %3줄을 %4 동안 검색했습니다.</numerusform>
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
        <translation type="vanished">🔎  &quot;%1&quot;  %2 — 검색 중… · %3 · %4</translation>
    </message>
    <message>
        <location line="-551"/>
        <source>Walking folder tree — 0 files discovered (0%)…</source>
        <translation>폴더 트리 탐색 중 — 발견된 파일 0개(0%)…</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Cancelling… (stopping worker threads)</source>
        <translation>취소하는 중… (작업자 스레드 중지)</translation>
    </message>
    <message>
        <location line="+26"/>
        <source>⚠ Found %1+ matches — scan is wide. Hit Cancel anytime or narrow your query.</source>
        <translation>⚠ 일치 항목을 %1개 이상 찾았습니다 — 검색 범위가 넓습니다. 언제든지 취소를 누르거나 검색어를 좁히세요.</translation>
    </message>
    <message numerus="yes">
        <location line="+12"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>일치 항목 %n개</numerusform>
        </translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Project Search — large result set</source>
        <translation>프로젝트 검색 — 결과가 많음</translation>
    </message>
    <message>
        <source>&lt;b&gt;Found %1 matches across %2 file(s).&lt;/b&gt;</source>
        <translation type="vanished">&lt;b&gt;파일 %2개에서 일치 항목 %1개를 찾았습니다.&lt;/b&gt;</translation>
    </message>
    <message>
        <source>Scanned %1 of %2 files (%3%). %4 file(s) still to go.&lt;br&gt;&lt;br&gt;Continuing may use 500&amp;nbsp;MB+ of RAM and take longer. What do you want to do?</source>
        <translation type="vanished">파일 %2개 중 %1개를 검색했습니다(%3%). 남은 파일 %4개.&lt;br&gt;&lt;br&gt;계속하면 500&amp;nbsp;MB 이상의 RAM을 사용하고 시간이 더 걸릴 수 있습니다. 어떻게 하시겠습니까?</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Continue (find more)</source>
        <translation>계속(더 찾기)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Show me these</source>
        <translation>이 결과 보기</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>▶ Continuing past %1 matches — full scan in progress.</source>
        <translation>▶ 일치 항목 %1개를 넘어 계속 — 전체 검색 진행 중.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>⏸ Stopping at your request — wrapping up worker threads… (%1 matches kept)</source>
        <translation>⏸ 요청에 따라 중지하는 중 — 작업자 스레드 정리 중… (일치 항목 %1개 유지)</translation>
    </message>
    <message>
        <location line="+46"/>
        <source>filename matches query</source>
        <translation>파일 이름이 검색어와 일치</translation>
    </message>
    <message>
        <location line="+66"/>
        <source>match=%1%</source>
        <extracomment>Relevance badge on a search result row; %1 = percentage, right-aligned</extracomment>
        <translation>일치=%1%</translation>
    </message>
    <message>
        <location line="+93"/>
        <source>%1 ms</source>
        <translation>%1ms</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>%1 s</source>
        <translation>%1초</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>%1 min %2 s</source>
        <translation>%1분 %2초</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>%1 h %2 min %3 s</source>
        <translation>%1시간 %2분 %3초</translation>
    </message>
    <message>
        <source>No matches — scanned %1 files, %2 lines in %3.</source>
        <translation type="vanished">일치 항목 없음 — 파일 %1개, %2줄을 %3 동안 검색했습니다.</translation>
    </message>
    <message>
        <source>⏸ Stopped at user request — showing %1 matches across %2 file(s) · %3 lines scanned · %4. Search again to see more results.</source>
        <translation type="vanished">⏸ 사용자 요청으로 중지됨 — 파일 %2개에서 일치 항목 %1개 표시 · %3줄 검색 · %4. 더 많은 결과를 보려면 다시 검색하세요.</translation>
    </message>
    <message>
        <source>✓ %1 matches across %2 file(s) · scanned %3 files, %4 lines in %5.</source>
        <translation type="vanished">✓ 파일 %2개에서 일치 항목 %1개 · 파일 %3개, %4줄을 %5 동안 검색했습니다.</translation>
    </message>
    <message>
        <location line="+117"/>
        <source>Notepatra — Project Search</source>
        <translation>Notepatra — 프로젝트 검색</translation>
    </message>
    <message>
        <source>No matches · scanned %1 files in %2.</source>
        <translation type="vanished">일치 항목 없음 · 파일 %1개를 %2 동안 검색했습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Notepatra — Project Search (partial)</source>
        <translation>Notepatra — 프로젝트 검색(일부)</translation>
    </message>
    <message>
        <source>Stopped at your request · kept %1 matches across %2 files · %3.</source>
        <translation type="vanished">요청에 따라 중지됨 · 파일 %2개에서 일치 항목 %1개 유지 · %3.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Notepatra — Project Search done</source>
        <translation>Notepatra — 프로젝트 검색 완료</translation>
    </message>
    <message>
        <source>Found %1 matches across %2 files in %3.</source>
        <translation type="vanished">%3 동안 파일 %2개에서 일치 항목 %1개를 찾았습니다.</translation>
    </message>
    <message>
        <location line="+49"/>
        <source>no hits</source>
        <translation>결과 없음</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%2에서 %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n개 발견</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="-454"/>
        <location line="+455"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>파일 %n개</numerusform>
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
        <translation>폴더 트리 탐색 중 — 발견된 파일 %1개 · %2 경과</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Searching — %1 / %2 files (%3%) · %4 lines · %5 matches · %6 elapsed</source>
        <translation>검색 중 — 파일 %1 / %2개(%3%) · %4줄 · 일치 항목 %5개 · %6 경과</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>
· current: %1</source>
        <translation>
· 현재: %1</translation>
    </message>
</context>
<context>
    <name>ProjectSearchWorker</name>
    <message>
        <location line="-1812"/>
        <source>Invalid regex: %1</source>
        <translation>잘못된 정규식: %1</translation>
    </message>
</context>
<context>
    <name>RestClient</name>
    <message>
        <location filename="../src/restclient.cpp" line="+103"/>
        <source>REST Client</source>
        <translation>REST 클라이언트</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Environment:</source>
        <translation>환경:</translation>
    </message>
    <message>
        <location line="+4"/>
        <location line="+408"/>
        <source>No environment</source>
        <translation>환경 없음</translation>
    </message>
    <message>
        <location line="-407"/>
        <location line="+413"/>
        <source>Environments come from http-client.env.json, and http-client.private.env.json for secrets, next to the .http file.</source>
        <translation>환경은 .http 파일 옆의 http-client.env.json과, 비밀 정보용 http-client.private.env.json에서 가져옵니다.</translation>
    </message>
    <message>
        <location line="-393"/>
        <source>https://api.example.com/users  or  {{baseUrl}}/users</source>
        <translation>https://api.example.com/users  또는  {{baseUrl}}/users</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Send</source>
        <translation>보내기</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Stop the request that is running</source>
        <translation>실행 중인 요청 중지</translation>
    </message>
    <message>
        <location line="+14"/>
        <location line="+41"/>
        <source>Headers</source>
        <translation>헤더</translation>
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

POST/PUT/PATCH 요청용. 여기에서도 {{variables}}를 사용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+34"/>
        <source>Body</source>
        <translation>본문</translation>
    </message>
    <message>
        <location line="-28"/>
        <location line="+1005"/>
        <source>Import cURL</source>
        <translation>cURL 가져오기</translation>
    </message>
    <message>
        <location line="-1004"/>
        <source>Fill the request from a pasted curl command</source>
        <translation>붙여넣은 curl 명령으로 요청 채우기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy as cURL</source>
        <translation>cURL로 복사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy this request as a curl command. {{variables}} stay unexpanded so tokens are not put on the clipboard.</source>
        <translation>이 요청을 curl 명령으로 복사합니다. 토큰이 클립보드에 들어가지 않도록 {{variables}}는 확장되지 않은 상태로 유지됩니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Response will appear here.</source>
        <translation>응답이 여기에 표시됩니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Open in tab</source>
        <translation>탭에서 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open the whole response body in a new editor tab</source>
        <translation>전체 응답 본문을 새 편집기 탭에서 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save…</source>
        <translation>저장…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save the raw response bytes to a file</source>
        <translation>원시 응답 바이트를 파일로 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy</source>
        <translation>복사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy the text shown below</source>
        <translation>아래에 표시된 텍스트 복사</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Set a method and URL, or press Send Request (%1) in a .http file. The response body shows here; JSON is pretty-printed.</source>
        <translation>메서드와 URL을 설정하거나 .http 파일에서 요청 보내기(%1)를 누르세요. 응답 본문이 여기에 표시되며 JSON은 보기 좋게 정리됩니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Status line and response headers.</source>
        <translation>상태 줄과 응답 헤더.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>History</source>
        <translation>기록</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Double-click to load a request, then press Send. Secret header values are saved as &lt;redacted&gt;; fill them in before re-sending.</source>
        <translation>요청을 두 번 클릭하여 불러온 다음 보내기를 누르세요. 비밀 헤더 값은 &lt;redacted&gt;로 저장되므로 다시 보내기 전에 입력하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clear history</source>
        <translation>기록 지우기</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Time</source>
        <translation>시간</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Method</source>
        <translation>메서드</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>URL</source>
        <translation>URL</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Status</source>
        <translation>상태</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>ms</source>
        <translation>ms</translation>
    </message>
    <message>
        <location line="+263"/>
        <source>Environment file problem: %1</source>
        <translation>환경 파일 문제: %1</translation>
    </message>
    <message>
        <location line="+10"/>
        <location line="+21"/>
        <location line="+682"/>
        <source>A request is still running. Cancel it first.</source>
        <translation>요청이 아직 실행 중입니다. 먼저 취소하세요.</translation>
    </message>
    <message>
        <location line="-698"/>
        <location line="+22"/>
        <source>Not sent</source>
        <translation>보내지 않음</translation>
    </message>
    <message>
        <location line="-22"/>
        <source>The selection has no request line (METHOD URL).</source>
        <translation>선택 영역에 요청 줄(METHOD URL)이 없습니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>There is no request at line %1. Put the caret inside a request block (between ### lines).</source>
        <translation>%1줄에 요청이 없습니다. 캐럿을 요청 블록 안(### 줄 사이)에 두세요.</translation>
    </message>
    <message numerus="yes">
        <location line="+207"/>
        <source>Not sent: undefined variable(s) %1</source>
        <extracomment>%1 = the variable name(s), comma-separated; the count picks the plural form</extracomment>
        <translation>
            <numerusform>보내지 않음: 정의되지 않은 변수 %1</numerusform>
        </translation>
    </message>
    <message>
        <location line="-40"/>
        <source>Enter a URL first.</source>
        <translation>먼저 URL을 입력하세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: fill in the &lt;redacted&gt; values</source>
        <translation>보내지 않음: &lt;redacted&gt; 값을 입력하세요</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>History never stores secrets. Replace each &lt;redacted&gt; value in the URL, headers or body (or use a {{variable}}), or paste back a body history did not keep, and press Send again.</source>
        <translation>기록에는 비밀 정보가 저장되지 않습니다. URL, 헤더 또는 본문의 각 &lt;redacted&gt; 값을 바꾸거나({{variable}} 사용 가능), 기록에 저장되지 않은 본문을 다시 붙여넣은 다음 보내기를 다시 누르세요.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Not sent: body from a file</source>
        <translation>보내지 않음: 파일의 본문</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>A body read from a file (%1) is not supported. Paste the body into the Body tab instead.</source>
        <translation>파일(%1)에서 읽은 본문은 지원하지 않습니다. 대신 본문을 본문 탭에 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+30"/>
        <source>Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>.http 파일에서 @name = value로 변수를 정의하거나, 옆의 http-client.env.json / http-client.private.env.json에 정의하고 위에서 해당 환경을 선택하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>%1 refers back to itself. Define variables with @name = value in the .http file, or in http-client.env.json / http-client.private.env.json next to it and pick that environment above.</source>
        <translation>%1이(가) 자기 자신을 참조합니다. .http 파일에서 @name = value로 변수를 정의하거나, 옆의 http-client.env.json / http-client.private.env.json에 정의하고 위에서 해당 환경을 선택하세요.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Not sent: unsupported URL</source>
        <translation>보내지 않음: 지원하지 않는 URL</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Only http:// and https:// URLs can be sent.</source>
        <translation>http:// 및 https:// URL만 보낼 수 있습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Not sent: invalid URL</source>
        <translation>보내지 않음: 잘못된 URL</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Sending…</source>
        <translation>보내는 중…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 %2
Sending…</source>
        <translation>%1 %2
보내는 중…</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Timed out after %1 s</source>
        <translation>%1초 후 시간 초과</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Stopped: response larger than %1</source>
        <translation>중지됨: 응답이 %1보다 큽니다</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Cancelled</source>
        <translation>취소됨</translation>
    </message>
    <message>
        <location line="+52"/>
        <source>Redirect not followed. Location: %1</source>
        <translation>리디렉션을 따라가지 않았습니다. Location: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <location line="+47"/>
        <source>Error</source>
        <translation>오류</translation>
    </message>
    <message>
        <location line="-42"/>
        <source>DNS lookup failed: check the URL or your network.</source>
        <translation>DNS 조회 실패: URL이나 네트워크를 확인하세요.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Connection refused: nothing is listening on that port.</source>
        <translation>연결 거부: 해당 포트에서 수신 대기 중인 것이 없습니다.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>TLS handshake failed: invalid, expired or self-signed certificate. Certificate errors are never ignored.</source>
        <translation>TLS 핸드셰이크 실패: 인증서가 잘못되었거나 만료되었거나 자체 서명되었습니다. 인증서 오류는 절대 무시되지 않습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>TLS: %1</source>
        <extracomment>%1 lists the TLS errors Qt reported, separated by semicolons.</extracomment>
        <translation>TLS 오류: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>No response.</source>
        <translation>응답이 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Binary response, %1 bytes%2. Use Save… to keep it.</source>
        <translation>이진 응답, %1바이트%2. 보관하려면 저장…을 사용하세요.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Showing the first %1 of %2. Open in tab or Save… gets the whole response.</source>
        <translation>%2 중 처음 %1을(를) 표시합니다. 전체 응답은 탭에서 열기 또는 저장…을 사용하세요.</translation>
    </message>
    <message>
        <location line="+75"/>
        <source>Binary response: not shown as text. Use Save… to keep it.</source>
        <translation>이진 응답: 텍스트로 표시하지 않습니다. 보관하려면 저장…을 사용하세요.</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The response has no body.</source>
        <translation>응답에 본문이 없습니다.</translation>
    </message>
    <message>
        <location line="+68"/>
        <source>All Files (*)</source>
        <translation>모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 files (*.%2);;All Files (*)</source>
        <translation>%1 파일 (*.%2);;모든 파일 (*)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save Response</source>
        <translation>응답 저장</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Saved %1 bytes to %2</source>
        <translation>%1바이트를 %2에 저장했습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Could not save: %1</source>
        <translation>저장할 수 없습니다: %1</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Import failed</source>
        <translation>가져오기 실패</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Imported from cURL. Press Send to run it.</source>
        <translation>cURL에서 가져왔습니다. 실행하려면 보내기를 누르세요.</translation>
    </message>
    <message>
        <location line="+18"/>
        <source>Copied as cURL. {{variables}} are left unexpanded so tokens are not put on the clipboard.</source>
        <translation>cURL로 복사했습니다. 토큰이 클립보드에 들어가지 않도록 {{variables}}는 확장되지 않은 상태로 유지됩니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copied as cURL.</source>
        <translation>cURL로 복사했습니다.</translation>
    </message>
    <message>
        <location line="+24"/>
        <source>Paste a curl command (bash or Windows cmd). Files (-d @file) are never read, and -k does not turn certificate checks off.</source>
        <translation>curl 명령(bash 또는 Windows cmd)을 붙여넣으세요. 파일(-d @file)은 절대 읽지 않으며, -k는 인증서 검사를 끄지 않습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Import</source>
        <translation>가져오기</translation>
    </message>
    <message>
        <location line="+54"/>
        <source>Loaded from history. Press Send to run it again.</source>
        <translation>기록에서 불러왔습니다. 다시 실행하려면 보내기를 누르세요.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Values marked &lt;redacted&gt; were not saved; fill them in before sending.</source>
        <translation>&lt;redacted&gt;로 표시된 값은 저장되지 않았습니다. 보내기 전에 입력하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>History did not keep this body (too large, or not text); paste it in before sending.</source>
        <translation>기록에 이 본문이 저장되지 않았습니다(너무 크거나 텍스트가 아님). 보내기 전에 붙여넣으세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Ready</source>
        <translation>준비</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Could not clear history: %1</source>
        <translation>기록을 지울 수 없습니다: %1</translation>
    </message>
</context>
<context>
    <name>RustCore</name>
    <message>
        <location filename="../src/rustbridge.cpp" line="+346"/>
        <source>Line and column numbers refer to the text before the fix; Show Diff shows both sides.</source>
        <translation>줄 번호와 열 번호는 수정 전 텍스트를 기준으로 합니다. 차이 보기에서 양쪽을 모두 볼 수 있습니다.</translation>
    </message>
</context>
<context>
    <name>SearchResultsPanel</name>
    <message>
        <location filename="../src/searchresults.cpp" line="+99"/>
        <source>  Search Results</source>
        <translation>  검색 결과</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Close Search Results</source>
        <translation>검색 결과 닫기</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Clear</source>
        <translation>지우기</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Clear all stacked search sessions (and on-disk history)</source>
        <translation>쌓인 모든 검색 세션(및 디스크의 기록) 지우기</translation>
    </message>
    <message>
        <location line="+91"/>
        <source>&amp;Open</source>
        <translation>열기(&amp;O)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>&amp;Copy</source>
        <translation>복사(&amp;C)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy &amp;Path</source>
        <translation>경로 복사(&amp;P)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&amp;Expand all</source>
        <translation>모두 펼치기(&amp;E)</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Co&amp;llapse all</source>
        <translation>모두 접기(&amp;L)</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Select &amp;All</source>
        <translation>모두 선택(&amp;A)</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Clea&amp;r all sessions</source>
        <translation>모든 세션 지우기(&amp;R)</translation>
    </message>
    <message>
        <location line="+171"/>
        <source>Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation>&quot;%1&quot; 검색 — 검색 중… · %2</translation>
    </message>
    <message>
        <location line="+45"/>
        <source>Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation>&quot;%1&quot; 검색 — %2 · %3</translation>
    </message>
    <message>
        <source>Clear &amp;all sessions</source>
        <translation type="vanished">모든 세션 지우기(&amp;A)</translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — searching… · %2</source>
        <extracomment>Search results session row: %1 = search term, %2 = time of day.</extracomment>
        <translation type="vanished">🔎  &quot;%1&quot; 검색 — 검색 중… · %2</translation>
    </message>
    <message>
        <location line="-6"/>
        <source>no hits</source>
        <translation>결과 없음</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>%1 in %2</source>
        <comment>search hit summary: %1 = N hit(s), %2 = M file(s)</comment>
        <translation>%2에서 %1</translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n hit(s)</source>
        <translation>
            <numerusform>%n개 발견</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+1"/>
        <source>%n file(s)</source>
        <translation>
            <numerusform>파일 %n개</numerusform>
        </translation>
    </message>
    <message>
        <source>🔎  Search &quot;%1&quot; — %2 · %3</source>
        <extracomment>Search results session row: %1 = search term, %2 = hit summary, %3 = time of day.</extracomment>
        <translation type="vanished">🔎  &quot;%1&quot; 검색 — %2 · %3</translation>
    </message>
    <message numerus="yes">
        <location line="+24"/>
        <source>  %1 (%n hit(s))</source>
        <extracomment>Search results file row: %1 = file name, %n = number of hits.</extracomment>
        <translation>
            <numerusform>  %1 (%n개 발견)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+30"/>
        <source>  Line %1:	%2</source>
        <extracomment>Search results match row: %1 = line number, %2 = the line&apos;s text.</extracomment>
        <translation>  %1줄:	%2</translation>
    </message>
</context>
<context>
    <name>Shortcuts</name>
    <message>
        <location filename="../src/shortcut_hints.h" line="+117"/>
        <source>%1 or %2</source>
        <extracomment>Two keyboard shortcuts that do the same thing, e.g. &quot;Ctrl+Q or Ctrl+Shift+A&quot;.</extracomment>
        <translation>%1 또는 %2</translation>
    </message>
</context>
<context>
    <name>SqlFmtPanel</name>
    <message>
        <location filename="../src/sqlfmtpanel.cpp" line="-314"/>
        <source>SQL Formatter</source>
        <translation>SQL 포매터</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Dialect:</source>
        <translation>방언:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>UPPERCASE keywords</source>
        <translation>키워드 대문자</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Indent:</source>
        <translation>들여쓰기:</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Format</source>
        <translation>서식 지정</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Claude-style expanded formatting — one column per line, JOINs aligned, WHERE predicates stacked, CASE/WHEN expanded.</source>
        <translation>Claude 스타일의 확장 서식 — 한 줄에 열 하나, JOIN 정렬, WHERE 조건 세로 배치, CASE/WHEN 확장.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Compact</source>
        <translation>간결하게</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Compact / one-line-where-possible. Short queries stay on a single line; long ones break only at major clauses (SELECT / FROM / WHERE / GROUP BY).</source>
        <translation>간결하게 / 가능하면 한 줄로. 짧은 쿼리는 한 줄로 유지하고, 긴 쿼리는 주요 절(SELECT / FROM / WHERE / GROUP BY)에서만 줄을 바꿉니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+445"/>
        <location line="+37"/>
        <source>AI Fix (Ollama)</source>
        <translation>AI 수정 (Ollama)</translation>
    </message>
    <message>
        <location line="-479"/>
        <source>Ask a local LLM to fix SQL syntax errors (preserves intent).</source>
        <translation>로컬 LLM에 SQL 구문 오류 수정을 요청합니다(의도는 유지).</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Copy Output</source>
        <translation>출력 복사</translation>
    </message>
    <message>
        <source>💡 Paste SQL into the panel below, choose dialect, click Format</source>
        <translation type="vanished">💡 아래 패널에 SQL을 붙여넣고 방언을 선택한 다음 서식 지정을 클릭하세요</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Paste SQL into the panel below, choose dialect, click Format</source>
        <translation>아래 패널에 SQL을 붙여넣고 방언을 선택한 다음 서식 지정을 클릭하세요</translation>
    </message>
    <message>
        <location line="+36"/>
        <source>Dialect: %1 — keyword set updated</source>
        <translation>방언: %1 — 키워드 집합을 업데이트했습니다</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Nothing to copy — panel is empty</source>
        <translation>복사할 내용이 없습니다 — 패널이 비어 있습니다</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>✓ Copied %1 chars to clipboard</source>
        <translation>✓ %1자를 클립보드에 복사했습니다</translation>
    </message>
    <message>
        <location line="+124"/>
        <location line="+42"/>
        <location line="+142"/>
        <source>Empty input — paste SQL into the panel below first</source>
        <translation>입력이 비어 있습니다 — 먼저 아래 패널에 SQL을 붙여넣으세요</translation>
    </message>
    <message>
        <location line="-179"/>
        <source>Formatting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>%1자 서식 지정 중(%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Format failed: %1</source>
        <translation>✗ 서식 지정 실패: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Format failed (unknown error)</source>
        <translation>✗ 서식 지정 실패(알 수 없는 오류)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Formatter returned empty output</source>
        <translation>✗ 포매터가 빈 출력을 반환했습니다</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>✓ Formatted — %1 chars, %2 lines</source>
        <translation>✓ 서식 지정 완료 — %1자, %2줄</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Compacting %1 chars (%2)...</source>
        <extracomment>%1 is a character count, %2 the SQL dialect name.</extracomment>
        <translation>%1자 간결하게 정리 중(%2)...</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✗ Compact failed: %1</source>
        <translation>✗ 간결하게 정리 실패: %1</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>✗ Compact failed (unknown error)</source>
        <translation>✗ 간결하게 정리 실패(알 수 없는 오류)</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>✗ Compact formatter returned empty output</source>
        <translation>✗ 간결 포매터가 빈 출력을 반환했습니다</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>✓ Compact — %1 chars, %2 lines</source>
        <translation>✓ 간결하게 정리 완료 — %1자, %2줄</translation>
    </message>
    <message>
        <location line="+122"/>
        <source>Ollama not running — start it: ollama serve</source>
        <translation>Ollama가 실행 중이 아닙니다 — 시작하세요: ollama serve</translation>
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
        <translation>-- Ollama가 실행 중이 아닙니다.
-- 설정:
--   1. 설치:      curl -fsSL https://ollama.com/install.sh | sh
--   2. 모델 받기: ollama pull qwen2.5-coder:7b
--   3. 시작:      ollama serve
--   4. AI 수정을 다시 클릭
</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>No models installed — run: ollama pull qwen2.5-coder:7b</source>
        <translation>설치된 모델이 없습니다 — 실행하세요: ollama pull qwen2.5-coder:7b</translation>
    </message>
    <message>
        <location line="+25"/>
        <source>Calling Ollama (%1)…</source>
        <translation>Ollama 호출 중(%1)…</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>AI Fixing…</source>
        <translation>AI 수정 중…</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>AI Fixing… (%1 chars)</source>
        <translation>AI 수정 중… (%1자)</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix returned empty output — try a different model</source>
        <translation>AI 수정이 빈 출력을 반환했습니다 — 다른 모델을 사용해 보세요</translation>
    </message>
    <message numerus="yes">
        <location line="+25"/>
        <source>Fixed in %1 s with %2 char(s) changed</source>
        <extracomment>%1 is seconds, %2 a signed character delta such as +12 or -3.</extracomment>
        <translation>
            <numerusform>%1초 만에 수정했습니다(%2자 변경)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+9"/>
        <source>AI fix failed: %1</source>
        <translation>AI 수정 실패: %1</translation>
    </message>
</context>
<context>
    <name>SqlNotebookWidget</name>
    <message numerus="yes">
        <location filename="../src/sql_notebook.cpp" line="-537"/>
        <source>... (%n more lines)</source>
        <extracomment>Shown under a cut-off SQL cell preview; %n is the number of hidden lines.</extracomment>
        <translation>
            <numerusform>... (%n줄 더 있음)</numerusform>
        </translation>
    </message>
    <message>
        <location line="+109"/>
        <source>Connection the cells run against</source>
        <translation>셀을 실행할 연결</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Allow writes</source>
        <translation>쓰기 허용</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Let cells run statements that change data. Always on for the temporary scratch databases.</source>
        <translation>셀에서 데이터를 변경하는 문을 실행하도록 허용합니다. 임시 스크래치 데이터베이스에서는 항상 켜져 있습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Run All</source>
        <translation>모두 실행</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Stop</source>
        <translation>중지</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Tip: add -- %% lines to split this file into cells</source>
        <translation>팁: -- %% 줄을 추가하여 이 파일을 셀로 나누세요</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Without -- %% lines, %1 runs the statement under the cursor.</source>
        <translation>-- %% 줄이 없으면 %1은(는) 커서 위치의 문을 실행합니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>No SQL cells yet. Split the file into cells with lines containing -- %%</source>
        <translation>아직 SQL 셀이 없습니다. -- %%가 포함된 줄로 파일을 셀로 나누세요</translation>
    </message>
    <message>
        <source>Timed out after %1 s.</source>
        <translation type="vanished">%1초 후 시간 초과.</translation>
    </message>
    <message>
        <source>Timed out after %1 ms.</source>
        <translation type="vanished">%1ms 후 시간 초과.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>%1 s</source>
        <translation>%1초</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>%1 ms</source>
        <translation>%1ms</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Timed out after %1 before the statement started; the cell did not run.</source>
        <translation>문이 시작되기 전에 %1 후 시간 초과되었습니다. 셀이 실행되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Waited %1 for %2; the cell did not run. Run it again when that has finished.</source>
        <translation>%2을(를) %1 동안 기다렸지만 셀이 실행되지 않았습니다. 그것이 끝나면 다시 실행하세요.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Timed out after %1.</source>
        <translation>%1 후 시간 초과되었습니다.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Scratch (SQLite, temporary)</source>
        <translation>스크래치(SQLite, 임시)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Scratch (DuckDB, temporary)</source>
        <translation>스크래치(DuckDB, 임시)</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>The selected connection no longer exists.</source>
        <translation>선택한 연결이 더 이상 없습니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Could not create a temporary folder for the scratch database.</source>
        <translation>스크래치 데이터베이스용 임시 폴더를 만들 수 없습니다.</translation>
    </message>
    <message>
        <location line="+119"/>
        <source>[%1] Notes</source>
        <translation>[%1] 메모</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>[%1] SQL</source>
        <translation>[%1] SQL 셀</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Run</source>
        <translation>실행</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Run this cell (%1 in the editor; %2 runs and moves to the next cell)</source>
        <translation>이 셀 실행(편집기에서 %1, %2는 실행 후 다음 셀로 이동)</translation>
    </message>
    <message>
        <location line="+57"/>
        <source>Running...</source>
        <translation>실행 중...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Waiting for %1. The cell runs when that has finished.</source>
        <translation>%1을(를) 기다리는 중입니다. 그것이 끝나면 셀이 실행됩니다.</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>(stale: the cell changed since this run) %1</source>
        <translation>(오래됨: 이 실행 이후 셀이 변경됨) %1</translation>
    </message>
    <message>
        <location line="+70"/>
        <location line="+87"/>
        <source>Error: %1</source>
        <translation>오류: %1</translation>
    </message>
    <message>
        <location line="-43"/>
        <source>The database may still finish the query in the background; its result is discarded.</source>
        <translation>데이터베이스가 백그라운드에서 쿼리를 계속 완료할 수 있지만 그 결과는 버려집니다.</translation>
    </message>
    <message numerus="yes">
        <location line="+28"/>
        <source>%n row(s) in %1 ms (truncated: showing the first %2 rows)</source>
        <translation>
            <numerusform>%1ms 동안 %n개 행(잘림: 처음 %2개 행 표시)</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location line="+2"/>
        <source>%n row(s) in %1 ms</source>
        <translation>
            <numerusform>%1ms 동안 %n개 행</numerusform>
        </translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Done in %1 ms</source>
        <translation>%1ms 만에 완료</translation>
    </message>
    <message>
        <location line="+6"/>
        <location line="+101"/>
        <source>Stopped.</source>
        <translation>중지됨.</translation>
    </message>
    <message>
        <location line="-99"/>
        <source>Error: read-only connection. This statement changes data or is not a single statement; tick &quot;Allow writes&quot; to run it.</source>
        <translation>오류: 읽기 전용 연결입니다. 이 문은 데이터를 변경하거나 단일 문이 아닙니다. 실행하려면 &quot;쓰기 허용&quot;을 선택하세요.</translation>
    </message>
    <message>
        <location line="+72"/>
        <source>Statement at line %1: </source>
        <translation>%1줄의 문: </translation>
    </message>
</context>
<context>
    <name>TabManager</name>
    <message>
        <location filename="../src/tabmanager.cpp" line="+147"/>
        <source>Close</source>
        <translation>닫기</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Close Multiple</source>
        <translation>여러 개 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All BUT This</source>
        <translation>이 탭 외에 모두 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Left</source>
        <translation>왼쪽 탭 모두 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All to the Right</source>
        <translation>오른쪽 탭 모두 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close All</source>
        <translation>모두 닫기</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As...</source>
        <translation>다른 이름으로 저장...</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Rename...</source>
        <translation>이름 바꾸기...</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Copy Full Path</source>
        <translation>전체 경로 복사</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Filename</source>
        <translation>파일 이름 복사</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Copy Directory Path</source>
        <translation>디렉터리 경로 복사</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Open Containing Folder</source>
        <translation>포함 폴더 열기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Open Terminal Here</source>
        <translation>여기에서 터미널 열기</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>Read-Only</source>
        <translation>읽기 전용</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Apply Color to Tab</source>
        <translation>탭에 색 적용</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Red</source>
        <translation>빨간색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Orange</source>
        <translation>주황색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Yellow</source>
        <translation>노란색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Green</source>
        <translation>녹색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Blue</source>
        <translation>파란색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Purple</source>
        <translation>보라색</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pink</source>
        <translation>분홍색</translation>
    </message>
    <message>
        <location line="+14"/>
        <source>Custom Color...</source>
        <translation>사용자 지정 색...</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Pick Tab Color</source>
        <translation>탭 색 선택</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Remove Color</source>
        <translation>색 제거</translation>
    </message>
</context>
<context>
    <name>TerminalWidget</name>
    <message>
        <location filename="../src/terminal.cpp" line="+344"/>
        <source>Terminal</source>
        <translation>터미널</translation>
    </message>
    <message>
        <location line="+465"/>
        <source>Type a command and press Enter…</source>
        <translation>명령을 입력하고 Enter 키를 누르세요…</translation>
    </message>
    <message>
        <location line="-426"/>
        <source>Stop</source>
        <translation>중지</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Terminate the running command</source>
        <translation>실행 중인 명령 종료</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Copy Output</source>
        <translation>출력 복사</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Copy everything this terminal has printed</source>
        <translation>이 터미널에 출력된 내용을 모두 복사</translation>
    </message>
    <message>
        <location line="+42"/>
        <source>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[exit %1]&lt;/span&gt;&lt;br&gt;</source>
        <translation>&lt;br&gt;&lt;span style=&apos;color:#808080;&apos;&gt;[종료 코드 %1]&lt;/span&gt;&lt;br&gt;</translation>
    </message>
    <message>
        <location line="+23"/>
        <source>Terminal — %1</source>
        <translation>터미널 — %1</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Notepatra Terminal&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;Notepatra 터미널&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Shell: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;셸: &lt;b&gt;%1&lt;/b&gt; &amp;nbsp; · &amp;nbsp; %2&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>&lt;span style=&apos;color:#808080;&apos;&gt;Type commands below. cd, clear, and any %1 syntax work.&lt;/span&gt;
</source>
        <extracomment>%1 = shell name (bash, zsh, pwsh...); &quot;cd&quot; and &quot;clear&quot; are commands, keep them</extracomment>
        <translation>&lt;span style=&apos;color:#808080;&apos;&gt;아래에 명령을 입력하세요. cd, clear 및 모든 %1 구문이 동작합니다.&lt;/span&gt;
</translation>
    </message>
    <message>
        <location line="+125"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: No such directory&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cd: %1: 해당 디렉터리가 없습니다&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is interactive — opening in a system console window.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt;은(는) 대화형 명령입니다 — 시스템 콘솔 창에서 엽니다.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;Could not start cmd.exe.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;cmd.exe를 시작할 수 없습니다.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;`script` not found — install util-linux to run interactive CLIs inline.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;`script`를 찾을 수 없습니다 — 대화형 CLI를 인라인으로 실행하려면 util-linux를 설치하세요.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+32"/>
        <source>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 running — type below to send input, press Stop to end it&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#4EC9B0;&apos;&gt;▶ %1 실행 중 — 입력을 보내려면 아래에 입력하고, 끝내려면 중지를 누르세요&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt; is a fullscreen TTY app — opening in your system terminal.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F2C14E;&apos;&gt;⚠ &lt;b&gt;%1&lt;/b&gt;은(는) 전체 화면 TTY 앱입니다 — 시스템 터미널에서 엽니다.&lt;/span&gt;</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>&lt;span style=&apos;color:#F44747;&apos;&gt;No terminal emulator found on PATH.&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#F44747;&apos;&gt;PATH에서 터미널 에뮬레이터를 찾을 수 없습니다.&lt;/span&gt;</translation>
    </message>
</context>
<context>
    <name>TypingComposer</name>
    <message>
        <location filename="../src/typing_composer.cpp" line="+269"/>
        <source>You are typing:</source>
        <extracomment>Typing popup header, followed by the Latin letters typed so far.</extracomment>
        <translation>입력 중:</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>Space: pick  ·  Up/Down: choose  ·  Esc: keep Latin</source>
        <extracomment>Typing popup footer: the keys that choose a candidate.</extracomment>
        <translation>Space: 입력  ·  위/아래: 선택  ·  Esc: 라틴 문자 유지</translation>
    </message>
</context>
<context>
    <name>Updater</name>
    <message>
        <location filename="../src/updater.cpp" line="+339"/>
        <source>Downloading — %1 / %2 MB</source>
        <translation>다운로드 중 — %1 / %2 MB</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Downloading — %1 MB</source>
        <translation>다운로드 중 — %1 MB</translation>
    </message>
    <message>
        <location line="+53"/>
        <source>Launch Installer</source>
        <translation>설치 프로그램 실행</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not launch the installer:
%1

The file has been downloaded and verified. You can run it manually.</source>
        <translation>설치 프로그램을 실행할 수 없습니다:
%1

파일은 다운로드되고 검증되었습니다. 직접 실행할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Open DMG</source>
        <translation>DMG 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not open the disk image.
It has been downloaded to:
%1</source>
        <translation>디스크 이미지를 열 수 없습니다.
다음 위치에 다운로드되었습니다:
%1</translation>
    </message>
    <message>
        <location line="+40"/>
        <source>Notepatra could not tell how this copy was installed, so it will not guess which installer to use.</source>
        <translation>Notepatra가 이 사본의 설치 방식을 알 수 없으므로 사용할 설치 프로그램을 추측하지 않습니다.</translation>
    </message>
    <message>
        <location line="+4"/>
        <source>This release has no %1 download, the kind of install this copy came from. Notepatra will not switch it to a different kind of install.</source>
        <translation>이 릴리스에는 이 사본의 설치 방식인 %1 다운로드가 없습니다. Notepatra는 다른 설치 방식으로 전환하지 않습니다.</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>No installer matching your platform was found in this release.</source>
        <translation>이 릴리스에서 플랫폼에 맞는 설치 프로그램을 찾을 수 없습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+21"/>
        <location line="+13"/>
        <source>Update</source>
        <translation>업데이트</translation>
    </message>
    <message>
        <location line="-33"/>
        <source>%1 Opening the release page so you can pick a download manually.

Your current installation is untouched.</source>
        <translation>%1 다운로드를 직접 선택할 수 있도록 릴리스 페이지를 엽니다.

현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>This release does not publish a SHA256SUMS file, so we cannot verify the download. Opening the release page so you can download + verify manually.

Your current installation is untouched.</source>
        <translation>이 릴리스는 SHA256SUMS 파일을 게시하지 않으므로 다운로드를 검증할 수 없습니다. 직접 다운로드하고 검증할 수 있도록 릴리스 페이지를 엽니다.

현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Could not locate a writable Downloads folder. Aborting.

Your current installation is untouched.</source>
        <translation>쓰기 가능한 다운로드 폴더를 찾을 수 없습니다. 중단합니다.

현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Downloading Notepatra %1</source>
        <translation>Notepatra %1 다운로드 중</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Starting download…</source>
        <translation>다운로드 시작 중…</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Cancel</source>
        <translation>취소</translation>
    </message>
    <message>
        <location line="+19"/>
        <source>Download Failed</source>
        <translation>다운로드 실패</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download did not complete. Your current installation is untouched.

You can try again later.</source>
        <translation>다운로드가 완료되지 않았습니다. 현재 설치는 변경되지 않았습니다.

나중에 다시 시도할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Verifying checksum…</source>
        <translation>체크섬 검증 중…</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Checksum Unreachable</source>
        <translation>체크섬에 연결할 수 없음</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not download the SHA256SUMS file. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>SHA256SUMS 파일을 다운로드할 수 없습니다. 검증되지 않은 다운로드는 설치하지 않습니다.

현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+17"/>
        <source>Checksum Missing</source>
        <translation>체크섬 없음</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The SHA256SUMS file does not list %1. Refusing to install an unverified download.

Your current installation is untouched.</source>
        <translation>SHA256SUMS 파일에 %1이(가) 없습니다. 검증되지 않은 다운로드는 설치하지 않습니다.

현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Checksum Mismatch</source>
        <translation>체크섬 불일치</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The download does not match the expected SHA-256. It may have been corrupted in transit.

Expected: %1
Actual:&amp;nbsp;&amp;nbsp; %2

The download has been deleted. Your current installation is untouched.</source>
        <translation>다운로드가 예상 SHA-256과 일치하지 않습니다. 전송 중에 손상되었을 수 있습니다.

예상: %1
실제:&amp;nbsp;&amp;nbsp; %2

다운로드를 삭제했습니다. 현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Verifying signature…</source>
        <translation>서명 검증 중…</translation>
    </message>
    <message>
        <location line="+29"/>
        <source>Signature Verification Failed</source>
        <translation>서명 검증 실패</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>&lt;b&gt;Cosign signature verification failed.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The downloaded file (&lt;code&gt;%1&lt;/code&gt;) does not appear to be a legitimate signed build of Notepatra %2. Refusing to install.&lt;br&gt;&lt;br&gt;The download has been deleted. Your current installation is untouched.&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign stderr: %3&lt;/small&gt;</source>
        <translation>&lt;b&gt;Cosign 서명 검증에 실패했습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;다운로드한 파일(&lt;code&gt;%1&lt;/code&gt;)은 정상적으로 서명된 Notepatra %2 빌드가 아닌 것 같습니다. 설치하지 않습니다.&lt;br&gt;&lt;br&gt;다운로드를 삭제했습니다. 현재 설치는 변경되지 않았습니다.&lt;br&gt;&lt;br&gt;&lt;small&gt;cosign stderr: %3&lt;/small&gt;</translation>
    </message>
    <message>
        <location line="+37"/>
        <source>Rename Failed</source>
        <translation>이름 바꾸기 실패</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Could not finalize the download file. Your current installation is untouched.</source>
        <translation>다운로드 파일을 마무리할 수 없습니다. 현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder. Close Notepatra, then unpack the zip over the folder this copy runs from:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;Your current installation is untouched until you do.</source>
        <translation>&lt;b&gt;다운로드가 검증되었습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1을(를) 다운로드 폴더에 저장했습니다:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;폴더를 엽니다. Notepatra를 닫은 다음, 이 사본이 실행되는 폴더에 zip의 압축을 풀어 덮어쓰세요:&lt;br&gt;&lt;code&gt;%3&lt;/code&gt;&lt;br&gt;&lt;br&gt;그렇게 하기 전까지 현재 설치는 변경되지 않습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 is ready to install.&lt;br&gt;&lt;br&gt;&lt;b&gt;This running copy of Notepatra will close now&lt;/b&gt; so the installer can replace it — otherwise Windows will refuse with &amp;ldquo;app already running.&amp;rdquo; Make sure you&apos;ve saved any open files before continuing.&lt;br&gt;&lt;br&gt;The installer launches immediately after; Windows will ask for permission — accept it to complete the install.</source>
        <translation>&lt;b&gt;다운로드가 검증되었습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1을(를) 설치할 준비가 되었습니다.&lt;br&gt;&lt;br&gt;&lt;b&gt;실행 중인 Notepatra가 지금 닫힙니다&lt;/b&gt;. 설치 프로그램이 이를 교체할 수 있도록 하기 위해서이며, 그렇지 않으면 Windows가 &amp;ldquo;앱이 이미 실행 중&amp;rdquo;이라며 거부합니다. 계속하기 전에 열린 파일을 모두 저장했는지 확인하세요.&lt;br&gt;&lt;br&gt;설치 프로그램은 바로 실행됩니다. Windows에서 권한을 요청하면 수락하여 설치를 완료하세요.</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;The Notepatra %1 disk image will open in Finder. Drag Notepatra.app into your Applications folder to replace the current version.&lt;br&gt;&lt;br&gt;Your current installation is untouched until you drop the new one in.</source>
        <translation>&lt;b&gt;다운로드가 검증되었습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 디스크 이미지가 Finder에서 열립니다. 현재 버전을 교체하려면 Notepatra.app을 응용 프로그램 폴더로 끌어 놓으세요.&lt;br&gt;&lt;br&gt;새 버전을 넣기 전까지 현재 설치는 변경되지 않습니다.</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can move the new AppImage into place (e.g. replace your existing &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; or wherever you keep it). Don&apos;t forget &lt;code&gt;chmod +x&lt;/code&gt; if your file manager strips the executable bit. Your current installation is untouched.</source>
        <translation>&lt;b&gt;다운로드가 검증되었습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1을(를) 다운로드 폴더에 저장했습니다:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;새 AppImage를 원하는 위치로 옮길 수 있도록 폴더를 엽니다(예: 기존 &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; 또는 보관하는 위치의 파일 교체). 파일 관리자가 실행 권한을 제거하면 &lt;code&gt;chmod +x&lt;/code&gt;를 잊지 마세요. 현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can extract the tarball and replace the existing &lt;code&gt;notepatra&lt;/code&gt; binary (typically &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt; if you used the install script, or &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt; for a system-wide install). Example: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. Your current installation is untouched.</source>
        <extracomment>%1 = version tag, %2 = downloaded file path, %3 = downloaded file name.</extracomment>
        <translation>&lt;b&gt;다운로드가 검증되었습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1을(를) 다운로드 폴더에 저장했습니다:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;tarball의 압축을 풀고 기존 &lt;code&gt;notepatra&lt;/code&gt; 바이너리(설치 스크립트를 사용했다면 보통 &lt;code&gt;~/.local/bin/notepatra&lt;/code&gt;, 시스템 전체 설치는 &lt;code&gt;/usr/local/bin/notepatra&lt;/code&gt;)를 교체할 수 있도록 폴더를 엽니다. 예: &lt;code&gt;tar xzf %3 &amp;amp;&amp;amp; mv notepatra ~/.local/bin/&lt;/code&gt;. 현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>&lt;b&gt;Download verified.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1 has been saved to your Downloads folder:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;We&apos;ll open the folder so you can open the downloaded file and replace your current Notepatra installation with its contents. Your current installation is untouched.</source>
        <translation>&lt;b&gt;다운로드가 검증되었습니다.&lt;/b&gt;&lt;br&gt;&lt;br&gt;Notepatra %1을(를) 다운로드 폴더에 저장했습니다:&lt;br&gt;&lt;code&gt;%2&lt;/code&gt;&lt;br&gt;&lt;br&gt;다운로드한 파일을 열어 그 내용으로 현재 Notepatra 설치를 교체할 수 있도록 폴더를 엽니다. 현재 설치는 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Ready to Install</source>
        <translation>설치 준비 완료</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>Close Notepatra &amp;&amp; Install</source>
        <translation>Notepatra 닫기 &amp;&amp; 설치</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Continue</source>
        <translation>계속</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Keep file, do it later</source>
        <translation>파일 보관, 나중에 하기</translation>
    </message>
</context>
<context>
    <name>VegaChartRenderer</name>
    <message>
        <location filename="../src/charts/vega_chart_renderer.cpp" line="+235"/>
        <source>WebEngine page failed to load</source>
        <translation>WebEngine 페이지를 불러오지 못했습니다</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Web view not initialised</source>
        <translation>웹 보기가 초기화되지 않았습니다</translation>
    </message>
    <message>
        <location line="+217"/>
        <source>Inline Vega-Lite charts aren&apos;t available in the macOS build</source>
        <translation>macOS 빌드에서는 인라인 Vega-Lite 차트를 사용할 수 없습니다</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Inline Vega-Lite charts need the Full build (Linux / Windows)</source>
        <translation>인라인 Vega-Lite 차트에는 Full 빌드(Linux / Windows)가 필요합니다</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use the View JSON instead button, or a native ```chart block — those render on every platform.</source>
        <translation>macOS에서는 인라인 Vega-Lite 차트를 사용할 수 없습니다(Apple Silicon용 Qt5 WebEngine 없음). 대신 JSON 보기 버튼이나 네이티브 ```chart 블록을 사용하세요 — 이들은 모든 플랫폼에서 표시됩니다.</translation>
    </message>
    <message>
        <source>Inline Vega-Lite charts aren&apos;t available on macOS (no Apple-Silicon Qt5 WebEngine). Use View JSON, or a native ```chart block — those render on every platform.</source>
        <translation type="vanished">macOS에서는 인라인 Vega-Lite 차트를 사용할 수 없습니다(Apple Silicon용 Qt5 WebEngine 없음). JSON 보기나 네이티브 ```chart 블록을 사용하세요 — 이들은 모든 플랫폼에서 표시됩니다.</translation>
    </message>
    <message>
        <location line="+6"/>
        <source>Available in the Full build (Linux &amp; Windows) — swap your Lite binary for the Full download to render charts.</source>
        <translation>Full 빌드(Linux 및 Windows)에서 사용할 수 있습니다 — 차트를 렌더링하려면 Lite 바이너리를 Full 다운로드로 교체하세요.</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>Install charts pack</source>
        <translation>차트 팩 설치</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>View JSON instead</source>
        <translation>대신 JSON 보기</translation>
    </message>
    <message>
        <location line="+13"/>
        <source>JSON shown below</source>
        <translation>아래에 JSON 표시됨</translation>
    </message>
</context>
<context>
    <name>VirtualKeyboard</name>
    <message>
        <location filename="../src/vkeyboard.cpp" line="+264"/>
        <source>Keys</source>
        <translation>키</translation>
    </message>
    <message>
        <location line="+63"/>
        <location line="+46"/>
        <source>Quick insert:</source>
        <translation>빠른 삽입:</translation>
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
        <translation>화상 키보드</translation>
    </message>
    <message>
        <location line="-1019"/>
        <source>Drag to move · resize from the corner</source>
        <translation>끌어서 이동 · 모서리에서 크기 조정</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Transparent</source>
        <translation>투명</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Let the editor show through the floating keyboard</source>
        <translation>떠 있는 키보드 너머로 편집기가 보이게 하기</translation>
    </message>
    <message>
        <location line="+7"/>
        <location line="+1"/>
        <source>Opacity</source>
        <translation>불투명도</translation>
    </message>
    <message>
        <location line="+22"/>
        <source>Layout</source>
        <translation>자판 배열</translation>
    </message>
    <message>
        <location line="+11"/>
        <source>Click with the mouse</source>
        <translation>마우스로 클릭</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Type on your keyboard</source>
        <translation>키보드로 입력</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Each key you press on your own keyboard types the key in the same place on this layout. Shortcuts with Ctrl, Alt or Cmd work as usual.</source>
        <translation>사용 중인 키보드에서 누른 키는 이 배열의 같은 위치에 있는 키로 입력됩니다. Ctrl, Alt 또는 Cmd를 사용하는 바로 가기 키는 평소처럼 작동합니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <location line="+1"/>
        <source>Close the keyboard</source>
        <translation>키보드 닫기</translation>
    </message>
    <message>
        <location line="+247"/>
        <source>Float</source>
        <translation>띄우기</translation>
    </message>
    <message>
        <location line="+0"/>
        <source>Dock at bottom</source>
        <translation>아래쪽에 도킹</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Undock into a window you can move</source>
        <translation>도킹을 해제하여 이동할 수 있는 창으로 만들기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Dock the keyboard at the bottom of the window</source>
        <translation>키보드를 창 아래쪽에 도킹</translation>
    </message>
    <message>
        <location line="+161"/>
        <source>Key pressed: %1</source>
        <translation>누른 키: %1</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>Click a text field first</source>
        <translation>먼저 텍스트 필드를 클릭하세요</translation>
    </message>
    <message>
        <location line="+384"/>
        <source>On-Screen Keyboard (%1)</source>
        <extracomment>Tooltip of the keyboard button in the status bar and in dialogs; %1 = its shortcut.</extracomment>
        <translation>화상 키보드 (%1)</translation>
    </message>
</context>
<context>
    <name>WelcomeWidget</name>
    <message>
        <location filename="../src/welcome.cpp" line="+239"/>
        <source>Welcome to Notepatra</source>
        <translation>Notepatra에 오신 것을 환영합니다</translation>
    </message>
    <message>
        <location line="+8"/>
        <source>A native C++/Rust code editor with local-first AI (cloud-optional). Built for the AI era — free forever, no telemetry, no mandatory API key*.</source>
        <translation>로컬 우선 AI(클라우드는 선택 사항)를 갖춘 네이티브 C++/Rust 코드 편집기. AI 시대를 위해 만들었습니다 — 영원히 무료, 원격 분석 없음, 필수 API 키 없음*.</translation>
    </message>
    <message>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) via Settings → AI; those requests leave your machine if you do.</source>
        <translation type="vanished">* 설정 → AI에서 클라우드 LLM(OpenAI / OpenRouter 등)을 선택적으로 사용할 수 있으며, 이 경우 해당 요청은 컴퓨터 밖으로 전송됩니다.</translation>
    </message>
    <message>
        <location line="+15"/>
        <source>* You can opt into cloud LLMs (OpenAI / OpenRouter / etc.) in the AI panel; those requests leave your machine if you do.</source>
        <translation>* AI 패널에서 클라우드 LLM(OpenAI / OpenRouter 등)을 선택적으로 사용할 수 있으며, 이 경우 해당 요청은 컴퓨터 밖으로 전송됩니다.</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>  New file</source>
        <translation>  새 파일</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open file…</source>
        <translation>  파일 열기…</translation>
    </message>
    <message>
        <location line="+5"/>
        <source>  Open folder…</source>
        <translation>  폴더 열기…</translation>
    </message>
    <message>
        <location line="+21"/>
        <source>Recent files</source>
        <translation>최근 파일</translation>
    </message>
    <message>
        <location line="+107"/>
        <source>Everything built-in — no plugins to install</source>
        <translation>모두 기본 제공 — 설치할 플러그인 없음</translation>
    </message>
    <message>
        <location line="+27"/>
        <source>Project Search (%1)</source>
        <translation>프로젝트 검색 (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Lightning-fast recursive search across file names AND contents. Any size, any language. Exact line:col coordinates — double-click a match to jump the caret to the exact character.</source>
        <translation>파일 이름과 내용을 번개처럼 빠르게 재귀 검색합니다. 크기와 언어에 상관없습니다. 정확한 줄:열 좌표 — 일치 항목을 두 번 클릭하면 캐럿이 정확한 문자로 이동합니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+117"/>
        <source>AI Assistant</source>
        <translation>AI 어시스턴트</translation>
    </message>
    <message>
        <location line="-116"/>
        <source>Local-first AI — Ollama · llama.cpp (GGUF) · LM Studio · any OpenAI-compatible server. Cloud backends optional: OpenRouter, OpenAI, Azure, Ollama Cloud. Explain · Find Bugs · Refactor · Tests. Zero telemetry.</source>
        <translation>로컬 우선 AI — Ollama · llama.cpp (GGUF) · LM Studio · 모든 OpenAI 호환 서버. 클라우드 백엔드는 선택 사항: OpenRouter, OpenAI, Azure, Ollama Cloud. 설명 · 버그 찾기 · 리팩터링 · 테스트. 원격 분석 없음.</translation>
    </message>
    <message>
        <location line="+2"/>
        <location line="+115"/>
        <source>Terminal</source>
        <translation>터미널</translation>
    </message>
    <message>
        <location line="-114"/>
        <source>Built-in shell tab. Run git, npm, make, cargo — without leaving the editor.</source>
        <translation>기본 제공 셸 탭. 편집기를 떠나지 않고 git, npm, make, cargo를 실행하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Compare</source>
        <translation>비교</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Word-level diff with red/green intra-line highlighting. Pick any two tabs or any file on disk.</source>
        <translation>줄 내부를 빨간색/녹색으로 강조하는 단어 수준 diff. 두 탭이나 디스크의 아무 파일이나 선택하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>JSON Tools</source>
        <translation>JSON 도구</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format · Minify · Fix + Format · AI Fix. Fixes trailing commas, unquoted keys, single quotes; says where anything else is wrong.</source>
        <translation>서식 지정 · 압축 · 수정 + 서식 지정 · AI 수정. 후행 쉼표, 따옴표 없는 키, 작은따옴표를 수정하며, 그 밖의 문제는 위치를 알려 줍니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>HTML Tools</source>
        <translation>HTML 도구</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Format with configurable indent, minify, check structure, AI Fix suggestions.</source>
        <translation>들여쓰기를 설정할 수 있는 서식 지정, 압축, 구조 검사, AI 수정 제안.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>SQL Formatter</source>
        <translation>SQL 포매터</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. UPPERCASE/lowercase keywords, custom indent.</source>
        <translation>T-SQL · PL/SQL · MySQL · PostgreSQL · SQLite. 대문자/소문자 키워드, 사용자 지정 들여쓰기.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Bracket Tools</source>
        <translation>괄호 도구</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Checks for mismatched brackets / braces / parens. Auto-fix + AI Fix for anything the parser can&apos;t repair.</source>
        <translation>짝이 맞지 않는 대괄호 / 중괄호 / 소괄호를 검사합니다. 자동 수정 + 파서가 복구할 수 없는 부분은 AI 수정.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>REST Client</source>
        <translation>REST 클라이언트</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Built-in HTTP request tester. Pretty-prints JSON responses. Import curl commands.</source>
        <translation>기본 제공 HTTP 요청 테스터. JSON 응답을 보기 좋게 정리합니다. curl 명령을 가져올 수 있습니다.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Noter (%1)</source>
        <translation>Noter — 회의 노트 (%1)</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Meeting notes. AI Extract pulls a summary + action items; reminders fire while Notepatra runs (Noter tab not required), all in a central Reminders list. Local-first, no bots.</source>
        <translation>회의 노트. AI 추출이 요약 + 작업 항목을 뽑아내며, 미리 알림은 Notepatra가 실행 중일 때 울리고(Noter 탭 불필요) 모두 중앙 미리 알림 목록에 모입니다. 로컬 우선, 봇 없음.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Password Generator</source>
        <translation>비밀번호 생성기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Random passwords, word passphrases and SSH key pairs (Ed25519 / ECDSA / RSA) from the OS random source, with a real entropy readout. Fully offline · nothing written to disk unless you save a key · the clipboard clears itself after 30 seconds.</source>
        <translation>운영 체제의 난수 소스로 만드는 임의 비밀번호, 단어 암호 문구, SSH 키 쌍(Ed25519 / ECDSA / RSA)과 실제 엔트로피 표시. 완전한 오프라인 · 키를 저장하지 않는 한 디스크에 아무것도 기록되지 않음 · 30초 후 클립보드가 자동으로 지워짐.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Preview Pane (%1)</source>
        <translation>미리 보기 창 (%1)</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Live Markdown and HTML preview beside the editor, a read-only Jupyter .ipynb viewer, and SQL notebook cells (split on &quot;-- %%&quot; lines) you run one at a time with %1.</source>
        <extracomment>%1 = a keyboard shortcut; &quot;-- %%&quot; is literal SQL notebook cell syntax, keep it.</extracomment>
        <translation>편집기 옆의 실시간 Markdown 및 HTML 미리 보기, 읽기 전용 Jupyter .ipynb 뷰어, 그리고 %1(으)로 하나씩 실행하는 SQL 노트북 셀(&quot;-- %%&quot; 줄로 나뉨).</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Data Analyst</source>
        <translation>데이터 분석가</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>The Data mode of the AI dock: ask about your CSV files and saved database connections in plain words and get answers with charts inline. Add sources with Manage Connections…</source>
        <translation>AI 도크의 데이터 모드: CSV 파일과 저장된 데이터베이스 연결에 대해 평범한 말로 질문하면 차트가 포함된 답변을 인라인으로 받을 수 있습니다. 연결 관리…에서 데이터 원본을 추가하세요.</translation>
    </message>
    <message>
        <location line="+2"/>
        <source>Diagram</source>
        <translation>다이어그램</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Write flow charts, ER diagrams and system designs as .npd text with a live canvas beside it. AI Generate, Mermaid import, PNG and PDF export. Tools › Diagram.</source>
        <translation>순서도, ER 다이어그램, 시스템 설계를 .npd 텍스트로 작성하고 옆에서 실시간 캔버스로 확인하세요. AI 생성, Mermaid 가져오기, PNG 및 PDF 내보내기. 도구 › 다이어그램.</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>The notepatra-mcp sidecar lets Claude Desktop and other MCP clients read and edit your open tabs, local only. Every write waits for your Approve in this window. Click for the setup guide.</source>
        <translation>notepatra-mcp 사이드카를 사용하면 Claude Desktop 및 기타 MCP 클라이언트가 열린 탭을 읽고 편집할 수 있습니다(로컬 전용). 모든 쓰기는 이 창에서 승인할 때까지 대기합니다. 설정 가이드를 보려면 클릭하세요.</translation>
    </message>
    <message>
        <location line="+47"/>
        <source>Essential keyboard shortcuts</source>
        <translation>필수 바로 가기 키</translation>
    </message>
    <message>
        <location line="+16"/>
        <source>New file</source>
        <translation>새 파일</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Open file</source>
        <translation>파일 열기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save</source>
        <translation>저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save As…</source>
        <translation>다른 이름으로 저장…</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Save All</source>
        <translation>모두 저장</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Close tab</source>
        <translation>탭 닫기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find</source>
        <translation>찾기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Replace</source>
        <translation>바꾸기</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Go to line</source>
        <translation>줄로 이동</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Duplicate line</source>
        <translation>줄 복제</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Toggle comment</source>
        <translation>주석 전환</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Jump to matching brace</source>
        <translation>짝이 맞는 괄호로 이동</translation>
    </message>
    <message>
        <location line="+1"/>
        <source>Find next / previous</source>
        <translation>다음 / 이전 찾기</translation>
    </message>
    <message>
        <location line="+3"/>
        <source>Fold all</source>
        <translation>모두 접기</translation>
    </message>
    <message>
        <location line="+44"/>
        <source>Tip: run &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt; for a local AI Assistant. With Ollama, your code stays on your machine. Cloud backends (OpenAI, OpenRouter, Azure, Ollama Cloud) are available too — opt-in.</source>
        <translation>팁: 로컬 AI 어시스턴트를 사용하려면 &lt;code&gt;ollama pull qwen2.5-coder:3b&lt;/code&gt;를 실행하세요. Ollama를 사용하면 코드가 컴퓨터 밖으로 나가지 않습니다. 클라우드 백엔드(OpenAI, OpenRouter, Azure, Ollama Cloud)도 선택적으로 사용할 수 있습니다.</translation>
    </message>
    <message>
        <location line="+9"/>
        <source>Don&apos;t show this tab on startup</source>
        <translation>시작할 때 이 탭 표시 안 함</translation>
    </message>
</context>
<context>
    <name>main</name>
    <message>
        <location filename="../src/main.cpp" line="+592"/>
        <source>Another Notepatra is running but not responding — opened a temporary window; your saved session is untouched.</source>
        <translation>다른 Notepatra가 실행 중이지만 응답하지 않습니다 — 임시 창을 열었습니다. 저장된 세션은 변경되지 않았습니다.</translation>
    </message>
    <message>
        <location line="+7"/>
        <source>Notepatra closed unexpectedly last time.</source>
        <translation>지난번에 Notepatra가 예기치 않게 종료되었습니다.</translation>
    </message>
    <message>
        <location line="+10"/>
        <source>Could not open: %1 (not found or not a file)</source>
        <extracomment>%1 is a comma-separated list of the file paths given on the command line</extracomment>
        <translation>열 수 없음: %1 (찾을 수 없거나 파일이 아님)</translation>
    </message>
</context>
</TS>
