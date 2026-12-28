cmake_minimum_required(VERSION 3.16)
project(Notepatra VERSION 0.1.141 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)   # compile .qrc in target SOURCES (icons/vega/diagram render layer)
option(BUILD_TESTING "Build Notepatra regression tests" OFF)
option(BUILD_LEXER_TEST "Backward-compatible alias for BUILD_TESTING" OFF)
# v0.1.64 — Lite mode by default. The bare binary stays ~9 MB and the
# Vega-Lite renderer shows a "Charts Pack required" prompt with manual-
# install docs (auto-installer ships v0.1.65). Pass
# -DNOTEPATRA_WITH_WEBENGINE=ON at configure time for a "full" build that
# bundles QtWebEngine and renders charts inline.
#
# This mirrors DuckDB's extension philosophy: tiny core, optional heavy
# bits installed on demand. Keeps download / launch / disk footprint
# small for users who don't need charts.
option(NOTEPATRA_WITH_WEBENGINE "Bundle QtWebEngine for inline Vega-Lite chart rendering (full-mode build)" OFF)

# v0.1.107 — Full-flavor umbrella. Turns on the heavy opt-in features:
# WebEngine (inline Vega-Lite charts, WHERE the Qt module is available) and
# the DuckDB engine. The default (Lite) build has neither. On macOS, Homebrew
# qt@5 no longer ships QtWebEngine, so a Full macOS build gets DuckDB only and
# the WebEngine probe below downgrades to a stub — that is expected and fine.
option(NOTEPATRA_FULL "Full flavor: WebEngine charts (where available) + DuckDB engine" OFF)
if(NOTEPATRA_FULL)
    set(NOTEPATRA_WITH_WEBENGINE ON)
endif()

# v0.1.72 — Cloud-free build variant. When ON, the binary physically
# refuses to talk to any non-private network destination (i.e. anything
# that's not localhost / 127.x / [::1] / 10.x / 172.16-31.x / 192.168.x /
# *.local / *.lan / unix sockets). The cloud-URL paste UI is also
# stripped so the user can't even type api.openai.com — there's no path
# from the binary to a public LLM endpoint.
#
# Shipped as the `notepatra-local-ai` .deb for regulated industries,
# air-gapped fleets, data-sovereignty compliance.  Ollama / llama.cpp /
# LM Studio / Jan / self-hosted Ollama on the LAN all continue to work.
option(NOTEPATRA_NO_CLOUD "Build cloud-free variant — block all non-private LLM endpoints" OFF)
if(NOTEPATRA_NO_CLOUD)
    add_compile_definitions(NOTEPATRA_NO_CLOUD=1)
    message(STATUS "Building cloud-free variant: public LLM endpoints will be refused at runtime")
endif()

# Sanitizers for the crash-hunt CI job, e.g. -DNOTEPATRA_SANITIZE=address,undefined.
set(NOTEPATRA_SANITIZE "" CACHE STRING "Sanitizers for a GCC/Clang test build (e.g. address,undefined); empty = off")
if(NOTEPATRA_SANITIZE)
    if(MSVC)
        message(FATAL_ERROR "NOTEPATRA_SANITIZE needs GCC or Clang")
    endif()
    add_compile_options(-fsanitize=${NOTEPATRA_SANITIZE} -fno-omit-frame-pointer -fno-sanitize-recover=all)
    add_link_options(-fsanitize=${NOTEPATRA_SANITIZE})
    message(STATUS "Sanitizers: ${NOTEPATRA_SANITIZE}")
endif()

if(BUILD_TESTING OR BUILD_LEXER_TEST)
    enable_testing()
    set(NOTEPATRA_BUILD_TESTS ON)
else()
    set(NOTEPATRA_BUILD_TESTS OFF)
endif()

# Use the dynamic CRT (/MD) on Windows MSVC, matching Qt5 from install-qt-action.
# Mixing /MT (static CRT) with /MD-built Qt produces CRT-heap mismatches that
# crash at runtime — see https://doc.qt.io/qt-5/windows-deployment.html.
# vcruntime140.dll / msvcp140.dll are preinstalled on Windows Server 2022
# runners and on every Windows install with the VC++ Redistributable
# (which most Windows machines already have).
if(WIN32 AND POLICY CMP0091)
    cmake_policy(SET CMP0091 NEW)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

# v0.1.56: Force MSVC to interpret string literals as UTF-8.
# Without this, MSVC reads non-ASCII bytes (e.g. the 🔒 emoji at U+1F512) as
# the system code page (Windows-1252 on en-US), so QStringLiteral("🔒 Share")
# becomes mojibake at compile time. Affects every emoji / accented / non-Latin
# character in the codebase. The `/utf-8` flag sets both -execution-charset
# and -source-charset to UTF-8 — the canonical fix.
if(MSVC)
    add_compile_options(/utf-8)
    # v0.1.113: VS2026 (MSVC toolset 14.5x / _MSC_VER >= 1950) removed
    # stdext::make_checked_array_iterator, which Qt 5.15.2's qlist.h still calls
    # via QT_MAKE_CHECKED_ARRAY_ITERATOR — so every QList-instantiating TU fails
    # to compile (C2653 / C3861). GitHub's hosted Windows images all rolled to
    # VS2026 with no VS2022 left, so it can't be fixed at the runner level.
    # Force-include a one-line shim before every TU's Qt headers. The shim is a
    # no-op (#if-guarded out) on every other toolchain. See src/msvc_stdext_shim.h.
    add_compile_options(/FI${CMAKE_CURRENT_SOURCE_DIR}/src/msvc_stdext_shim.h)
    # Compile a target's sources in parallel (one cl.exe per core); without it
    # MSBuild compiles one file at a time and the Windows CI job takes ~3 h.
    add_compile_options(/MP)
endif()

# ── Platform detection ──
if(WIN32)
    set(PLATFORM_NAME "windows")
    set(EXE_NAME "notepatra")
elseif(APPLE)
    set(PLATFORM_NAME "macos")
    set(EXE_NAME "Notepatra")
else()
    set(PLATFORM_NAME "linux")
    set(EXE_NAME "notepatra")
endif()

message(STATUS "Building for platform: ${PLATFORM_NAME}")

# ── Qt5 ──
# v0.1.43: Sql + Charts added for Data Analyst mode.
# - Sql: SQLite driver ships with Qt by default; PostgreSQL/MySQL/SQL Server
#   require separate Qt SQL plugin packages users install themselves
#   (libqt5sql5-psql, libqt5sql5-mysql, libqt5sql5-odbc on Debian/Ubuntu;
#   `brew install qt@5` ships them all on macOS).
# - Charts: rendered inline in the AI chat transcript when the model emits
#   a ```chart fenced spec.
find_package(Qt5 REQUIRED COMPONENTS Widgets PrintSupport Network Concurrent Sql Charts Test)
# v0.1.70 — Qt5Svg is OPTIONAL: probe quietly, link if available. Without
# the dev package, QImageReader still decodes SVG via the runtime plugin
# (libqt5svg5) that ships with most distros. If neither is present the
# icons render as broken-image placeholders — acceptable degradation.
find_package(Qt5 QUIET COMPONENTS Svg)

# v0.1.141 — whether a screen reader runs (src/np_a11y.h) comes from the
# platform: on Linux org.a11y.Status on the D-Bus session bus, read with
# QtDBus (part of qtbase; Qt's own xcb and Wayland plugins already load it);
# SPI_GETSCREENREADER on Windows; NSWorkspace on macOS (AppKit). The readers
# (src/a11y_watch/, not globbed) go into the app and the tests that check
# them, so the editor's other test targets need none of these libraries.
if(WIN32)
    set(NP_A11Y_WATCH_SOURCES ${CMAKE_SOURCE_DIR}/src/a11y_watch/a11y_watch_win.cpp)
    set(NP_A11Y_WATCH_LIBS user32)
elseif(APPLE)
    set(NP_A11Y_WATCH_SOURCES ${CMAKE_SOURCE_DIR}/src/a11y_watch/a11y_watch_mac.mm)
    set(NP_A11Y_WATCH_LIBS "-framework AppKit")
else()
    find_package(Qt5 REQUIRED COMPONENTS DBus)
    set(NP_A11Y_WATCH_SOURCES ${CMAKE_SOURCE_DIR}/src/a11y_watch/a11y_watch_linux.cpp)
    set(NP_A11Y_WATCH_LIBS Qt5::DBus)
endif()

# v0.1.63 — optional QtWebEngine for Vega-Lite chart rendering. On distros
# that don't ship libqt5webengine5 (e.g. minimal CI containers), the option
# can be flipped off and VegaChartRenderer compiles a QLabel stub instead.
# We probe via find_package(... QUIET) so a missing component downgrades
# NOTEPATRA_WITH_WEBENGINE to OFF with a warning rather than failing the
# configure outright.
if(NOTEPATRA_WITH_WEBENGINE)
    find_package(Qt5 QUIET COMPONENTS WebEngineWidgets WebChannel)
    if(Qt5WebEngineWidgets_FOUND AND Qt5WebChannel_FOUND)
        message(STATUS "Vega-Lite renderer + Noter bridge: Qt5WebEngineWidgets ${Qt5WebEngineWidgets_VERSION} + Qt5WebChannel ${Qt5WebChannel_VERSION}")
    else()
        message(WARNING
            "Qt5WebEngineWidgets / Qt5WebChannel not found — Vega-Lite + Noter "
            "rich-editor will compile a stub. Install libqt5webengine5-dev + "
            "libqt5webchannel5-dev (Debian/Ubuntu), qt5-webengine + qt5-webchannel "
            "(Arch), qt@5 includes both on macOS. To silence this warning "
            "configure with -DNOTEPATRA_WITH_WEBENGINE=OFF.")
        set(NOTEPATRA_WITH_WEBENGINE OFF)
    endif()
endif()

# ── QScintilla ──
# Platform-specific search for QScintilla headers and library.
# On CI, these are typically passed via -DQSCINTILLA_INCLUDE=... -DQSCINTILLA_LIB=...
if(WIN32)
    find_path(QSCINTILLA_INCLUDE Qsci/qsciscintilla.h
        PATH_SUFFIXES Qsci)
    find_library(QSCINTILLA_LIB qscintilla2_qt5)
elseif(APPLE)
    # When QScintilla is built from source with Qt5's qmake, it installs into
    # the Qt5 prefix (e.g. /usr/local/opt/qt@5 or /opt/homebrew/opt/qt@5).
    # Also check Homebrew's own qscintilla2 prefix and common locations.
    find_path(QSCINTILLA_INCLUDE Qsci/qsciscintilla.h
        PATHS /usr/local/include /opt/homebrew/include
              /usr/local/opt/qscintilla2/include /opt/homebrew/opt/qscintilla2/include
              /usr/local/opt/qt@5/include /opt/homebrew/opt/qt@5/include
        PATH_SUFFIXES "" Qsci qt5/Qsci
        NO_DEFAULT_PATH)
    if(NOT QSCINTILLA_INCLUDE)
        find_path(QSCINTILLA_INCLUDE Qsci/qsciscintilla.h)
    endif()
    find_library(QSCINTILLA_LIB qscintilla2_qt5
        PATHS /usr/local/lib /opt/homebrew/lib
              /usr/local/opt/qscintilla2/lib /opt/homebrew/opt/qscintilla2/lib
              /usr/local/opt/qt@5/lib /opt/homebrew/opt/qt@5/lib
        NO_DEFAULT_PATH)
    if(NOT QSCINTILLA_LIB)
        find_library(QSCINTILLA_LIB qscintilla2_qt5)
    endif()
else()
    set(QSCINTILLA_INCLUDE_HINTS
        /usr/include
        /usr/include/qt5
        /usr/lib/qt5/include
    )
    if(CMAKE_LIBRARY_ARCHITECTURE)
        list(APPEND QSCINTILLA_INCLUDE_HINTS
            /usr/include/${CMAKE_LIBRARY_ARCHITECTURE}
            /usr/include/${CMAKE_LIBRARY_ARCHITECTURE}/qt5
            /usr/lib/${CMAKE_LIBRARY_ARCHITECTURE}/qt5/include
        )
    endif()
    find_path(QSCINTILLA_INCLUDE Qsci/qsciscintilla.h
        PATHS ${QSCINTILLA_INCLUDE_HINTS}
        PATH_SUFFIXES "" Qsci qt5/Qsci)
    if(NOT QSCINTILLA_INCLUDE)
        find_path(QSCINTILLA_INCLUDE Qsci/qsciscintilla.h)
    endif()
    find_library(QSCINTILLA_LIB qscintilla2_qt5)
endif()

# Validate that QScintilla was found
if(NOT QSCINTILLA_LIB)
    message(FATAL_ERROR "QScintilla library (qscintilla2_qt5) not found. "
        "Set -DQSCINTILLA_LIB=/path/to/libqscintilla2_qt5.dylib")
endif()
if(NOT QSCINTILLA_INCLUDE)
    message(FATAL_ERROR "QScintilla headers not found. "
        "Set -DQSCINTILLA_INCLUDE=/path/to/include (containing Qsci/ directory)")
endif()
message(STATUS "QScintilla lib: ${QSCINTILLA_LIB}")
message(STATUS "QScintilla include: ${QSCINTILLA_INCLUDE}")

# ── Rust core library ──
set(RUST_CORE_DIR ${CMAKE_SOURCE_DIR}/rust-core)
if(WIN32)
    set(RUST_LIB ${RUST_CORE_DIR}/target/release/notepad_core.lib)
else()
    set(RUST_LIB ${RUST_CORE_DIR}/target/release/libnotepad_core.a)
endif()

# Build Rust library as a custom command.
# Use BYPRODUCTS (not OUTPUT) so multi-config generators (Visual Studio) handle
# the externally-produced .lib correctly at link time.
add_custom_target(rust_core
    COMMAND cargo build --release
    BYPRODUCTS ${RUST_LIB}
    WORKING_DIRECTORY ${RUST_CORE_DIR}
    COMMENT "Building Rust core library..."
)

# ── Sources ──
# Auto-discover every src/*.cpp file. CONFIGURE_DEPENDS makes CMake re-run
# whenever a new .cpp lands in src/, so adding a feature just means dropping
# the file in — no manual SOURCES edit required. Eliminates the "I added a
# new src file but forgot to register it" class of release-day failure.
file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

# v0.1.63 — pull in subsystem .cpp files (e.g. src/charts/*.cpp for the
# Vega-Lite renderer). Kept as a separate glob so reviewers see the
# subdirectory structure at a glance.
file(GLOB CHART_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/charts/*.cpp")
list(APPEND SOURCES ${CHART_SOURCES})

# .npd diagram subsystem. npd_parser.cpp is pure C++ (Qt Core only);
# diagram_render.cpp + diagram_view.cpp render natively with QPainter (no
# WebEngine) so the diagram works in BOTH flavors on every platform.
file(GLOB DIAGRAM_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/diagram/*.cpp")

# About box counts, derived from src/lexerutils.cpp the way stale-text-check.sh does.
# Set on mainwindow.cpp only, so a new extension rebuilds one file per target.
include("${CMAKE_SOURCE_DIR}/scripts/about-counts.cmake")
set_source_files_properties("${CMAKE_SOURCE_DIR}/src/mainwindow.cpp" PROPERTIES
    COMPILE_DEFINITIONS "NOTEPATRA_LEXER_COUNT=${NOTEPATRA_LEXER_COUNT};NOTEPATRA_FILE_EXT_COUNT=${NOTEPATRA_FILE_EXT_COUNT}")
list(APPEND SOURCES ${DIAGRAM_SOURCES})

# v0.1.70 — bundle 14 monochrome SVG icons used by AIPanel welcome cards,
# attachment chips, lock toggles, etc. Replaces the previous emoji glyphs
# (🤖 🌿 🔌 🖼 …) which rendered as tofu on Linux systems without color-
# emoji fonts. Qt's QImageReader (via Qt5::Svg) decodes the icons; HTML
# <img src=':/icons/foo.svg' width='14' height='14'> embeds them inline
# in QLabel rich text.
list(APPEND SOURCES resources/icons.qrc)
# On-screen keyboard layouts (one small text table per layout).
list(APPEND SOURCES resources/keyboards.qrc)

# v0.1.139 — Emoji & Symbols table (scripts/gen_emoji_table.py), zlib in the binary.
list(APPEND SOURCES resources/emoji.qrc)
# v0.1.140 — Hindi word list for word suggestions (scripts/hindi_words/gen.py),
# zlib in the binary, read on the first Devanagari suggestion.
list(APPEND SOURCES resources/hindi.qrc)

set(HEADERS
    src/mainwindow.h
    src/editor.h
    src/emoji_picker.h
    src/emoji_data.h
    src/text_field.h
    src/lexerutils.h
    src/lexer_go.h
    src/lexer_kotlin.h
    src/lexer_powershell.h
    src/lexer_rust.h
    src/lexer_swift.h
    src/lexer_typescript.h
    src/lexer_plaintext.h
    src/lexer_csv.h
    src/npp_palette.h
    src/tabmanager.h
    src/statusbar.h
    src/findreplace.h
    src/fileexplorer.h
    src/functionlist.h
    src/preferences.h
    src/rustbridge.h
    src/compare.h
    src/plugin.h
    src/terminal.h
    src/hexeditor.h
    src/gitgutter.h
    src/ollama.h
    src/aipanel.h
    src/inlineedit.h
    src/inlineedit_diff.h
    src/dbconnections.h
    src/csvanalyst.h
    src/chartrender.h
    src/restclient.h
    src/sqlfmtpanel.h
    src/fmtpanel.h
    src/searchresults.h
    src/welcome.h
    src/projectsearch.h
    src/updater.h
    src/fonts.h
    src/ollamastatus.h
    src/themes.h
    src/config.h
    # v0.2 Coding-mode revamp (Slice B+C)
    src/diff_view.h
    src/edit_plan.h
    # v0.1.62 — per-hunk staging
    src/git_hunk_apply.h
    src/gutter_hunk_popup.h
    # v0.1.63 — Vega-Lite chart renderer (Data Analyst slice).
    src/charts/vega_chart_renderer.h
    # .npd diagram view host (Q_OBJECT — native QPainter renderer, both flavors).
    src/diagram/diagram_view.h
    # v0.1.64 — Lite-mode plugin discovery.
    src/plugin_loader.h
)

# ── Platform-specific resources ──
if(WIN32)
    # Windows: embed the icon AND the version resource via a GENERATED .rc.
    #
    # The .rc used to be a static file with FILEVERSION hardcoded to 0,1,0,0,
    # so every Windows build reported 0.1.0 to winget / SCCM / Intune and to
    # File Properties > Details, regardless of the real version. Generating it
    # from project(Notepatra VERSION ...) makes that impossible to drift: there
    # is exactly one place the version is written.
    if(EXISTS "${CMAKE_SOURCE_DIR}/resources/notepatra.rc.in")
        # VERSIONINFO needs a 4-part comma form (a,b,c,d); PROJECT_VERSION is
        # 3-part dotted, so pad the build field with 0.
        set(NOTEPATRA_RC_VERSION_COMMA
            "${PROJECT_VERSION_MAJOR},${PROJECT_VERSION_MINOR},${PROJECT_VERSION_PATCH},0")
        set(NOTEPATRA_RC_VERSION_DOT
            "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}.${PROJECT_VERSION_PATCH}.0")
        # The generated .rc lives in the build tree, where a bare
        # "notepatra.ico" would not resolve — point at the source copy. RC
        # wants forward or escaped slashes, so hand it a forward-slash path.
        set(NOTEPATRA_ICON_PATH "${CMAKE_SOURCE_DIR}/resources/notepatra.ico")
        configure_file(
            "${CMAKE_SOURCE_DIR}/resources/notepatra.rc.in"
            "${CMAKE_BINARY_DIR}/notepatra.rc"
            @ONLY)
        list(APPEND SOURCES "${CMAKE_BINARY_DIR}/notepatra.rc")
    endif()
endif()

# ── Executable ──
if(APPLE)
    # macOS: build as an app bundle.
    #
    # We use a hand-written Info.plist template at resources/Info.plist.in
    # rather than letting CMake auto-generate a minimal one, because Tahoe
    # (macOS 26) silently refuses to launch ad-hoc-signed apps that lack
    # LSMinimumSystemVersion, NSPrincipalClass, NSHighResolutionCapable,
    # file-type declarations, and arch priority. CMake's default template
    # doesn't include those keys.
    add_executable(${EXE_NAME} MACOSX_BUNDLE ${SOURCES} ${HEADERS})
    set_target_properties(${EXE_NAME} PROPERTIES
        MACOSX_BUNDLE_BUNDLE_NAME "Notepatra"
        MACOSX_BUNDLE_BUNDLE_VERSION "${PROJECT_VERSION}"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_LONG_VERSION_STRING "${PROJECT_VERSION}"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.notepatra.editor"
        MACOSX_BUNDLE_INFO_STRING "Notepatra ${PROJECT_VERSION} — Native code editor"
        MACOSX_BUNDLE_COPYRIGHT "© Prateek Singh. GPL-3.0 licensed."
        MACOSX_BUNDLE_INFO_PLIST "${CMAKE_SOURCE_DIR}/resources/Info.plist.in"
    )
    # Embed icon if present
    if(EXISTS "${CMAKE_SOURCE_DIR}/resources/notepatra.icns")
        set_source_files_properties(resources/notepatra.icns PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources")
        target_sources(${EXE_NAME} PRIVATE resources/notepatra.icns)
        set_target_properties(${EXE_NAME} PROPERTIES
            MACOSX_BUNDLE_ICON_FILE "notepatra.icns")
    endif()
    # Ship entitlements inside the bundle so install.sh can re-sign
    # the user's local copy without needing network access to fetch
    # them. macOS codesign reads this during the hardened-runtime
    # re-sign step in install.sh.
    if(EXISTS "${CMAKE_SOURCE_DIR}/resources/entitlements.plist")
        set_source_files_properties(resources/entitlements.plist PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources")
        target_sources(${EXE_NAME} PRIVATE resources/entitlements.plist)
    endif()
elseif(WIN32)
    # Windows: WIN32 flag suppresses console window
    add_executable(${EXE_NAME} WIN32 ${SOURCES} ${HEADERS})
else()
    # Linux: plain executable
    add_executable(${EXE_NAME} ${SOURCES} ${HEADERS})
endif()

add_dependencies(${EXE_NAME} rust_core)

# Inject the version from `project(Notepatra VERSION X.Y.Z)` so main.cpp's
# --version, --help, and app.setApplicationVersion() always match the build.
# Single source of truth: CMakeLists.txt → NOTEPATRA_VERSION compile define.
target_compile_definitions(${EXE_NAME} PRIVATE
    NOTEPATRA_VERSION="${PROJECT_VERSION}"
)

target_include_directories(${EXE_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/rust-core/include
    ${QSCINTILLA_INCLUDE}
)

# ── Linking ──
target_link_libraries(${EXE_NAME} PRIVATE
    Qt5::Widgets
    Qt5::PrintSupport
    Qt5::Network
    Qt5::Concurrent
    Qt5::Sql
    Qt5::Charts
    ${QSCINTILLA_LIB}
    ${RUST_LIB}
)
target_sources(${EXE_NAME} PRIVATE ${NP_A11Y_WATCH_SOURCES})
target_link_libraries(${EXE_NAME} PRIVATE ${NP_A11Y_WATCH_LIBS})
if(Qt5Svg_FOUND)
    target_link_libraries(${EXE_NAME} PRIVATE Qt5::Svg)
    # Enables DiagramView's SVG + HTML export (QSvgGenerator). PNG/PDF always work.
    target_compile_definitions(${EXE_NAME} PRIVATE NOTEPATRA_WITH_SVG)
endif()

# v0.1.63 — link WebEngineWidgets when the renderer is enabled. The
# stub path (NOTEPATRA_WITH_WEBENGINE=OFF) doesn't include any
# WebEngine header, so the link skip is required as well as the
# compile define (see src/charts/vega_chart_renderer.cpp), so the stub
# build neither links nor includes any WebEngine header.
target_include_directories(${EXE_NAME} PRIVATE ${CMAKE_SOURCE_DIR}/src/charts ${CMAKE_SOURCE_DIR}/src/diagram)
if(NOTEPATRA_WITH_WEBENGINE)
    target_compile_definitions(${EXE_NAME} PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
    target_link_libraries(${EXE_NAME} PRIVATE Qt5::WebEngineWidgets Qt5::WebChannel)
    # v0.1.90 — offline vega-embed bundle. ~828 KB of JS shipped as a
    # Qt resource so charts render without JSDelivr in the loop (works
    # air-gapped + survives CDN outages). Full flavor only — the lite
    # build doesn't include the WebEngine renderer at all.
    if(EXISTS "${CMAKE_SOURCE_DIR}/resources/vega.qrc")
        target_sources(${EXE_NAME} PRIVATE resources/vega.qrc)
    endif()
    # v0.1.103 — the diagram render layer (dagre/render.js/diagram.html qrc) is
    # GONE: DiagramView now paints natively with QPainter (DiagramRender), so no
    # WebEngine + no qrc:///diagram/. resources/diagram/* is retained in-tree for
    # reference but no longer compiled into any binary.
    # v0.1.95 — Noter WebChannel JS resource removed alongside the
    # WebEngine path (notes_bridge / notes_editor) when the feature was
    # rewritten to use a vanilla QTextEdit. Leaving the EXISTS guard
    # here as historical breadcrumb in case a future WebEngine path comes back.
endif()

if(WIN32)
    # CRITICAL: QScintilla on Windows is built as a DLL by default. Its headers
    # export symbols via __declspec(dllexport)/dllimport guarded by QSCINTILLA_DLL.
    # Consumers MUST define QSCINTILLA_DLL so the headers emit dllimport on
    # their declarations — otherwise the linker looks for QsciScintilla::staticMetaObject
    # in our own .obj files (where it isn't) instead of the import library.
    target_compile_definitions(${EXE_NAME} PRIVATE QSCINTILLA_DLL)

    # Rust staticlib needs these system libs on MSVC. Rust normally emits link
    # directives for them but being explicit avoids surprises across toolchains.
    target_link_libraries(${EXE_NAME} PRIVATE
        ws2_32 userenv bcrypt ntdll synchronization
        advapi32 ole32 shell32 dbghelp
        kernel32 user32 gdi32 winspool comdlg32
    )
elseif(APPLE)
    target_link_libraries(${EXE_NAME} PRIVATE pthread dl m
        "-framework Security" "-framework CoreFoundation")
else()
    # libxcb is a transitive Qt5 GUI dep on Linux X11. We use it directly
    # in main.cpp (startup-notify completion) and mainwindow.cpp
    # (_NET_ACTIVE_WINDOW with source=2 to bypass Cinnamon/Muffin's
    # focus-stealing prevention on IPC file-open), so link explicitly.
    target_link_libraries(${EXE_NAME} PRIVATE pthread dl m xcb)
endif()

# ── DuckDB (optional, vendored) ──
# v0.1.55 — DuckDB is the universal-reader engine for the Data Analyst
# mode: CSV / Parquet / JSON / S3 / SQLite federation, all behind one SQL
# dialect. We detect a vendored copy at vendor/duckdb/ first; if missing,
# fall back to a system-installed libduckdb; if neither exists, build
# without DuckDB and the connection panel hides the DuckDB option.
#
# Vendored layout (after `cd vendor/duckdb && unzip libduckdb-*.zip`):
#   vendor/duckdb/duckdb.h
#   vendor/duckdb/libduckdb.so         (Linux x64)
#   vendor/duckdb/libduckdb.dylib      (macOS arm64/x64)
#   vendor/duckdb/duckdb.dll, duckdb.lib (Windows x64)
#
# Runtime: an RPATH of $ORIGIN tells the loader to look for
# libduckdb.so next to the notepatra binary so we can ship them together.
# DuckDB is FULL-ONLY. libduckdb is ~57 MB, so the default Lite binary must
# never link it (hard rule: the bare binary stays small). It is enabled in the
# Full flavor — via the Full umbrella (NOTEPATRA_FULL, used where WebEngine is
# unavailable, e.g. macOS where Homebrew qt@5 dropped WebEngine) OR alongside
# WebEngine on Linux/Windows. Lite (neither) forces it OFF even if a caller
# passes -DNOTEPATRA_USE_DUCKDB=ON. The Data Analyst works on CSV + in-memory
# SQLite without DuckDB; with DuckDB it gains in-process Parquet/JSON/S3/SQLite.
if(NOTEPATRA_FULL OR NOTEPATRA_WITH_WEBENGINE)
    set(NOTEPATRA_USE_DUCKDB ON)
else()
    if(NOTEPATRA_USE_DUCKDB)
        message(WARNING "NOTEPATRA_USE_DUCKDB ignored: DuckDB is Full-only. Build the "
                        "Full flavor (-DNOTEPATRA_FULL=ON). Forcing OFF for the Lite binary.")
    endif()
    set(NOTEPATRA_USE_DUCKDB OFF)
endif()
if(NOTEPATRA_USE_DUCKDB)
    set(_DUCKDB_VENDOR_DIR "${CMAKE_SOURCE_DIR}/vendor/duckdb")
    find_path(DUCKDB_INCLUDE_DIR
        NAMES duckdb.h
        HINTS "${_DUCKDB_VENDOR_DIR}"
        PATHS /usr/include /usr/local/include /opt/homebrew/include
    )
    if(WIN32)
        set(_DUCKDB_LIB_NAMES duckdb)
    elseif(APPLE)
        set(_DUCKDB_LIB_NAMES duckdb libduckdb)
    else()
        set(_DUCKDB_LIB_NAMES duckdb libduckdb)
    endif()
    find_library(DUCKDB_LIBRARY
        NAMES ${_DUCKDB_LIB_NAMES}
        HINTS "${_DUCKDB_VENDOR_DIR}"
        PATHS /usr/lib /usr/local/lib /usr/lib/x86_64-linux-gnu
              /opt/homebrew/lib /opt/local/lib
    )
    if(DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        message(STATUS "DuckDB: found at ${DUCKDB_LIBRARY}")
        target_compile_definitions(${EXE_NAME} PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(${EXE_NAME} PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(${EXE_NAME} PRIVATE ${DUCKDB_LIBRARY})
        # Tell the runtime loader to look next to the binary first.
        # NOTE: CI ships build-full/notepatra directly (no `make install`), so
        # the BUILD rpath — not just INSTALL_RPATH — must carry $ORIGIN /
        # @executable_path, else the shipped binary can't find libduckdb sitting
        # next to it (the bare build-tree rpath was the absolute vendor path +
        # an empty/cwd entry, which only resolved when cwd == the binary dir).
        # The vendor dir is kept as a second entry for local dev where the lib
        # lives under vendor/duckdb/.
        if(UNIX AND NOT APPLE)
            set_target_properties(${EXE_NAME} PROPERTIES
                INSTALL_RPATH "$ORIGIN"
                BUILD_RPATH   "$ORIGIN;${_DUCKDB_VENDOR_DIR}"
            )
        elseif(APPLE)
            set_target_properties(${EXE_NAME} PROPERTIES
                INSTALL_RPATH "@executable_path"
                BUILD_RPATH   "@executable_path;${_DUCKDB_VENDOR_DIR}"
            )
        endif()
    else()
        message(STATUS "DuckDB: not found — Data-mode DuckDB connection types will be disabled at runtime")
    endif()
endif()

# ── UI translations (v0.1.139) ──
# translations/notepatra_<code>.ts → lrelease → <build>/i18n/notepatra_<code>.qm,
# plus Qt's own translations vendored in translations/qt/qtbase_<code>.qm
# (standard buttons, file dialogs; see translations/qt/LICENSE) and, for
# Hindi, which Qt does not translate, Notepatra's own translations/qt/
# qtbase_hi.ts (lrelease like the app catalogues), all compiled
# into the binary under :/i18n/ by an explicit rcc step (no AUTORCC: the .qm
# files are generated, so the .qrc dependencies are spelled out here).
# src/ui_language.cpp lists :/i18n/notepatra_*.qm, so adding a language is
# adding its .ts file; nothing else changes. Lite size cost (v0.1.139,
# Linux x64): +0.45 MB, almost all of it Qt's compressed qtbase files.
find_package(Qt5LinguistTools QUIET HINTS "${Qt5_DIR}/.." "${Qt5Core_DIR}/..")
if(NOT Qt5LinguistTools_FOUND OR NOT TARGET Qt5::lrelease OR NOT TARGET Qt5::lupdate)
    message(FATAL_ERROR
        "Qt 5 Linguist tools (lrelease, lupdate and their CMake package "
        "Qt5LinguistTools) not found. Notepatra compiles its UI translations at "
        "build time and needs them. Install them:\n"
        "  Debian/Ubuntu: sudo apt install qttools5-dev qttools5-dev-tools\n"
        "  Fedora:        sudo dnf install qt5-linguist qt5-qttools-devel\n"
        "  Arch:          sudo pacman -S qt5-tools\n"
        "  macOS:         brew install qt@5 (includes them)\n"
        "  Windows / aqt: the Qt 5.15.2 desktop package includes them (bin/lrelease.exe)\n"
        "If they are installed in an unusual place, pass -DQt5LinguistTools_DIR=<dir "
        "containing Qt5LinguistToolsConfig.cmake>.")
endif()
get_target_property(_np_lrelease_path Qt5::lrelease IMPORTED_LOCATION)
message(STATUS "UI translations: lrelease ${_np_lrelease_path}")

file(GLOB NOTEPATRA_TS_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/translations/notepatra_*.ts")
# notepatra_en.ts is not a UI language: it holds only the %n (plural)
# messages with their English forms ("1 file" / "5 files") and is installed
# under every language (src/ui_language.cpp). lupdate fills it -pluralonly.
set(NOTEPATRA_EN_TS "${CMAKE_SOURCE_DIR}/translations/notepatra_en.ts")
set(NOTEPATRA_LANGUAGE_TS_FILES ${NOTEPATRA_TS_FILES})
list(REMOVE_ITEM NOTEPATRA_LANGUAGE_TS_FILES "${NOTEPATRA_EN_TS}")
file(GLOB NOTEPATRA_QT_QM_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/translations/qt/qtbase_*.qm")
set(_np_i18n_dir "${CMAKE_BINARY_DIR}/i18n")
file(MAKE_DIRECTORY "${_np_i18n_dir}")
set(NOTEPATRA_QM_FILES "")
foreach(_np_ts IN LISTS NOTEPATRA_TS_FILES)
    get_filename_component(_np_name "${_np_ts}" NAME_WE)
    set(_np_qm "${_np_i18n_dir}/${_np_name}.qm")
    # -nounfinished: an entry ships only once a translator marked it finished
    # (scripts/i18n-check.sh checks exactly those); the rest shows English.
    add_custom_command(OUTPUT "${_np_qm}"
        COMMAND Qt5::lrelease -silent -nounfinished "${_np_ts}" -qm "${_np_qm}"
        DEPENDS "${_np_ts}"
        COMMENT "lrelease ${_np_name}.ts"
        VERBATIM)
    list(APPEND NOTEPATRA_QM_FILES "${_np_qm}")
endforeach()
# Qt's own texts for a language Qt 5.15 has no qtbase catalogue for (Hindi):
# Notepatra's translation, kept as translations/qt/qtbase_<code>.ts and
# compiled here like the app catalogues. Not a UI language (the language list
# comes from notepatra_*.qm only).
file(GLOB NOTEPATRA_QT_TS_FILES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/translations/qt/qtbase_*.ts")
foreach(_np_ts IN LISTS NOTEPATRA_QT_TS_FILES)
    get_filename_component(_np_name "${_np_ts}" NAME_WE)
    if(EXISTS "${CMAKE_SOURCE_DIR}/translations/qt/${_np_name}.qm")
        message(FATAL_ERROR "translations/qt has both ${_np_name}.ts and ${_np_name}.qm; keep one.")
    endif()
    set(_np_qm "${_np_i18n_dir}/${_np_name}.qm")
    add_custom_command(OUTPUT "${_np_qm}"
        COMMAND Qt5::lrelease -silent -nounfinished "${_np_ts}" -qm "${_np_qm}"
        DEPENDS "${_np_ts}"
        COMMENT "lrelease ${_np_name}.ts"
        VERBATIM)
    list(APPEND NOTEPATRA_QM_FILES "${_np_qm}")
endforeach()
set(_np_qrc_text "<!DOCTYPE RCC><RCC version=\"1.0\">\n<qresource prefix=\"/i18n\">\n")
foreach(_np_qm IN LISTS NOTEPATRA_QM_FILES NOTEPATRA_QT_QM_FILES)
    get_filename_component(_np_name "${_np_qm}" NAME)
    string(APPEND _np_qrc_text "    <file alias=\"${_np_name}\">${_np_qm}</file>\n")
endforeach()
string(APPEND _np_qrc_text "</qresource>\n</RCC>\n")
# Write through configure_file so an unchanged list keeps the old timestamp.
file(WRITE "${_np_i18n_dir}/notepatra_i18n.qrc.tmp" "${_np_qrc_text}")
configure_file("${_np_i18n_dir}/notepatra_i18n.qrc.tmp" "${_np_i18n_dir}/notepatra_i18n.qrc" COPYONLY)
# -threshold 0: always zlib the catalogues. rcc's default (compress only when
# it saves 70%) stores them raw; compressed they cost the binary ~65% less.
qt5_add_resources(NOTEPATRA_I18N_RCC_SOURCES "${_np_i18n_dir}/notepatra_i18n.qrc"
    OPTIONS -compress 9 -threshold 0)
# An OBJECT library, so the app and test_i18n share one rcc/lrelease run
# (two targets owning the same custom-command outputs race under make -j).
add_library(notepatra_i18n OBJECT ${NOTEPATRA_I18N_RCC_SOURCES})
target_link_libraries(notepatra_i18n PRIVATE Qt5::Core)
target_link_libraries(${EXE_NAME} PRIVATE notepatra_i18n)

# The same catalogues as loose files in <build>/i18n (Qt's copied there too),
# for NOTEPATRA_I18N_DIR: test binaries that do not embed the resource load
# them from there under scripts/i18n-suite.sh.
foreach(_np_qm IN LISTS NOTEPATRA_QT_QM_FILES)
    get_filename_component(_np_name "${_np_qm}" NAME)
    configure_file("${_np_qm}" "${_np_i18n_dir}/${_np_name}" COPYONLY)
endforeach()

# Pseudo-locale en_XA (never shipped, not in the resource): every message
# accented, ~40% longer and wrapped in ⟦ ⟧, with placeholders, mnemonics,
# tags, file patterns and shortcuts kept (scripts/i18n-pseudo.py). Built into
# <build>/i18n/notepatra_en_XA.qm by the notepatra_pseudo target; used by
# test_i18n_ui_audit (clipping) and `scripts/i18n-suite.sh en_XA` (leaks).
find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND AND NOTEPATRA_LANGUAGE_TS_FILES)
    list(GET NOTEPATRA_LANGUAGE_TS_FILES 0 _np_pseudo_from)
    add_custom_command(OUTPUT "${_np_i18n_dir}/notepatra_en_XA.qm"
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_SOURCE_DIR}/scripts/i18n-pseudo.py"
                "${_np_pseudo_from}" "${_np_i18n_dir}/notepatra_en_XA.ts"
        COMMAND Qt5::lrelease -silent "${_np_i18n_dir}/notepatra_en_XA.ts"
                -qm "${_np_i18n_dir}/notepatra_en_XA.qm"
        DEPENDS "${_np_pseudo_from}" "${CMAKE_SOURCE_DIR}/scripts/i18n-pseudo.py"
        COMMENT "pseudo-locale en_XA"
        VERBATIM)
    add_custom_target(notepatra_pseudo DEPENDS "${_np_i18n_dir}/notepatra_en_XA.qm")
endif()

# `cmake --build <dir> --target notepatra_lupdate` refreshes every
# translations/notepatra_*.ts from the UI sources. Noter (src/notes*) is out
# of scope and excluded. Obsolete entries are kept (marked vanished/obsolete),
# locations are written relative to the .ts file. notepatra_en.ts gets only
# the plural (%n) messages.
file(GLOB _np_lupdate_sources CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/src/*.cpp" "${CMAKE_SOURCE_DIR}/src/*.h"
    "${CMAKE_SOURCE_DIR}/src/charts/*.cpp" "${CMAKE_SOURCE_DIR}/src/charts/*.h"
    "${CMAKE_SOURCE_DIR}/src/diagram/*.cpp" "${CMAKE_SOURCE_DIR}/src/diagram/*.h")
list(FILTER _np_lupdate_sources EXCLUDE REGEX "/src/notes[^/]*$")
list(SORT _np_lupdate_sources)
string(REPLACE ";" "\n" _np_lupdate_list "${_np_lupdate_sources}")
file(WRITE "${_np_i18n_dir}/lupdate_sources.lst.tmp" "${_np_lupdate_list}\n")
configure_file("${_np_i18n_dir}/lupdate_sources.lst.tmp" "${_np_i18n_dir}/lupdate_sources.lst" COPYONLY)
add_custom_target(notepatra_lupdate
    COMMAND Qt5::lupdate -locations relative -source-language en
            "@${_np_i18n_dir}/lupdate_sources.lst" -ts ${NOTEPATRA_LANGUAGE_TS_FILES}
    COMMAND Qt5::lupdate -pluralonly -locations relative -source-language en
            "@${_np_i18n_dir}/lupdate_sources.lst" -ts "${NOTEPATRA_EN_TS}"
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    COMMENT "lupdate: refreshing translations/notepatra_*.ts from src/ (Noter excluded)"
    VERBATIM)

# ── Regression tests (opt in via -DBUILD_TESTING=ON) ──
# BUILD_LEXER_TEST remains as a compatibility alias for old scripts/docs.
#
# Each call to notepatra_add_qt_test() also appends the target name to the
# global property `notepatra_test_targets`. After all tests are registered
# below, we expose them as a single `notepatra_all_tests` meta-target so
# CI's `cmake --build . --target notepatra_all_tests` builds every test
# without having to manually keep build.yml in sync with new test_*.cpp
# files. v0.1.57 hit a CI regression because test_edit_plan.cpp existed
# in CMake but wasn't in build.yml's --target list — this prevents that
# class of failure forever.
function(notepatra_add_qt_test target_name)
    add_test(
        NAME ${target_name}
        COMMAND ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=offscreen $<TARGET_FILE:${target_name}>
    )
    set_property(GLOBAL APPEND PROPERTY notepatra_test_targets ${target_name})
endfunction()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_terminal_ansi.cpp")
    add_executable(test_terminal_ansi test_terminal_ansi.cpp)
    target_link_libraries(test_terminal_ansi PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_terminal_ansi)
    set_tests_properties(test_terminal_ansi PROPERTIES LABELS "smoke;terminal;v0125")
    message(STATUS "Regression test enabled — target: test_terminal_ansi")
endif()

# Name scanners vs Hindi vowel signs (combining marks), @-mention token.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_unicode_names.cpp")
    add_executable(test_unicode_names test_unicode_names.cpp)
    target_include_directories(test_unicode_names PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_unicode_names PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_unicode_names)
    set_tests_properties(test_unicode_names PROPERTIES LABELS "unit;unicode" TIMEOUT 60)
endif()

# Terminal output split across reads (UTF-8 + ANSI escapes) and cd paths.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_terminal_unicode.cpp")
    add_executable(test_terminal_unicode test_terminal_unicode.cpp src/terminal.cpp src/terminal.h)
    target_include_directories(test_terminal_unicode PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_terminal_unicode PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets)
    notepatra_add_qt_test(test_terminal_unicode)
    set_tests_properties(test_terminal_unicode PROPERTIES LABELS "unit;terminal;unicode" TIMEOUT 60)
endif()

# ── View > Show Symbol: invisible characters (src/editor_symbols.*) ─────────
# Links only editor_symbols.cpp, not the app: the assertions measure real
# laid-out pixel widths in a live QsciScintilla, and pulling in the Rust core
# would make a fast, purely-visual test slow for no benefit.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_editor_symbols.cpp")
    add_executable(test_editor_symbols
        test_editor_symbols.cpp
        ${CMAKE_SOURCE_DIR}/src/editor_symbols.cpp)
    target_include_directories(test_editor_symbols PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_editor_symbols PRIVATE
        Qt5::Widgets Qt5::Test ${QSCINTILLA_LIB})
    if(WIN32)
        target_compile_definitions(test_editor_symbols PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_editor_symbols)
    set_tests_properties(test_editor_symbols PROPERTIES
        LABELS "regression;editor;symbols;v01124")
    message(STATUS "Regression test enabled — target: test_editor_symbols")
endif()

# The committed src/invisible_chars_table.inc is what
# scripts/gen_invisible_chars.py makes of the pinned Unicode data files. Point
# NOTEPATRA_UCD_DIR (this cache variable, or the environment variable of the
# same name when ctest runs) at a folder holding them; without them the test
# is skipped (exit 77), so it never needs the network.
set(NOTEPATRA_UCD_DIR "" CACHE PATH
    "Unicode Character Database files for test_invisible_chars_generated")
if(NOTEPATRA_BUILD_TESTS AND Python3_Interpreter_FOUND)
    set(_np_ucd_args)
    if(NOTEPATRA_UCD_DIR)
        set(_np_ucd_args --ucd-dir "${NOTEPATRA_UCD_DIR}")
    endif()
    add_test(NAME test_invisible_chars_generated
        COMMAND "${Python3_EXECUTABLE}" -I
                "${CMAKE_SOURCE_DIR}/scripts/gen_invisible_chars.py" --check ${_np_ucd_args})
    set_tests_properties(test_invisible_chars_generated PROPERTIES
        LABELS "regression;symbols;unicode" SKIP_RETURN_CODE 77 TIMEOUT 60)
endif()

# ── Indent guides keep the theme's colours (reserved STYLE_INDENTGUIDE) ─────
# Links the REAL Editor: the claim under test is that Editor::applyTheme
# reaches a reserved Scintilla style, and a test against a free helper would
# pass even if the theme path never called it. The source list is Editor's
# link closure only — no MainWindow, no AI/DB/chart stack.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_indent_guide_theme.cpp")
    add_executable(test_indent_guide_theme
        test_indent_guide_theme.cpp
        ${CMAKE_SOURCE_DIR}/src/editor.cpp
        ${CMAKE_SOURCE_DIR}/src/np_a11y.cpp
        ${CMAKE_SOURCE_DIR}/src/large_doc.cpp
        ${CMAKE_SOURCE_DIR}/src/hindi_words.cpp
        ${CMAKE_SOURCE_DIR}/src/editor_symbols.cpp
        ${CMAKE_SOURCE_DIR}/src/npp_palette.cpp
        ${CMAKE_SOURCE_DIR}/src/lexerutils.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_csv.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_extras.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_go.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_kotlin.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_plaintext.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_powershell.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_rust.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_swift.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_typescript.cpp
        ${CMAKE_SOURCE_DIR}/src/rustbridge.cpp
        ${CMAKE_SOURCE_DIR}/src/gitgutter.cpp
        ${CMAKE_SOURCE_DIR}/src/git_hunk_apply.cpp
        ${CMAKE_SOURCE_DIR}/src/path_denylist.cpp
        ${CMAKE_SOURCE_DIR}/src/gutter_hunk_popup.cpp
        ${CMAKE_SOURCE_DIR}/src/diff_view.cpp)
    add_dependencies(test_indent_guide_theme rust_core)
    target_include_directories(test_indent_guide_theme PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_indent_guide_theme PRIVATE
        Qt5::Widgets Qt5::Test ${QSCINTILLA_LIB} ${RUST_LIB})
    if(WIN32)
        target_compile_definitions(test_indent_guide_theme PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_indent_guide_theme PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32)
    elseif(APPLE)
        target_link_libraries(test_indent_guide_theme PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_indent_guide_theme PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_indent_guide_theme)
    set_tests_properties(test_indent_guide_theme PROPERTIES
        LABELS "regression;editor;theme;indentguide")
    message(STATUS "Regression test enabled — target: test_indent_guide_theme")
endif()

# ── Read-only SQL classifier gate (query_sql / csv_query security contract) ──
# Links the REAL DbConnections::classifySql / isReadOnlyQuery / isMutation from
# dbconnections.cpp (Qt-Core string logic; NOTEPATRA_HAVE_DUCKDB stays off for
# this target so the classifier is exercised in isolation, no DuckDB link).
# Qt5::Gui/Widgets/Sql are pulled in because dbconnections.cpp's TU also holds
# the connection-manager dialog + QSqlDatabase code. Offscreen-safe: pure
# string logic, never constructs a widget or modal.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_db_readonly_gate.cpp")
    add_executable(test_db_readonly_gate
        test_db_readonly_gate.cpp
        src/dbconnections.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_db_readonly_gate PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_db_readonly_gate PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
    notepatra_add_qt_test(test_db_readonly_gate)
    set_tests_properties(test_db_readonly_gate PROPERTIES
        LABELS "unit;ai;db;security" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_db_readonly_gate")
endif()

# ── v0.1.133 data-analyst fixes: SQL gate keyword args + CSV loader typing ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_db_gate_keyword_args.cpp")
    add_executable(test_db_gate_keyword_args
        test_db_gate_keyword_args.cpp
        src/dbconnections.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_db_gate_keyword_args PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_db_gate_keyword_args PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
    notepatra_add_qt_test(test_db_gate_keyword_args)
    set_tests_properties(test_db_gate_keyword_args PROPERTIES
        LABELS "unit;ai;db;security" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_db_gate_keyword_args")
endif()
# v0.1.133 SQL gate bypasses (nested comments, EXPLAIN bodies, U& names, file
# scans) + owner-only db-connections.json
foreach(_npt test_db_gate_bypasses test_db_connections_perms)
    if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/${_npt}.cpp")
        add_executable(${_npt} ${_npt}.cpp src/dbconnections.cpp src/atomic_write.cpp)
        target_include_directories(${_npt} PRIVATE ${CMAKE_SOURCE_DIR}/src)
        target_link_libraries(${_npt} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
        notepatra_add_qt_test(${_npt})
        set_tests_properties(${_npt} PROPERTIES LABELS "unit;ai;db;security" TIMEOUT 120)
        message(STATUS "Regression test enabled — target: ${_npt}")
    endif()
endforeach()
# Names read from a database in the database tree (SQLite introspection,
# per-engine SELECT snippets, the AI schema text). Needs no DuckDB, so every
# flavor and every CI platform builds and runs it; the DuckDB half is in
# test_db_query_runner (Full only).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_db_names.cpp")
    add_executable(test_db_names
        test_db_names.cpp
        src/dbconnections.cpp
        src/dbtree.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_db_names PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_db_names PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
    notepatra_add_qt_test(test_db_names)
    set_tests_properties(test_db_names PROPERTIES LABELS "unit;db;security" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_db_names")
endif()
# CSV analyst with Hindi headers and Devanagari / Indian-grouped numbers.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_csv_unicode.cpp")
    add_executable(test_csv_unicode
        test_csv_unicode.cpp
        src/csvanalyst.cpp
    )
    target_include_directories(test_csv_unicode PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_csv_unicode PRIVATE Qt5::Core Qt5::Sql)
    notepatra_add_qt_test(test_csv_unicode)
    set_tests_properties(test_csv_unicode PROPERTIES
        LABELS "unit;ai;data-analyst;unicode" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_csv_unicode")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_csv_loader_typing.cpp")
    add_executable(test_csv_loader_typing
        test_csv_loader_typing.cpp
        src/csvanalyst.cpp
    )
    target_include_directories(test_csv_loader_typing PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_csv_loader_typing PRIVATE Qt5::Core Qt5::Sql)
    notepatra_add_qt_test(test_csv_loader_typing)
    set_tests_properties(test_csv_loader_typing PROPERTIES
        LABELS "unit;ai;data-analyst" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_csv_loader_typing")
endif()

# ── .npd diagram parser (diagram subsystem; pure C++, no WebEngine) ──
# The parser is the source-of-truth engine the diagram canvas projects from,
# so it's covered here independently of the native QPainter renderer.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_npd_parser.cpp")
    add_executable(test_npd_parser test_npd_parser.cpp src/diagram/npd_parser.cpp)
    target_include_directories(test_npd_parser PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/diagram)
    target_link_libraries(test_npd_parser PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_npd_parser)
    set_tests_properties(test_npd_parser PROPERTIES LABELS "unit;diagram")
    message(STATUS "Regression test enabled — target: test_npd_parser")
endif()

# ── Mermaid → .npd importer test (pure; round-trips through Npd::parse) ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mermaid_import.cpp")
    add_executable(test_mermaid_import test_mermaid_import.cpp
        src/diagram/mermaid_import.cpp src/diagram/npd_parser.cpp)
    target_include_directories(test_mermaid_import PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/diagram)
    target_link_libraries(test_mermaid_import PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_mermaid_import)
    set_tests_properties(test_mermaid_import PROPERTIES LABELS "unit;diagram")
endif()

# ── .npd validation table: unclosed brackets / quotes (pure; reads the shipped
#    sample and the built-in templates) ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_npd_validation.cpp")
    add_executable(test_npd_validation test_npd_validation.cpp
        src/diagram/npd_parser.cpp src/diagram/mermaid_import.cpp)
    target_include_directories(test_npd_validation PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/diagram)
    target_compile_definitions(test_npd_validation PRIVATE
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_link_libraries(test_npd_validation PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_npd_validation)
    set_tests_properties(test_npd_validation PROPERTIES LABELS "unit;diagram" TIMEOUT 60)
endif()

# ── Diagram tab "Import Mermaid" dialog, driven offscreen: an unsupported
#    Mermaid type shows its reason and leaves the diagram alone ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mermaid_import_dialog.cpp")
    add_executable(test_mermaid_import_dialog
        test_mermaid_import_dialog.cpp
        src/diagram/diagram_editor.cpp
        src/diagram/diagram_ai_dialog.cpp
        src/diagram/diagram_view.cpp
        src/diagram/diagram_render.cpp
        src/diagram/npd_parser.cpp
        src/diagram/mermaid_import.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp
    )
    target_include_directories(test_mermaid_import_dialog PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/diagram)
    target_link_libraries(test_mermaid_import_dialog PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Sql Qt5::PrintSupport)
    if(Qt5Svg_FOUND)
        target_link_libraries(test_mermaid_import_dialog PRIVATE Qt5::Svg)
        target_compile_definitions(test_mermaid_import_dialog PRIVATE NOTEPATRA_WITH_SVG)
    endif()
    notepatra_add_qt_test(test_mermaid_import_dialog)
    set_tests_properties(test_mermaid_import_dialog PROPERTIES
        LABELS "integration;diagram" TIMEOUT 60)
endif()

# v0.1.78 — wire rust-core's cargo unit tests into ctest so the encoding /
# binary-detection regression tests run as part of release-check.sh.
# Includes the file_io UTF-16/32 BOM coverage added to fix the "UTF-16 LE
# .sql files flagged as binary" bug. cargo test in release mode mirrors what
# the production build links against, so we don't get a debug/release skew.
if(NOTEPATRA_BUILD_TESTS)
    add_test(NAME rust_core_tests
             COMMAND cargo test --release
             WORKING_DIRECTORY ${RUST_CORE_DIR})
    set_tests_properties(rust_core_tests PROPERTIES LABELS "unit;rust;encoding;v0178")
    message(STATUS "Regression test enabled — rust-core cargo test")
endif()

# ── Save As filter contract test (v0.1.87 follow-up) ──
# Asserts the user-visible end-to-end contract — picking Python in the Save As
# dropdown auto-suffixes the saved file with .py — through the same helpers
# the dialog uses. Pure-functional, no Qt event loop.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_save_as_filters.cpp")
    add_executable(test_save_as_filters
        test_save_as_filters.cpp
        src/lexerutils.cpp
        src/lexer_go.cpp
        src/lexer_kotlin.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_swift.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
        src/lexer_plaintext.cpp
        src/lexer_csv.cpp
    )
    target_include_directories(test_save_as_filters PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_save_as_filters PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::PrintSupport ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_save_as_filters PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_save_as_filters)
    set_tests_properties(test_save_as_filters PROPERTIES LABELS "smoke;saveas")
    message(STATUS "Regression test enabled — target: test_save_as_filters")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_last_dir.cpp")
    add_executable(test_last_dir test_last_dir.cpp)
    target_include_directories(test_last_dir PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_last_dir PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_last_dir)
    set_tests_properties(test_last_dir PROPERTIES LABELS "unit;saveas;lastdir")
    message(STATUS "Regression test enabled — target: test_last_dir")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_lexers_v0125.cpp")
    add_executable(test_lexers_v0125
        test_lexers_v0125.cpp
        src/lexerutils.cpp
        src/lexer_go.cpp
        src/lexer_kotlin.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_swift.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
        src/lexer_plaintext.cpp
        src/lexer_csv.cpp
    )
    target_include_directories(test_lexers_v0125 PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_lexers_v0125 PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::PrintSupport ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_lexers_v0125 PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_lexers_v0125)
    set_tests_properties(test_lexers_v0125 PROPERTIES LABELS "smoke;lexer;v0125")
    message(STATUS "Regression test enabled — target: test_lexers_v0125")
endif()

# ── v0.1.58 release validation: lexer smoke test ──
# Builds tests/comprehensive/lexer_smoke.cpp which constructs a real
# QsciScintilla widget per language, attaches the lexer returned by
# Notepatra's createLexerForLanguage(), feeds it a keyword-rich snippet,
# and verifies Scintilla reports >=2 distinct styles AND some non-zero
# styled bytes — i.e. the lexer actually classified keywords as keywords.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/tests/comprehensive/lexer_smoke.cpp")
    add_executable(test_lexer_smoke
        tests/comprehensive/lexer_smoke.cpp
        src/lexerutils.cpp
        src/lexer_go.cpp
        src/lexer_kotlin.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_swift.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
        src/lexer_plaintext.cpp
        src/lexer_csv.cpp
    )
    target_include_directories(test_lexer_smoke PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_lexer_smoke PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::PrintSupport ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_lexer_smoke PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_lexer_smoke)
    set_tests_properties(test_lexer_smoke PROPERTIES LABELS "smoke;lexer;v0158")
    message(STATUS "Regression test enabled — target: test_lexer_smoke")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_lexers.cpp")
    add_executable(test_lexers test_lexers.cpp)
    target_include_directories(test_lexers PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_lexers PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::PrintSupport
        ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_lexers PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_lexers)
    set_tests_properties(test_lexers PROPERTIES LABELS "smoke;lexer")
    message(STATUS "Regression test enabled — target: test_lexers")
endif()

# ── Noter — HTML storage layer test (27 cases) ──
# Validates atomic write, backup ring, XSS sanitizer, lock file,
# filename safety, validate-before-write, and the 12 reliability
# defenses documented in design/notes-ux/index.html SURFACE 13.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_storage.cpp")
    add_executable(test_notes_storage
        test_notes_storage.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
    )
    target_include_directories(test_notes_storage PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_notes_storage PRIVATE Qt5::Core Qt5::Network Qt5::Test)
    add_test(NAME test_notes_storage COMMAND $<TARGET_FILE:test_notes_storage>)
    set_tests_properties(test_notes_storage PROPERTIES LABELS "unit;noter;storage" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_notes_storage")
endif()

# ── Durable replace (src/atomic_write.h) ──
# Pins the contract of NpAtomic::replaceFile and — critically — carries a
# source-level guard against reintroducing the remove-then-rename idiom
# that shipped in notes_storage.cpp and ai_tools.cpp: it deleted the
# target BEFORE the rename and deleted the temp too when the rename
# failed, losing both copies of the user's file on Windows.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_atomic_write.cpp")
    add_executable(test_atomic_write test_atomic_write.cpp src/atomic_write.cpp)
    target_include_directories(test_atomic_write PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_atomic_write PRIVATE
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_link_libraries(test_atomic_write PRIVATE Qt5::Core Qt5::Test)
    add_test(NAME test_atomic_write COMMAND $<TARGET_FILE:test_atomic_write>)
    set_tests_properties(test_atomic_write PROPERTIES LABELS "unit;storage;durability" TIMEOUT 60)
    message(STATUS "Regression test enabled — target: test_atomic_write")
endif()

# ── Noter — SQLite todos + reminder engine test (172 cases) ──
# Validates schema migration, HTML action-block reindex round-trip,
# due-group classification across time boundaries, snooze + reminder
# state transitions, quick-todo creation, and the app-lifetime reminder
# service (persisted last-tick meta + unbounded catch-up digest).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_todos.cpp")
    add_executable(test_notes_todos
        test_notes_todos.cpp
        src/notes_todos.cpp
        src/notes_reminder.cpp
    )
    target_include_directories(test_notes_todos PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_notes_todos PRIVATE Qt5::Core Qt5::Sql Qt5::Test)
    add_test(NAME test_notes_todos COMMAND $<TARGET_FILE:test_notes_todos>)
    set_tests_properties(test_notes_todos PROPERTIES LABELS "unit;noter;todos")
    message(STATUS "Regression test enabled — target: test_notes_todos")
endif()

# ── Noter — sweep prompt builder + parser test (36 cases) ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_sweep_prompt.cpp")
    add_executable(test_notes_sweep_prompt
        test_notes_sweep_prompt.cpp
        src/notes_sweep_prompt.cpp
    )
    target_include_directories(test_notes_sweep_prompt PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_notes_sweep_prompt PRIVATE Qt5::Core Qt5::Test)
    add_test(NAME test_notes_sweep_prompt COMMAND $<TARGET_FILE:test_notes_sweep_prompt>)
    set_tests_properties(test_notes_sweep_prompt PROPERTIES LABELS "unit;noter;sweep")
endif()

# ── Noter — AI-Extract marked-region apply layer (v0.1.112) ──
# Headless (QGuiApplication — QTextDocument needs QtGui, not Widgets).
# Links the REAL storage sanitizer so the apply→toHtml→sanitizeBody→
# setHtml→findExtractRegion round trip is exercised end-to-end: that
# round trip is the strongest regression guard on the invisible anchor
# markers the replace-in-place re-run behavior depends on.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_extract_apply.cpp")
    add_executable(test_notes_extract_apply
        test_notes_extract_apply.cpp
        src/notes_extract_apply.cpp
        src/notes_sweep_prompt.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
    )
    target_include_directories(test_notes_extract_apply PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_notes_extract_apply PRIVATE
        Qt5::Core Qt5::Gui Qt5::Network Qt5::Test)
    add_test(NAME test_notes_extract_apply COMMAND $<TARGET_FILE:test_notes_extract_apply>)
    set_tests_properties(test_notes_extract_apply PROPERTIES
        LABELS "unit;noter;extract"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_notes_extract_apply")
endif()

# ── Noter — slide-over panels test (18 cases) ──
# v0.1.112 — also hosts the Extract reliability-layer widget tests, which
# drive the REAL NotesPanel (busy-state machine + pre-flight probe), so it
# links the same source set as test_notes_panel_widget.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_panels.cpp")
    add_executable(test_notes_panels
        test_notes_panels.cpp
        src/notes.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/notes_todos.cpp
        src/notes_reminder.cpp
        src/notes_popout.cpp
        src/notes_sweep_dialog.cpp
        src/notes_sweep_prompt.cpp
        src/notes_extract_apply.cpp
        src/notes_export.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
    )
    target_include_directories(test_notes_panels PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_notes_panels PRIVATE
        Qt5::Core Qt5::Widgets Qt5::Sql Qt5::Network Qt5::Test
        Qt5::PrintSupport)
    add_test(NAME test_notes_panels COMMAND $<TARGET_FILE:test_notes_panels>)
    set_tests_properties(test_notes_panels PROPERTIES LABELS "unit;noter;panels")
endif()

# ── Noter — NotesPanel widget integration test (v0.1.95) ──
# Heavy linkage: exercises the actual two-pane widget end-to-end via QTest
# keystrokes. Drives newMeetingNote / openNoteFile / markdown shortcuts /
# F4 toggle / Enter-on-checkbox behaviors that the unit tests can't reach.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_panel_widget.cpp")
    add_executable(test_notes_panel_widget
        test_notes_panel_widget.cpp
        src/notes.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/notes_todos.cpp
        src/notes_reminder.cpp
        src/notes_popout.cpp
        src/notes_sweep_dialog.cpp
        src/notes_sweep_prompt.cpp
        src/notes_extract_apply.cpp
        src/notes_export.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
    )
    target_include_directories(test_notes_panel_widget PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_notes_panel_widget PRIVATE
        Qt5::Core Qt5::Widgets Qt5::Sql Qt5::Network Qt5::Test
        Qt5::PrintSupport)
    add_test(NAME test_notes_panel_widget COMMAND $<TARGET_FILE:test_notes_panel_widget>)
    set_tests_properties(test_notes_panel_widget PROPERTIES
        LABELS "integration;noter;widget"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_notes_panel_widget")
endif()

# ── Noter — render-dump harness (writes PNGs for visual inspection) ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_noter_render.cpp")
    add_executable(test_noter_render
        test_noter_render.cpp
        src/notes.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/notes_todos.cpp
        src/notes_reminder.cpp
        src/notes_popout.cpp
        src/notes_sweep_dialog.cpp
        src/notes_sweep_prompt.cpp
        src/notes_extract_apply.cpp
        src/notes_export.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
    )
    target_include_directories(test_noter_render PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_noter_render PRIVATE
        Qt5::Core Qt5::Widgets Qt5::Sql Qt5::Network Qt5::Test
        Qt5::PrintSupport)
    # Originally a manual visual-dump tool; registered as a ctest since the
    # M6 discoverability gate (every Noter QShortcut must be documented in
    # the Help guide) made it pass/fail. PNG dumps still land in /tmp.
    add_test(NAME test_noter_render COMMAND $<TARGET_FILE:test_noter_render>)
    set_tests_properties(test_noter_render PROPERTIES
        LABELS "integration;noter;render"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
endif()

# ── Noter — PDF + Markdown export test (25 cases, Full edition only) ──
if(NOTEPATRA_BUILD_TESTS AND NOTEPATRA_WITH_WEBENGINE
   AND EXISTS "${CMAKE_SOURCE_DIR}/test_notes_export.cpp")
    add_executable(test_notes_export
        test_notes_export.cpp
        src/notes_export.cpp
    )
    target_include_directories(test_notes_export PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_notes_export PRIVATE
        Qt5::Core Qt5::Widgets Qt5::WebEngineWidgets Qt5::Test)
    target_compile_definitions(test_notes_export PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
    add_test(NAME test_notes_export COMMAND $<TARGET_FILE:test_notes_export>)
    set_tests_properties(test_notes_export PROPERTIES LABELS "unit;noter;export")
endif()

# ── Diagram — native-Qt render + export test (BOTH flavors; no WebEngine) ──
# v0.1.103: the diagram renders with QPainter (DiagramRender), so this test
# builds in Lite AND Full and needs no WebEngine. Renders known .npd offscreen
# and proves PNG + SVG export via the native pipeline.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_diagram_view.cpp")
    add_executable(test_diagram_view
        test_diagram_view.cpp
        src/diagram/diagram_view.cpp
        src/diagram/diagram_render.cpp
        src/diagram/npd_parser.cpp
    )
    target_include_directories(test_diagram_view PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/diagram)
    target_link_libraries(test_diagram_view PRIVATE
        Qt5::Core Qt5::Widgets Qt5::Test)
    if(Qt5Svg_FOUND)
        target_link_libraries(test_diagram_view PRIVATE Qt5::Svg)
        target_compile_definitions(test_diagram_view PRIVATE NOTEPATRA_WITH_SVG)
    endif()
    add_test(NAME test_diagram_view COMMAND $<TARGET_FILE:test_diagram_view>)
    set_tests_properties(test_diagram_view PROPERTIES LABELS "integration;diagram")
endif()

# ── npd_render — offscreen .npd → image CLI (native Qt; dev/docs utility) ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/npd_render_qt.cpp")
    add_executable(npd_render
        npd_render_qt.cpp
        src/diagram/diagram_view.cpp
        src/diagram/diagram_render.cpp
        src/diagram/npd_parser.cpp
    )
    target_include_directories(npd_render PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/diagram)
    target_link_libraries(npd_render PRIVATE
        Qt5::Core Qt5::Widgets)
    if(Qt5Svg_FOUND)
        target_link_libraries(npd_render PRIVATE Qt5::Svg)
        target_compile_definitions(npd_render PRIVATE NOTEPATRA_WITH_SVG)
    endif()
endif()

# ── Palette verification test ──
# Builds a test that verifies the EXACT Notepad++ default palette colors
# are applied to every QsciLexer — keywords #0000FF bold, comments #008000
# italic, numbers #FF8000, strings #808080, operators #000000 bold.
# This catches the Windows v0.1.1 bug where lexers tokenized correctly but
# rendered all styles as default black-on-white.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_context.cpp")
    add_executable(test_ai_context
        test_ai_context.cpp
        src/ai_context.cpp
    )
    target_include_directories(test_ai_context PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_ai_context PRIVATE Qt5::Core)
    add_test(NAME test_ai_context COMMAND $<TARGET_FILE:test_ai_context>)
    set_tests_properties(test_ai_context PROPERTIES LABELS "unit;ai")
    message(STATUS "Regression test enabled — target: test_ai_context")
endif()

# v0.1.40 — AiIntent::detectFixIntent regression test. Validates the
# "fix my json/html/sql" intent classifier that AIPanel::sendPrompt
# uses to swap in the strict-patcher system prompt for that turn.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_intent.cpp")
    add_executable(test_ai_intent
        test_ai_intent.cpp
        src/ai_intent.cpp
    )
    target_include_directories(test_ai_intent PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_ai_intent PRIVATE Qt5::Core)
    add_test(NAME test_ai_intent COMMAND $<TARGET_FILE:test_ai_intent>)
    set_tests_properties(test_ai_intent PROPERTIES LABELS "unit;ai")
    message(STATUS "Regression test enabled — target: test_ai_intent")
endif()

# AI system-prompt composition per mode: no "return only code" / "no
# visibility" sentences next to a tool catalogue; non-tool modes unchanged.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_prompt_composition.cpp")
    add_executable(test_ai_prompt_composition
        test_ai_prompt_composition.cpp
        src/ai_systemprompt.cpp
    )
    target_include_directories(test_ai_prompt_composition PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_ai_prompt_composition PRIVATE Qt5::Core)
    add_test(NAME test_ai_prompt_composition COMMAND $<TARGET_FILE:test_ai_prompt_composition>)
    set_tests_properties(test_ai_prompt_composition PROPERTIES LABELS "unit;ai" TIMEOUT 60)
endif()

# AI context budget: window derivation, token estimate, tool-result cap and
# elision order (header-only, pure).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_context_budget.cpp")
    add_executable(test_ai_context_budget
        test_ai_context_budget.cpp
        src/ai_context_budget.h
    )
    target_include_directories(test_ai_context_budget PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_ai_context_budget PRIVATE Qt5::Core)
    target_compile_definitions(test_ai_context_budget PRIVATE
        NOTEPATRA_TOKEN_SAMPLES="${CMAKE_SOURCE_DIR}/tests/fixtures/token_estimate")
    add_test(NAME test_ai_context_budget COMMAND $<TARGET_FILE:test_ai_context_budget>)
    set_tests_properties(test_ai_context_budget PROPERTIES LABELS "unit;ai" TIMEOUT 60)
endif()

# Property test of the request fitting (planRequest / fitMessages): random
# conversations from fixed seeds, checked for protocol validity, overflow,
# the tool-round reply room, idempotence and monotonicity.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_fit_fuzz.cpp")
    add_executable(test_ai_fit_fuzz
        test_ai_fit_fuzz.cpp
        src/ai_context_budget.h
    )
    target_include_directories(test_ai_fit_fuzz PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_ai_fit_fuzz PRIVATE Qt5::Core)
    add_test(NAME test_ai_fit_fuzz COMMAND $<TARGET_FILE:test_ai_fit_fuzz>)
    set_tests_properties(test_ai_fit_fuzz PROPERTIES LABELS "unit;ai" TIMEOUT 300)
endif()

# v0.1.37 — comprehensive lexer-coverage check. Walks every QsciLexer
# subclass + every Notepatra-local lexer, applies palette in Light /
# Dark / Monokai, and asserts no non-Default style falls through to
# default text colour. Prevents the "X language has unstyled keywords"
# class of bug.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_lexer_coverage.cpp")
    add_executable(test_lexer_coverage
        test_lexer_coverage.cpp
        src/npp_palette.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_go.cpp
        src/lexer_swift.cpp
        src/lexer_kotlin.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
    )
    target_include_directories(test_lexer_coverage PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_lexer_coverage PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::PrintSupport
        ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_lexer_coverage PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_lexer_coverage)
    set_tests_properties(test_lexer_coverage PROPERTIES LABELS "regression;palette")
    message(STATUS "Regression test enabled — target: test_lexer_coverage")
endif()

# v0.1.35 — AI tool-call path-safety + execution tests.
# v0.1.43 — also pulls in csvanalyst + dbconnections (used by query_sql /
# csv_query) so the test target links against Qt SQL.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_tools.cpp")
    add_executable(test_ai_tools
        test_ai_tools.cpp
        src/ai_tools.cpp
        src/path_denylist.cpp
        src/atomic_write.cpp
        src/git_tools.cpp
        src/csvanalyst.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_ai_tools PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_ai_tools PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
    add_test(NAME test_ai_tools COMMAND $<TARGET_FILE:test_ai_tools>)
    set_tests_properties(test_ai_tools PROPERTIES LABELS "unit;ai;tools")
    message(STATUS "Regression test enabled — target: test_ai_tools")
endif()

# v0.1.58 — End-to-end git-tools harness. Spins up a temp git repo, runs
# every git_* tool through AiTools::execute, asserts on the JSON wire
# shape, and exercises the error paths (no_workspace, not_a_repo, traversal,
# malformed commit refs). Also sweeps the live Notepatra repo read-only.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_tools_e2e.cpp")
    add_executable(test_git_tools_e2e
        test_git_tools_e2e.cpp
        src/ai_tools.cpp
        src/path_denylist.cpp
        src/atomic_write.cpp
        src/git_tools.cpp
        src/csvanalyst.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_git_tools_e2e PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_git_tools_e2e PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
    add_test(NAME test_git_tools_e2e COMMAND $<TARGET_FILE:test_git_tools_e2e>)
    set_tests_properties(test_git_tools_e2e PROPERTIES LABELS "integration;ai;tools;git")
    message(STATUS "Regression test enabled — target: test_git_tools_e2e")
endif()

# AI / MCP git tools with Hindi file names (quotePath, redaction, caps).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_tools_unicode.cpp")
    add_executable(test_git_tools_unicode
        test_git_tools_unicode.cpp
        src/ai_tools.cpp
        src/path_denylist.cpp
        src/atomic_write.cpp
        src/git_tools.cpp
        src/csvanalyst.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_git_tools_unicode PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_tools_unicode PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
    notepatra_add_qt_test(test_git_tools_unicode)
    set_tests_properties(test_git_tools_unicode PROPERTIES LABELS "unit;ai;tools;git;unicode" TIMEOUT 120)
endif()

# Notepatra's own git refreshes (Tahni's engine, MCP git context, AI git_status)
# never take .git/index.lock, so a terminal git at that moment never fails.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_refresh_locks.cpp")
    add_executable(test_git_refresh_locks
        test_git_refresh_locks.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/git_write.cpp
        src/ai_tools.cpp
        src/path_denylist.cpp
        src/atomic_write.cpp
        src/git_tools.cpp
        src/csvanalyst.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_git_refresh_locks PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_refresh_locks PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql Qt5::Network)
    notepatra_add_qt_test(test_git_refresh_locks)
    set_tests_properties(test_git_refresh_locks PROPERTIES LABELS "unit;git" TIMEOUT 120)
endif()

# v0.1.43 — Data Analyst Mode regression suite. Pure-logic tests for the
# DataAnalyst intent + CSV analyst + DB connections + chart renderer +
# model capability gating. Runs offscreen so QChartView can construct.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_dataanalyst.cpp")
    add_executable(test_ai_dataanalyst
        test_ai_dataanalyst.cpp
        src/ai_systemprompt.cpp
        src/ai_tools.cpp
        src/path_denylist.cpp
        src/atomic_write.cpp
        src/git_tools.cpp
        src/chartrender.cpp
        src/chart_modal.cpp
        src/chart_spec_to_vega.cpp
        src/csvanalyst.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_ai_dataanalyst PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_ai_dataanalyst PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql Qt5::Charts)
    add_test(NAME test_ai_dataanalyst COMMAND $<TARGET_FILE:test_ai_dataanalyst>)
    set_tests_properties(test_ai_dataanalyst PROPERTIES
        LABELS "unit;ai;data-analyst"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_ai_dataanalyst")
endif()

# v0.1.67 — AIPanel three-vector chat-history regression test.
#
# Verifies the per-mode partitioning introduced in v0.1.67: Chat /
# Coding / Data each get an independent m_*Messages vector, switching
# modes swaps the active vector without cross-contamination, clearChat
# clears only the active one, and the on-disk JSON format
# ({version:2, chat:[...], coding:[...], data:[...]}) round-trips.
# Also exercises the v1 migration path (flat-array → chat vector).
#
# Constructs a real AIPanel under QT_QPA_PLATFORM=offscreen — it
# therefore needs the full notepatra source tree (every dependency
# AIPanel's constructor pulls in: ai_systemprompt, ai_tools,
# dbconnections, csvanalyst, edit_plan, vega_chart_renderer,
# plugin_loader, credscrub, etc.). We use the same SOURCES glob
# notepatra uses, MINUS src/main.cpp (so the test provides its own).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_chat_history.cpp")
    # Pull every src/*.cpp + src/charts/*.cpp via glob, then strip
    # main.cpp (the test has its own main). Matches the SOURCES list
    # the notepatra executable uses.
    set(AI_CHAT_HISTORY_SOURCES ${SOURCES})
    list(FILTER AI_CHAT_HISTORY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_ai_chat_history
        test_ai_chat_history.cpp
        ${AI_CHAT_HISTORY_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_ai_chat_history rust_core)
    # AIPanel uses NOTEPATRA_VERSION in the Charts Pack install hand-off
    # — the same macro the main executable carries via target_compile_definitions.
    target_compile_definitions(test_ai_chat_history PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_ai_chat_history PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_ai_chat_history PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_ai_chat_history PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_ai_chat_history PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_ai_chat_history PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_ai_chat_history PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_ai_chat_history PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_ai_chat_history PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_ai_chat_history PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_ai_chat_history PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_ai_chat_history PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_ai_chat_history COMMAND $<TARGET_FILE:test_ai_chat_history>)
    set_tests_properties(test_ai_chat_history PROPERTIES
        LABELS "unit;ai;chat-history"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_ai_chat_history")
endif()

# ── AI write/SQL approval gate + atomic write + byte-exact rollback + truncation ──
# v0.1.114/v0.1.115 security contract. Links the REAL AIPanel + DbConnections
# (same full source set as test_ai_chat_history — main.cpp stripped) so it
# exercises the shipped writeFileAtomic / resolveApproval / undoLastApply /
# renderTruncationNotice, not a copy. Offscreen-safe: the approval gate is
# driven through host accessors, never a QMessageBox exec(). Explicit TIMEOUT
# (enable_testing has no default) so a wedged nested DB event loop can't hang CI.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_write_gate.cpp")
    set(AI_WRITE_GATE_SOURCES ${SOURCES})
    list(FILTER AI_WRITE_GATE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_ai_write_gate
        test_ai_write_gate.cpp
        ${AI_WRITE_GATE_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_ai_write_gate rust_core)
    target_compile_definitions(test_ai_write_gate PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_ai_write_gate PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_ai_write_gate PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_ai_write_gate PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_ai_write_gate PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_ai_write_gate PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_ai_write_gate PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_ai_write_gate PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_ai_write_gate PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_ai_write_gate PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_ai_write_gate PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_ai_write_gate PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_ai_write_gate COMMAND $<TARGET_FILE:test_ai_write_gate>)
    set_tests_properties(test_ai_write_gate PROPERTIES
        LABELS "unit;ai;write-gate;security"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_ai_write_gate")
endif()

# AI agent loop end to end against a local mock Ollama server (QTcpServer on
# 127.0.0.1): every turn ends within the tool budget with one final tool-less
# request; context budget; done_reason notices. No real model or cloud.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_agent_loop.cpp")
    set(AI_AGENT_LOOP_SOURCES ${SOURCES})
    list(FILTER AI_AGENT_LOOP_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_ai_agent_loop
        test_ai_agent_loop.cpp
        ${AI_AGENT_LOOP_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_ai_agent_loop rust_core)
    target_compile_definitions(test_ai_agent_loop PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_ai_agent_loop PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_ai_agent_loop PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_ai_agent_loop PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_ai_agent_loop PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_ai_agent_loop PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_ai_agent_loop PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_ai_agent_loop PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_ai_agent_loop PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_ai_agent_loop PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_ai_agent_loop PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_ai_agent_loop PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_ai_agent_loop COMMAND $<TARGET_FILE:test_ai_agent_loop>)
    set_tests_properties(test_ai_agent_loop PROPERTIES
        LABELS "integration;ai;agent-loop"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 900)  # slowest measured under load: 276 s (Full); 2x that, x1.5 for Windows = 828
endif()

# Agent project commands (run_project_command): the tool, its argument
# checks, the risk warnings, the output pipeline, the process-tree kill and
# the AI panel's approval card, driven against a local mock Ollama server.
# Nothing runs without the card's Run; no real model or cloud.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_agent_run_command.cpp")
    set(AGENT_RUN_COMMAND_SOURCES ${SOURCES})
    list(FILTER AGENT_RUN_COMMAND_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_agent_run_command
        test_agent_run_command.cpp
        ${AGENT_RUN_COMMAND_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_agent_run_command rust_core)
    target_compile_definitions(test_agent_run_command PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_agent_run_command PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_agent_run_command PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_agent_run_command PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_agent_run_command PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_agent_run_command PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_agent_run_command PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_agent_run_command PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_agent_run_command PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_agent_run_command PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_agent_run_command PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_agent_run_command PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_agent_run_command COMMAND $<TARGET_FILE:test_agent_run_command>)
    set_tests_properties(test_agent_run_command PROPERTIES
        LABELS "integration;ai;agent-loop"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 600)
endif()

# v0.1.68 — integration test for AI dock auto-exit-fullscreen on tab
# switching. Drives a real MainWindow under offscreen Qt and verifies
# the four user-facing scenarios: openFile, programmatic setCurrentIndex
# (Ctrl+Tab equivalent), Ctrl+N (must STAY fullscreen per v0.1.61 UX),
# and openFile against an already-open path. Needs the full SOURCES
# set because MainWindow's construction graph pulls in everything.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_fullscreen_exit.cpp")
    set(AI_FULLSCREEN_EXIT_SOURCES ${SOURCES})
    list(FILTER AI_FULLSCREEN_EXIT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_ai_fullscreen_exit
        test_ai_fullscreen_exit.cpp
        ${AI_FULLSCREEN_EXIT_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_ai_fullscreen_exit rust_core)
    target_compile_definitions(test_ai_fullscreen_exit PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_ai_fullscreen_exit PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_ai_fullscreen_exit PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_ai_fullscreen_exit PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_ai_fullscreen_exit PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_ai_fullscreen_exit PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_ai_fullscreen_exit PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_ai_fullscreen_exit PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_ai_fullscreen_exit PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_ai_fullscreen_exit PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_ai_fullscreen_exit PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_ai_fullscreen_exit PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_ai_fullscreen_exit COMMAND $<TARGET_FILE:test_ai_fullscreen_exit>)
    set_tests_properties(test_ai_fullscreen_exit PROPERTIES
        LABELS "integration;ai;fullscreen;v0168"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_ai_fullscreen_exit")
endif()

# Preview pane: pure renderers (Markdown / .ipynb / "-- %%" SQL cell split).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_notebook_render.cpp")
    add_executable(test_notebook_render test_notebook_render.cpp src/notebook_render.cpp)
    target_include_directories(test_notebook_render PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_notebook_render PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets)
    notepatra_add_qt_test(test_notebook_render)
    set_tests_properties(test_notebook_render PROPERTIES LABELS "unit;preview" TIMEOUT 60)
    message(STATUS "Regression test enabled — target: test_notebook_render")
endif()

# Preview pane integration: drives a real MainWindow (Markdown, HTML, .ipynb,
# SQL notebook cells against a scratch SQLite, theme switch, Ctrl+Return).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_preview_pane.cpp")
    set(PREVIEW_PANE_SOURCES ${SOURCES})
    list(FILTER PREVIEW_PANE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_preview_pane
        test_preview_pane.cpp
        ${PREVIEW_PANE_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_preview_pane rust_core)
    target_compile_definitions(test_preview_pane PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_preview_pane PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_preview_pane PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        Qt5::Test
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_preview_pane PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_preview_pane PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_preview_pane PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_preview_pane PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_preview_pane PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_preview_pane PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_preview_pane PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_preview_pane PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_preview_pane PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_preview_pane COMMAND $<TARGET_FILE:test_preview_pane>)
    set_tests_properties(test_preview_pane PROPERTIES
        LABELS "integration;preview"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_preview_pane")
endif()

# Preview pane open/closed + splitter sizes survive a relaunch (two MainWindows).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_preview_persist.cpp")
    set(PREVIEW_PERSIST_SOURCES ${SOURCES})
    list(FILTER PREVIEW_PERSIST_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_preview_persist
        test_preview_persist.cpp
        ${PREVIEW_PERSIST_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_preview_persist rust_core)
    target_compile_definitions(test_preview_persist PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_preview_persist PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_preview_persist PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        Qt5::Test
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_preview_persist PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_preview_persist PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_preview_persist PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_preview_persist PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_preview_persist PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_preview_persist PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_preview_persist PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_preview_persist PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_preview_persist PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_preview_persist COMMAND $<TARGET_FILE:test_preview_persist>)
    set_tests_properties(test_preview_persist PROPERTIES
        LABELS "integration;preview"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_preview_persist")
endif()

# ─── Change-history strip (v0.1.91) ─────────────────────────────────────
# Asserts Notepad++-style orange-on-edit / green-on-save behaviour against
# Notepatra's actual Editor class. Reuses the same source set as the
# fullscreen test (it needs everything Editor links to).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_change_history.cpp")
    set(CHANGE_HISTORY_SOURCES ${SOURCES})
    list(FILTER CHANGE_HISTORY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_change_history
        test_change_history.cpp
        ${CHANGE_HISTORY_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_change_history rust_core)
    target_compile_definitions(test_change_history PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_change_history PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_change_history PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_change_history PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_change_history PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_change_history PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_change_history PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_change_history PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_change_history PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_change_history PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_change_history PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_change_history PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_change_history COMMAND $<TARGET_FILE:test_change_history>)
    set_tests_properties(test_change_history PROPERTIES
        LABELS "integration;editor;changehistory;v0191"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_change_history")
endif()

# Same flow but through MainWindow + TabManager — catches issues where the
# real UI path resets markers that the bare Editor test doesn't see.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_change_history_mainwindow.cpp")
    set(CHANGE_HISTORY_MW_SOURCES ${SOURCES})
    list(FILTER CHANGE_HISTORY_MW_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_change_history_mainwindow
        test_change_history_mainwindow.cpp
        ${CHANGE_HISTORY_MW_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_change_history_mainwindow rust_core)
    target_compile_definitions(test_change_history_mainwindow PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_change_history_mainwindow PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_change_history_mainwindow PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_change_history_mainwindow PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_change_history_mainwindow PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_change_history_mainwindow PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_change_history_mainwindow PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_change_history_mainwindow PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_change_history_mainwindow PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_change_history_mainwindow PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_change_history_mainwindow PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_change_history_mainwindow PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_change_history_mainwindow COMMAND $<TARGET_FILE:test_change_history_mainwindow>)
    set_tests_properties(test_change_history_mainwindow PROPERTIES
        LABELS "integration;mainwindow;changehistory;v0191"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_change_history_mainwindow")
endif()

# ─── restoreSession unreadable-file corruption (v0.1.104) ───────────────
# Asserts that a session whose 2nd tab points at an exists()-but-unreadable
# file does NOT clobber the 1st tab's buffer (the openFile()-appended-no-tab
# aliasing bug). Needs the full SOURCES set because it builds a real
# MainWindow whose ctor runs restoreSession().
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_restore_session_unreadable.cpp")
    set(RESTORE_UNREADABLE_SOURCES ${SOURCES})
    list(FILTER RESTORE_UNREADABLE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_restore_session_unreadable
        test_restore_session_unreadable.cpp
        ${RESTORE_UNREADABLE_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_restore_session_unreadable rust_core)
    target_compile_definitions(test_restore_session_unreadable PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_restore_session_unreadable PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_restore_session_unreadable PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_restore_session_unreadable PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_restore_session_unreadable PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_restore_session_unreadable PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_restore_session_unreadable PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_restore_session_unreadable PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_restore_session_unreadable PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_restore_session_unreadable PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_restore_session_unreadable PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_restore_session_unreadable PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_restore_session_unreadable COMMAND $<TARGET_FILE:test_restore_session_unreadable>)
    set_tests_properties(test_restore_session_unreadable PROPERTIES
        LABELS "integration;mainwindow;session;restore;v0104"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_restore_session_unreadable")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_cold_start_order.cpp")
    set(COLD_START_SOURCES ${SOURCES})
    list(FILTER COLD_START_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_cold_start_order
        test_cold_start_order.cpp
        ${COLD_START_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_cold_start_order rust_core)
    target_compile_definitions(test_cold_start_order PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_cold_start_order PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_cold_start_order PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_cold_start_order PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_cold_start_order PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_cold_start_order PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_cold_start_order PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_cold_start_order PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_cold_start_order PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_cold_start_order PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_cold_start_order PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_cold_start_order PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_cold_start_order COMMAND $<TARGET_FILE:test_cold_start_order>)
    set_tests_properties(test_cold_start_order PROPERTIES
        LABELS "integration;mainwindow;session;startup;coldstart"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_cold_start_order")
endif()

# D2 (win-open-ghost) — remote-open: non-blocking pipe drain + activation
# before deferred file loads. Pure local-socket IPC, fully offline.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_remote_open.cpp")
    set(REMOTE_OPEN_SOURCES ${SOURCES})
    list(FILTER REMOTE_OPEN_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_remote_open
        test_remote_open.cpp
        ${REMOTE_OPEN_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_remote_open rust_core)
    target_compile_definitions(test_remote_open PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_remote_open PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_remote_open PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_remote_open PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_remote_open PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_remote_open PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_remote_open PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_remote_open PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_remote_open PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_remote_open PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_remote_open PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_remote_open PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_remote_open COMMAND $<TARGET_FILE:test_remote_open>)
    set_tests_properties(test_remote_open PROPERTIES
        LABELS "integration;mainwindow;remoteopen;singleinstance"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_remote_open")
endif()

# macOS Finder/Dock opens: QEvent::FileOpen routed into MainWindow, queued pre-window.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_file_open_event.cpp")
    set(FILE_OPEN_EVENT_SOURCES ${SOURCES})
    list(FILTER FILE_OPEN_EVENT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_file_open_event
        test_file_open_event.cpp
        ${FILE_OPEN_EVENT_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_file_open_event rust_core)
    target_compile_definitions(test_file_open_event PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
    )
    target_include_directories(test_file_open_event PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_file_open_event PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_file_open_event PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_file_open_event PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_file_open_event PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_file_open_event PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_file_open_event PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_file_open_event PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_file_open_event PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_file_open_event PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_file_open_event PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_file_open_event COMMAND $<TARGET_FILE:test_file_open_event>)
    set_tests_properties(test_file_open_event PROPERTIES
        LABELS "integration;mainwindow;macos;fileopen"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_file_open_event")
endif()

# Menu shortcut collisions, macOS menu roles, Welcome cards + Help entries, no emoji.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_shortcuts_discoverability.cpp")
    set(SHORTCUTS_DISCOVERABILITY_SOURCES ${SOURCES})
    list(FILTER SHORTCUTS_DISCOVERABILITY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_shortcuts_discoverability
        test_shortcuts_discoverability.cpp
        ${SHORTCUTS_DISCOVERABILITY_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_shortcuts_discoverability rust_core)
    target_compile_definitions(test_shortcuts_discoverability PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
    )
    target_include_directories(test_shortcuts_discoverability PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_shortcuts_discoverability PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_shortcuts_discoverability PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_shortcuts_discoverability PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_shortcuts_discoverability PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_shortcuts_discoverability PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_shortcuts_discoverability PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_shortcuts_discoverability PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_shortcuts_discoverability PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_shortcuts_discoverability PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_shortcuts_discoverability PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_shortcuts_discoverability COMMAND $<TARGET_FILE:test_shortcuts_discoverability>)
    set_tests_properties(test_shortcuts_discoverability PROPERTIES
        LABELS "integration;mainwindow;macos;shortcuts;welcome"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_shortcuts_discoverability")
endif()

# Compact (macOS) menu bar vs the full one: titles, nesting, same actions.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_menubar_layout.cpp")
    set(MENUBAR_LAYOUT_SOURCES ${SOURCES})
    list(FILTER MENUBAR_LAYOUT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_menubar_layout
        test_menubar_layout.cpp
        ${MENUBAR_LAYOUT_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_menubar_layout rust_core)
    target_compile_definitions(test_menubar_layout PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_menubar_layout PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_menubar_layout PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_menubar_layout PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_menubar_layout PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_menubar_layout PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_menubar_layout PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_menubar_layout PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_menubar_layout PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_menubar_layout PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_menubar_layout PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_menubar_layout PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_menubar_layout COMMAND $<TARGET_FILE:test_menubar_layout>)
    set_tests_properties(test_menubar_layout PROPERTIES
        LABELS "integration;mainwindow;macos;menus"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_menubar_layout")
endif()

# No two items of one menu or one Find-dialog page share an Alt letter.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_menu_mnemonics.cpp")
    set(MENU_MNEMONICS_SOURCES ${SOURCES})
    list(FILTER MENU_MNEMONICS_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_menu_mnemonics
        test_menu_mnemonics.cpp
        ${MENU_MNEMONICS_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_menu_mnemonics rust_core)
    target_compile_definitions(test_menu_mnemonics PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_menu_mnemonics PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_menu_mnemonics PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_menu_mnemonics PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_menu_mnemonics PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_menu_mnemonics PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_menu_mnemonics PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_menu_mnemonics PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_menu_mnemonics PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_menu_mnemonics PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_menu_mnemonics PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_menu_mnemonics PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_menu_mnemonics COMMAND $<TARGET_FILE:test_menu_mnemonics>)
    set_tests_properties(test_menu_mnemonics PROPERTIES
        LABELS "integration;mainwindow;menus;i18n"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_menu_mnemonics")
endif()

# Files opened at startup or with File > New take the theme, System included.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_editor_theme_startup.cpp")
    set(THEME_STARTUP_SOURCES ${SOURCES})
    list(FILTER THEME_STARTUP_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_editor_theme_startup
        test_editor_theme_startup.cpp
        ${THEME_STARTUP_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_editor_theme_startup rust_core)
    target_compile_definitions(test_editor_theme_startup PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_editor_theme_startup PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_editor_theme_startup PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_editor_theme_startup PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_editor_theme_startup PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_editor_theme_startup PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_editor_theme_startup PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_editor_theme_startup PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_editor_theme_startup PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_editor_theme_startup PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_editor_theme_startup PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_editor_theme_startup PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_editor_theme_startup COMMAND $<TARGET_FILE:test_editor_theme_startup>)
    set_tests_properties(test_editor_theme_startup PROPERTIES
        LABELS "integration;mainwindow;theme"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_editor_theme_startup")
endif()

# D3 (win-open-ghost) — status-bar word count: cached + debounced + capped.
# Sections 6/7 are QElapsedTimer ceilings that fail on the old regex path.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_statusbar_wordcount_perf.cpp")
    set(WORDCOUNT_PERF_SOURCES ${SOURCES})
    list(FILTER WORDCOUNT_PERF_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_statusbar_wordcount_perf
        test_statusbar_wordcount_perf.cpp
        ${WORDCOUNT_PERF_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_statusbar_wordcount_perf rust_core)
    target_compile_definitions(test_statusbar_wordcount_perf PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_statusbar_wordcount_perf PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_statusbar_wordcount_perf PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_statusbar_wordcount_perf PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_statusbar_wordcount_perf PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_statusbar_wordcount_perf PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_statusbar_wordcount_perf PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_statusbar_wordcount_perf PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_statusbar_wordcount_perf PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_statusbar_wordcount_perf PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_statusbar_wordcount_perf PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_statusbar_wordcount_perf PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_statusbar_wordcount_perf COMMAND $<TARGET_FILE:test_statusbar_wordcount_perf>)
    set_tests_properties(test_statusbar_wordcount_perf PROPERTIES
        LABELS "integration;statusbar;perf;d3"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_statusbar_wordcount_perf")
endif()

# D4 (win-open-ghost) — bulk setText guard: ScopedBulkLoad + the >1000-line
# threshold keep wholesale loads out of the per-line change-history loop.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_bulk_settext_guard.cpp")
    set(BULK_SETTEXT_SOURCES ${SOURCES})
    list(FILTER BULK_SETTEXT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_bulk_settext_guard
        test_bulk_settext_guard.cpp
        ${BULK_SETTEXT_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_bulk_settext_guard rust_core)
    target_compile_definitions(test_bulk_settext_guard PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_bulk_settext_guard PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_bulk_settext_guard PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_bulk_settext_guard PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_bulk_settext_guard PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_bulk_settext_guard PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_bulk_settext_guard PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_bulk_settext_guard PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_bulk_settext_guard PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_bulk_settext_guard PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_bulk_settext_guard PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_bulk_settext_guard PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_bulk_settext_guard COMMAND $<TARGET_FILE:test_bulk_settext_guard>)
    set_tests_properties(test_bulk_settext_guard PROPERTIES
        LABELS "integration;editor;changehistory;perf;d4"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_bulk_settext_guard")
endif()

# D5 (win-open-ghost) — pre-show modal hygiene: no exec() before first show;
# watcher prompts coalesce/debounce/defer. Modal drives are guarded.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_preshow_modal_hygiene.cpp")
    set(PRESHOW_MODAL_SOURCES ${SOURCES})
    list(FILTER PRESHOW_MODAL_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_preshow_modal_hygiene
        test_preshow_modal_hygiene.cpp
        ${PRESHOW_MODAL_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_preshow_modal_hygiene rust_core)
    target_compile_definitions(test_preshow_modal_hygiene PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_preshow_modal_hygiene PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_preshow_modal_hygiene PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_preshow_modal_hygiene PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_preshow_modal_hygiene PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_preshow_modal_hygiene PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_preshow_modal_hygiene PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_preshow_modal_hygiene PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_preshow_modal_hygiene PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_preshow_modal_hygiene PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_preshow_modal_hygiene PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_preshow_modal_hygiene PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_preshow_modal_hygiene COMMAND $<TARGET_FILE:test_preshow_modal_hygiene>)
    set_tests_properties(test_preshow_modal_hygiene PROPERTIES
        LABELS "integration;mainwindow;modal;preshow;d5"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_preshow_modal_hygiene")
endif()

# Watcher prompt branches (re-verify fix wave): Yes-reload, File Deleted
# keep/remove, cross-path one-at-a-time deferral, closeTab-modal gate (UAF).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_watcher_prompts.cpp")
    set(WATCHER_PROMPTS_SOURCES ${SOURCES})
    list(FILTER WATCHER_PROMPTS_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_watcher_prompts
        test_watcher_prompts.cpp
        ${WATCHER_PROMPTS_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_watcher_prompts rust_core)
    target_compile_definitions(test_watcher_prompts PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_watcher_prompts PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_watcher_prompts PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_watcher_prompts PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_watcher_prompts PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_watcher_prompts PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_watcher_prompts PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_watcher_prompts PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_watcher_prompts PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_watcher_prompts PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_watcher_prompts PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_watcher_prompts PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_watcher_prompts COMMAND $<TARGET_FILE:test_watcher_prompts>)
    set_tests_properties(test_watcher_prompts PROPERTIES
        LABELS "integration;mainwindow;watcher;modal"
        TIMEOUT 300
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_watcher_prompts")
endif()

# The test suite never runs the startup update check: decision table, a real
# MainWindow with/without NOTEPATRA_NO_UPDATE_CHECK, and a guard that lists
# every registered test (ctest --show-only) and fails if one lacks the variable
# (see the block at the end of this file).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_startup_update_check.cpp")
    set(STARTUP_UPDATE_CHECK_SOURCES ${SOURCES})
    list(FILTER STARTUP_UPDATE_CHECK_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_startup_update_check
        test_startup_update_check.cpp
        ${STARTUP_UPDATE_CHECK_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_startup_update_check rust_core)
    target_compile_definitions(test_startup_update_check PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_startup_update_check PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_startup_update_check PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_startup_update_check PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_startup_update_check PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_startup_update_check PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_startup_update_check PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_startup_update_check PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_startup_update_check PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_startup_update_check PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_startup_update_check PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_startup_update_check PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_startup_update_check
        COMMAND $<TARGET_FILE:test_startup_update_check>
                ${CMAKE_CTEST_COMMAND} ${CMAKE_BINARY_DIR} "$<CONFIG>")
    set_tests_properties(test_startup_update_check PROPERTIES
        LABELS "integration;mainwindow;updates"
        TIMEOUT 120
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_startup_update_check")
endif()

# D6 (win-open-ghost) — single-instance ACK protocol + hung-primary fallback.
# Protocol-only: links just singleinstance.cpp, no GUI.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_single_instance.cpp")
    if(NOT TARGET Threads::Threads)
        find_package(Threads REQUIRED)
    endif()
    add_executable(test_single_instance test_single_instance.cpp src/singleinstance.cpp)
    target_include_directories(test_single_instance PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_single_instance PRIVATE Qt5::Core Qt5::Network Threads::Threads)
    notepatra_add_qt_test(test_single_instance)
    set_tests_properties(test_single_instance PROPERTIES
        LABELS "unit;singleinstance;d6" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_single_instance")
endif()

# Workspace-root scoping. FileExplorer::workspaceRoot() must stay empty until
# the user opens a folder — conflating it with the tree's display root (which
# defaults to $HOME) made search_project walk the whole user profile and
# disarmed the AI CSV sandbox guard.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_workspace_root.cpp")
    add_executable(test_workspace_root test_workspace_root.cpp src/fileexplorer.cpp)
    target_include_directories(test_workspace_root PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_workspace_root PRIVATE Qt5::Widgets Qt5::Test)
    notepatra_add_qt_test(test_workspace_root)
    set_tests_properties(test_workspace_root PROPERTIES LABELS "smoke;privacy;mcp")
    message(STATUS "Regression test enabled — target: test_workspace_root")
endif()

# D7 (win-open-ghost) — CLI arg parse contract (the Windows wide-argv fix
# feeds QCoreApplication::arguments() into this parser).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_cli_args.cpp")
    add_executable(test_cli_args test_cli_args.cpp src/cliargs.cpp)
    target_include_directories(test_cli_args PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_cli_args PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_cli_args)
    set_tests_properties(test_cli_args PROPERTIES LABELS "smoke;cli;d7")
    message(STATUS "Regression test enabled — target: test_cli_args")
endif()

# D7 (win-open-ghost) — async-signal-safe crash flag write/read cycle.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_crash_flag.cpp")
    add_executable(test_crash_flag test_crash_flag.cpp src/crashflag.cpp)
    target_include_directories(test_crash_flag PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_crash_flag PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_crash_flag)
    set_tests_properties(test_crash_flag PROPERTIES LABELS "smoke;crash;d7")
    message(STATUS "Regression test enabled — target: test_crash_flag")
endif()

# D6 (win-open-ghost) — standalone/--new windows never read or write
# session or recovery state (hung-primary fallback safety).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_standalone_window.cpp")
    set(STANDALONE_WINDOW_SOURCES ${SOURCES})
    list(FILTER STANDALONE_WINDOW_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_standalone_window
        test_standalone_window.cpp
        ${STANDALONE_WINDOW_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_standalone_window rust_core)
    target_compile_definitions(test_standalone_window PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_standalone_window PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_standalone_window PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_standalone_window PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_standalone_window PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_standalone_window PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_standalone_window PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_standalone_window PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_standalone_window PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_standalone_window PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_standalone_window PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_standalone_window PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_standalone_window COMMAND $<TARGET_FILE:test_standalone_window>)
    set_tests_properties(test_standalone_window PROPERTIES
        LABELS "integration;mainwindow;session;singleinstance;d6"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_standalone_window")
endif()

# D7 (win-open-ghost) — .crash_flag survives MainWindow construction
# (surfaced by main() post-show, not silently wiped); legacy recovery_*
# residue cleaned; dead crash-recovery modal stays dead.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_crash_notice_mainwindow.cpp")
    set(CRASH_NOTICE_SOURCES ${SOURCES})
    list(FILTER CRASH_NOTICE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_crash_notice_mainwindow
        test_crash_notice_mainwindow.cpp
        ${CRASH_NOTICE_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_crash_notice_mainwindow rust_core)
    target_compile_definitions(test_crash_notice_mainwindow PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_crash_notice_mainwindow PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_crash_notice_mainwindow PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_crash_notice_mainwindow PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_crash_notice_mainwindow PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_crash_notice_mainwindow PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_crash_notice_mainwindow PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_crash_notice_mainwindow PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_crash_notice_mainwindow PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_crash_notice_mainwindow PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_crash_notice_mainwindow PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_crash_notice_mainwindow PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_crash_notice_mainwindow COMMAND $<TARGET_FILE:test_crash_notice_mainwindow>)
    set_tests_properties(test_crash_notice_mainwindow PROPERTIES
        LABELS "integration;mainwindow;crash;d7"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_crash_notice_mainwindow")
endif()

# v0.1.133 — Noter startup touches ~/Documents only when config says Noter
# is in use (macOS Documents prompt froze the GUI thread at launch).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_noter_startup_lazy.cpp")
    set(NOTER_LAZY_SOURCES ${SOURCES})
    list(FILTER NOTER_LAZY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_noter_startup_lazy
        test_noter_startup_lazy.cpp
        ${NOTER_LAZY_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_noter_startup_lazy rust_core)
    target_compile_definitions(test_noter_startup_lazy PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_noter_startup_lazy PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_noter_startup_lazy PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_noter_startup_lazy PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_noter_startup_lazy PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_noter_startup_lazy PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_noter_startup_lazy PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_noter_startup_lazy PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_noter_startup_lazy PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_noter_startup_lazy PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_noter_startup_lazy PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_noter_startup_lazy PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_noter_startup_lazy COMMAND $<TARGET_FILE:test_noter_startup_lazy>)
    set_tests_properties(test_noter_startup_lazy PROPERTIES
        LABELS "integration;mainwindow;noter"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_noter_startup_lazy")
endif()

# v0.1.133 — a Noter root the OS will not open shows a notice, not an empty list.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_noter_access_notice.cpp")
    add_executable(test_noter_access_notice
        test_noter_access_notice.cpp
        src/notes.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/notes_todos.cpp
        src/notes_reminder.cpp
        src/notes_popout.cpp
        src/notes_sweep_dialog.cpp
        src/notes_sweep_prompt.cpp
        src/notes_extract_apply.cpp
        src/notes_export.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
    )
    target_include_directories(test_noter_access_notice PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_noter_access_notice PRIVATE
        Qt5::Core Qt5::Widgets Qt5::Sql Qt5::Network Qt5::Test
        Qt5::PrintSupport)
    add_test(NAME test_noter_access_notice COMMAND $<TARGET_FILE:test_noter_access_notice>)
    set_tests_properties(test_noter_access_notice PROPERTIES
        LABELS "integration;noter;widget"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_noter_access_notice")
endif()

# D8 (win-open-ghost) — session autosave change-detection (idle ticks
# are free), atomic session.json write, .restoring marker PID liveness.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_session_autosave_guard.cpp")
    set(AUTOSAVE_GUARD_SOURCES ${SOURCES})
    list(FILTER AUTOSAVE_GUARD_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_session_autosave_guard
        test_session_autosave_guard.cpp
        ${AUTOSAVE_GUARD_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_session_autosave_guard rust_core)
    target_compile_definitions(test_session_autosave_guard PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_session_autosave_guard PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_session_autosave_guard PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_session_autosave_guard PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_session_autosave_guard PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_session_autosave_guard PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_session_autosave_guard PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_session_autosave_guard PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_session_autosave_guard PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_session_autosave_guard PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_session_autosave_guard PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_session_autosave_guard PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_session_autosave_guard COMMAND $<TARGET_FILE:test_session_autosave_guard>)
    set_tests_properties(test_session_autosave_guard PROPERTIES
        LABELS "integration;mainwindow;session;perf;d8"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_session_autosave_guard")
endif()

# v0.1.141 big documents in the main window: View > Word Wrap / Zoom keep a big
# tab light, autosave keeps big buffers out of session.json (snapshot files),
# crash + restore brings them back byte for byte without reading the file,
# and idle ticks write neither config.json nor session.json.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_large_session.cpp")
    set(LARGE_SESSION_SOURCES ${SOURCES})
    list(FILTER LARGE_SESSION_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_large_session
        test_large_session.cpp
        ${LARGE_SESSION_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_large_session rust_core)
    target_compile_definitions(test_large_session PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_large_session PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_large_session PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_large_session PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_large_session PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_large_session PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_large_session PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_large_session PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_large_session PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_large_session PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_large_session PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_large_session PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_large_session COMMAND $<TARGET_FILE:test_large_session>)
    set_tests_properties(test_large_session PROPERTIES
        LABELS "integration;mainwindow;session;perf;large-file"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;NOTEPATRA_NO_UPDATE_CHECK=1"
        RUN_SERIAL TRUE
        TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_large_session")
endif()

# v0.1.141 edit journal: every change to an unsaved buffer reaches disk
# within ~100 ms, whatever its size. A child window edits on a timer and is
# killed at random moments; the restore must be byte for byte one of its
# states, no older than 250 ms. Also torn and corrupted records, a base file
# changed after the crash, a kill mid-copy, MCP reads and Find in a long-line
# view, and no stall while typing into 200 MB.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_edit_journal.cpp")
    set(EDIT_JOURNAL_SOURCES ${SOURCES})
    list(FILTER EDIT_JOURNAL_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_edit_journal
        test_edit_journal.cpp
        ${EDIT_JOURNAL_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_edit_journal rust_core)
    target_compile_definitions(test_edit_journal PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_edit_journal PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_edit_journal PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_edit_journal PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_edit_journal PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_edit_journal PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_edit_journal PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_edit_journal PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_edit_journal PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_edit_journal PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_edit_journal PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_edit_journal PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_edit_journal COMMAND $<TARGET_FILE:test_edit_journal>)
    set_tests_properties(test_edit_journal PROPERTIES
        LABELS "integration;mainwindow;session;perf;large-file"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;NOTEPATRA_NO_UPDATE_CHECK=1"
        RUN_SERIAL TRUE
        TIMEOUT 900)
    message(STATUS "Regression test enabled — target: test_edit_journal")
endif()

# Rename must refuse to overwrite an existing file (tab menu + File > Rename).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_rename_tab_file.cpp")
    set(RENAME_TAB_SOURCES ${SOURCES})
    list(FILTER RENAME_TAB_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_rename_tab_file
        test_rename_tab_file.cpp
        ${RENAME_TAB_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_rename_tab_file rust_core)
    target_compile_definitions(test_rename_tab_file PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_rename_tab_file PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_rename_tab_file PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_rename_tab_file PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_rename_tab_file PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_rename_tab_file PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_rename_tab_file PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_rename_tab_file PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_rename_tab_file PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_rename_tab_file PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_rename_tab_file PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_rename_tab_file PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_rename_tab_file COMMAND $<TARGET_FILE:test_rename_tab_file>)
    set_tests_properties(test_rename_tab_file PROPERTIES
        LABELS "integration;mainwindow;rename"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_rename_tab_file")
endif()

# v0.1.133 — MCP tools against the real MainWindow host (menu functions,
# one undo step, approval card clicks).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_host_tools.cpp")
    set(MCP_HOST_TOOLS_SOURCES ${SOURCES})
    list(FILTER MCP_HOST_TOOLS_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_mcp_host_tools
        test_mcp_host_tools.cpp
        ${MCP_HOST_TOOLS_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_mcp_host_tools rust_core)
    target_compile_definitions(test_mcp_host_tools PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_mcp_host_tools PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_mcp_host_tools PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_mcp_host_tools PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_mcp_host_tools PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_mcp_host_tools PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_mcp_host_tools PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_mcp_host_tools PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_mcp_host_tools PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_mcp_host_tools PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_mcp_host_tools PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_mcp_host_tools PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_mcp_host_tools COMMAND $<TARGET_FILE:test_mcp_host_tools>)
    set_tests_properties(test_mcp_host_tools PROPERTIES
        LABELS "integration;mainwindow;mcp"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 240)
    message(STATUS "Regression test enabled — target: test_mcp_host_tools")
endif()

# v0.1.141: mcp_bridge.cpp hands the git verbs to mcp_bridge_git.cpp, which
# runs them through the shared GitEngine. Every target that compiles the
# bridge lists these too.
set(NOTEPATRA_MCP_GIT_SOURCES
    src/mcp_bridge_git.cpp
    src/git_engine.cpp
    src/git_ssh.cpp
    src/git_engine_extra.cpp
    src/git_engine_undo.cpp
    src/git_engine_registry.cpp
    src/git_activity.cpp)

# v0.1.133 Phase 3 MCP tools (git writes, Noter, settings, data, REST): the
# bridge against a fake host, and the real MainWindow host against a temp
# git repo, an isolated Noter folder and config, in-memory SQLite and a
# loopback HTTP server.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_bridge_control.cpp")
    add_executable(test_mcp_bridge_control
        test_mcp_bridge_control.cpp
        src/mcp_bridge.cpp
        ${NOTEPATRA_MCP_GIT_SOURCES}
        src/path_denylist.cpp
        src/singleinstance.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/diagram/npd_parser.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_mcp_bridge_control PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_mcp_bridge_control PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_link_libraries(test_mcp_bridge_control PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Concurrent Qt5::Sql)
    notepatra_add_qt_test(test_mcp_bridge_control)
    set_tests_properties(test_mcp_bridge_control PROPERTIES
        LABELS "unit;mcp;ipc" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_mcp_bridge_control")
endif()
# v0.1.141: the MCP git verbs through the real bridge and GitEngine against
# temp repositories and a bare "server" (isolated git config, no network).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_git_engine.cpp")
    add_executable(test_mcp_git_engine
        test_mcp_git_engine.cpp
        src/mcp_bridge.cpp
        ${NOTEPATRA_MCP_GIT_SOURCES}
        src/path_denylist.cpp
        src/singleinstance.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/diagram/npd_parser.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_mcp_git_engine PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_mcp_git_engine PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_link_libraries(test_mcp_git_engine PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Concurrent Qt5::Sql)
    notepatra_add_qt_test(test_mcp_git_engine)
    set_tests_properties(test_mcp_git_engine PROPERTIES
        LABELS "unit;mcp;git;engine" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_mcp_git_engine")
endif()
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_host_control.cpp")
    set(MCP_HOST_CONTROL_SOURCES ${SOURCES})
    list(FILTER MCP_HOST_CONTROL_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_mcp_host_control
        test_mcp_host_control.cpp
        ${MCP_HOST_CONTROL_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_mcp_host_control rust_core)
    target_compile_definitions(test_mcp_host_control PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_mcp_host_control PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_mcp_host_control PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_mcp_host_control PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_mcp_host_control PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_mcp_host_control PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_mcp_host_control PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_mcp_host_control PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_mcp_host_control PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_mcp_host_control PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_mcp_host_control PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_mcp_host_control PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_mcp_host_control COMMAND $<TARGET_FILE:test_mcp_host_control>)
    set_tests_properties(test_mcp_host_control PROPERTIES
        LABELS "integration;mainwindow;mcp"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_mcp_host_control")
endif()

# v0.1.141: the MCP SQL reads run off the GUI thread. The real window's bridge:
# the event loop turns during a slow query and a 20 MB CSV load, a disconnect
# or the editor-side timeout interrupts the query and sends nothing, requests
# at once answer independently, closing the window mid-query neither hangs
# nor crashes. Temp HOME, temp CSV and SQLite files only.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_sql_async.cpp")
    set(MCP_SQL_ASYNC_SOURCES ${SOURCES})
    list(FILTER MCP_SQL_ASYNC_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_mcp_sql_async
        test_mcp_sql_async.cpp
        ${MCP_SQL_ASYNC_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_mcp_sql_async rust_core)
    target_compile_definitions(test_mcp_sql_async PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_mcp_sql_async PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_mcp_sql_async PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_mcp_sql_async PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_mcp_sql_async PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_mcp_sql_async PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_mcp_sql_async PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_mcp_sql_async PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_mcp_sql_async PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_mcp_sql_async PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_mcp_sql_async PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_mcp_sql_async PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_mcp_sql_async COMMAND $<TARGET_FILE:test_mcp_sql_async>)
    set_tests_properties(test_mcp_sql_async PROPERTIES
        LABELS "integration;mainwindow;mcp;sql"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 240)
    message(STATUS "Regression test enabled — target: test_mcp_sql_async")
endif()

# Diagram tabs survive every quit path (session save/restore, session-less
# close prompt, the aboutToQuit hook, a quit during a close prompt), a failed
# diagram save keeps the tab, and the Welcome tab keeps its MCP tab_id across
# set_theme.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_diagram_session.cpp")
    set(DIAGRAM_SESSION_SOURCES ${SOURCES})
    list(FILTER DIAGRAM_SESSION_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_diagram_session
        test_diagram_session.cpp
        ${DIAGRAM_SESSION_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_diagram_session rust_core)
    target_compile_definitions(test_diagram_session PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_include_directories(test_diagram_session PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_diagram_session PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_diagram_session PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_diagram_session PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_diagram_session PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_diagram_session PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_diagram_session PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_diagram_session PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_diagram_session PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_diagram_session PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_diagram_session PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_diagram_session COMMAND $<TARGET_FILE:test_diagram_session>)
    set_tests_properties(test_diagram_session PROPERTIES
        LABELS "integration;mainwindow;session;mcp"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_diagram_session")
endif()

# D8 (win-open-ghost) — double-click occurrence highlight: doc-size
# gate + match cap so a popular word can't hang the GUI thread.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_occurrence_highlight_cap.cpp")
    set(OCC_CAP_SOURCES ${SOURCES})
    list(FILTER OCC_CAP_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_occurrence_highlight_cap
        test_occurrence_highlight_cap.cpp
        ${OCC_CAP_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_occurrence_highlight_cap rust_core)
    target_compile_definitions(test_occurrence_highlight_cap PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_occurrence_highlight_cap PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_occurrence_highlight_cap PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_occurrence_highlight_cap PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_occurrence_highlight_cap PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_occurrence_highlight_cap PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_occurrence_highlight_cap PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_occurrence_highlight_cap PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_occurrence_highlight_cap PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_occurrence_highlight_cap PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_occurrence_highlight_cap PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_occurrence_highlight_cap PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_occurrence_highlight_cap COMMAND $<TARGET_FILE:test_occurrence_highlight_cap>)
    set_tests_properties(test_occurrence_highlight_cap PROPERTIES
        LABELS "unit;editor;perf;d8"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_occurrence_highlight_cap")
endif()

# Same as test_change_history_mainwindow but pumps events between saves
# so any QFileSystemWatcher race fires inside the test window.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_change_history_watcher.cpp")
    set(CH_WATCHER_SOURCES ${SOURCES})
    list(FILTER CH_WATCHER_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_change_history_watcher
        test_change_history_watcher.cpp
        ${CH_WATCHER_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_change_history_watcher rust_core)
    target_compile_definitions(test_change_history_watcher PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_change_history_watcher PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_change_history_watcher PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_change_history_watcher PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_change_history_watcher PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_change_history_watcher PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_change_history_watcher PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_change_history_watcher PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_change_history_watcher PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_change_history_watcher PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_change_history_watcher PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_change_history_watcher PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_change_history_watcher COMMAND $<TARGET_FILE:test_change_history_watcher>)
    set_tests_properties(test_change_history_watcher PROPERTIES
        LABELS "integration;mainwindow;changehistory;watcher;v0191"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_change_history_watcher")
endif()

# Stress test — many edit-save cycles to expose state corruption
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_change_history_stress.cpp")
    set(CH_STRESS_SOURCES ${SOURCES})
    list(FILTER CH_STRESS_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_change_history_stress
        test_change_history_stress.cpp ${CH_STRESS_SOURCES} ${HEADERS})
    add_dependencies(test_change_history_stress rust_core)
    target_compile_definitions(test_change_history_stress PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_change_history_stress PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_change_history_stress PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_change_history_stress PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_change_history_stress PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_change_history_stress PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_change_history_stress PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_change_history_stress PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_change_history_stress PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_change_history_stress PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_change_history_stress PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_change_history_stress PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_change_history_stress COMMAND $<TARGET_FILE:test_change_history_stress>)
    set_tests_properties(test_change_history_stress PROPERTIES
        LABELS "integration;mainwindow;changehistory;stress;v0191"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_change_history_stress")
endif()

# ─── v0.1.92 status-bar change-history counter regression ──────────────
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_changehistory_statusbar.cpp")
    set(CH_SB_SOURCES ${SOURCES})
    list(FILTER CH_SB_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_changehistory_statusbar
        test_changehistory_statusbar.cpp ${CH_SB_SOURCES} ${HEADERS})
    add_dependencies(test_changehistory_statusbar rust_core)
    target_compile_definitions(test_changehistory_statusbar PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_changehistory_statusbar PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_changehistory_statusbar PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_changehistory_statusbar PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_changehistory_statusbar PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_changehistory_statusbar PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_changehistory_statusbar PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_changehistory_statusbar PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_changehistory_statusbar PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_changehistory_statusbar PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_changehistory_statusbar PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_changehistory_statusbar PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_changehistory_statusbar COMMAND $<TARGET_FILE:test_changehistory_statusbar>)
    set_tests_properties(test_changehistory_statusbar PROPERTIES
        LABELS "integration;statusbar;changehistory;v0192"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_changehistory_statusbar")
endif()

# ─── Replace correctness: the two bugs that destroyed user text ─────────
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_replace_correctness.cpp")
    set(REPL_CORRECT_SOURCES ${SOURCES})
    list(FILTER REPL_CORRECT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_replace_correctness
        test_replace_correctness.cpp ${REPL_CORRECT_SOURCES} ${HEADERS})
    add_dependencies(test_replace_correctness rust_core)
    target_compile_definitions(test_replace_correctness PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_replace_correctness PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_replace_correctness PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_replace_correctness PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_replace_correctness PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_replace_correctness PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_replace_correctness PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_replace_correctness PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_replace_correctness PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_replace_correctness PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_replace_correctness PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_replace_correctness PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_replace_correctness)
    set_tests_properties(test_replace_correctness PROPERTIES
        LABELS "regression;findreplace;dataloss;v01124")
    message(STATUS "Regression test enabled — target: test_replace_correctness")
endif()

# ─── Unicode text handling (Hindi / CJK / accented Latin) ────────────────
# Integration test over a real MainWindow: search, replace, save, analysis.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_unicode_text.cpp")
    set(UNICODE_TEXT_SOURCES ${SOURCES})
    list(FILTER UNICODE_TEXT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_unicode_text
        test_unicode_text.cpp ${UNICODE_TEXT_SOURCES} ${HEADERS})
    add_dependencies(test_unicode_text rust_core)
    target_compile_definitions(test_unicode_text PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_include_directories(test_unicode_text PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_unicode_text PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_unicode_text PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_unicode_text PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_unicode_text PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_unicode_text PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_unicode_text PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_unicode_text PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_unicode_text PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_unicode_text PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_unicode_text PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_unicode_text)
    # ~95 s on Linux: the search and typing cost checks run on 16 MB and
    # 10 MB documents; slower runners need the headroom.
    set_tests_properties(test_unicode_text PROPERTIES
        LABELS "regression;findreplace;unicode" TIMEOUT 600)
    message(STATUS "Regression test enabled — target: test_unicode_text")
endif()

# ─── Typing baseline: a real MainWindow editor driven with key events ────
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_editor_typing_baseline.cpp")
    set(TYPING_BASELINE_SOURCES ${SOURCES})
    list(FILTER TYPING_BASELINE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_editor_typing_baseline
        test_editor_typing_baseline.cpp ${TYPING_BASELINE_SOURCES} ${HEADERS})
    add_dependencies(test_editor_typing_baseline rust_core)
    target_compile_definitions(test_editor_typing_baseline PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_editor_typing_baseline PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_editor_typing_baseline PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_editor_typing_baseline PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_editor_typing_baseline PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_editor_typing_baseline PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_editor_typing_baseline PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_editor_typing_baseline PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_editor_typing_baseline PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_editor_typing_baseline PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_editor_typing_baseline PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_editor_typing_baseline PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_editor_typing_baseline)
    set_tests_properties(test_editor_typing_baseline PROPERTIES
        LABELS "regression;editor;typing" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_editor_typing_baseline")
endif()

# ─── Phonetic typing composer in a real MainWindow (test converter) ─────
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_typing_composer.cpp")
    set(TYPING_COMPOSER_SOURCES ${SOURCES})
    list(FILTER TYPING_COMPOSER_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_typing_composer
        test_typing_composer.cpp ${TYPING_COMPOSER_SOURCES} ${HEADERS})
    add_dependencies(test_typing_composer rust_core)
    target_compile_definitions(test_typing_composer PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_include_directories(test_typing_composer PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_typing_composer PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_typing_composer PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_typing_composer PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_typing_composer PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_typing_composer PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_typing_composer PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_typing_composer PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_typing_composer PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_typing_composer PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_typing_composer PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_typing_composer)
    set_tests_properties(test_typing_composer PROPERTIES
        LABELS "regression;editor;typing" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_typing_composer")
endif()

# ── On-Screen Keyboard: layouts, clicks and physical keys into a real MainWindow ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_vkeyboard.cpp")
    set(VKEYBOARD_TEST_SOURCES ${SOURCES})
    list(FILTER VKEYBOARD_TEST_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_vkeyboard test_vkeyboard.cpp ${VKEYBOARD_TEST_SOURCES} ${HEADERS})
    add_dependencies(test_vkeyboard rust_core)
    target_compile_definitions(test_vkeyboard PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_vkeyboard PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_vkeyboard PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_vkeyboard PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_vkeyboard PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_vkeyboard PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_vkeyboard PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_vkeyboard PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_vkeyboard PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_vkeyboard PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_vkeyboard PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_vkeyboard PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_vkeyboard)
    set_tests_properties(test_vkeyboard PROPERTIES
        LABELS "regression;keyboard;typing" TIMEOUT 300)
    # The same run at 150 % scale: legends must still fit their keys.
    add_test(NAME test_vkeyboard_150 COMMAND test_vkeyboard)
    set_tests_properties(test_vkeyboard_150 PROPERTIES
        LABELS "regression;keyboard;typing" TIMEOUT 300
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_SCALE_FACTOR=1.5")
    message(STATUS "Regression test enabled — target: test_vkeyboard")
endif()

# ── On-Screen Keyboard everywhere: every field, dialog, the terminal, modal dialogs ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_vkeyboard_everywhere.cpp")
    set(VKEYBOARD_EVERYWHERE_SOURCES ${SOURCES})
    list(FILTER VKEYBOARD_EVERYWHERE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_vkeyboard_everywhere test_vkeyboard_everywhere.cpp
        ${VKEYBOARD_EVERYWHERE_SOURCES} ${HEADERS})
    add_dependencies(test_vkeyboard_everywhere rust_core)
    target_compile_definitions(test_vkeyboard_everywhere PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_vkeyboard_everywhere PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_vkeyboard_everywhere PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_vkeyboard_everywhere PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_vkeyboard_everywhere PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_vkeyboard_everywhere PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_vkeyboard_everywhere PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_vkeyboard_everywhere PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_vkeyboard_everywhere PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_vkeyboard_everywhere PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_vkeyboard_everywhere PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_vkeyboard_everywhere PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_vkeyboard_everywhere)
    set_tests_properties(test_vkeyboard_everywhere PROPERTIES
        LABELS "integration;keyboard;mainwindow" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_vkeyboard_everywhere")
endif()

# ── Text commit helper: typed text through the keyboard path (text_commit.h) ──
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_text_commit.cpp")
    add_executable(test_text_commit
        test_text_commit.cpp
        ${CMAKE_SOURCE_DIR}/src/editor.cpp
        ${CMAKE_SOURCE_DIR}/src/np_a11y.cpp
        ${CMAKE_SOURCE_DIR}/src/large_doc.cpp
        ${CMAKE_SOURCE_DIR}/src/hindi_words.cpp
        ${CMAKE_SOURCE_DIR}/src/editor_symbols.cpp
        ${CMAKE_SOURCE_DIR}/src/npp_palette.cpp
        ${CMAKE_SOURCE_DIR}/src/lexerutils.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_csv.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_extras.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_go.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_kotlin.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_plaintext.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_powershell.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_rust.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_swift.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_typescript.cpp
        ${CMAKE_SOURCE_DIR}/src/rustbridge.cpp
        ${CMAKE_SOURCE_DIR}/src/gitgutter.cpp
        ${CMAKE_SOURCE_DIR}/src/git_hunk_apply.cpp
        ${CMAKE_SOURCE_DIR}/src/path_denylist.cpp
        ${CMAKE_SOURCE_DIR}/src/gutter_hunk_popup.cpp
        ${CMAKE_SOURCE_DIR}/src/diff_view.cpp)
    add_dependencies(test_text_commit rust_core)
    target_include_directories(test_text_commit PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_text_commit PRIVATE
        Qt5::Widgets Qt5::Test ${QSCINTILLA_LIB} ${RUST_LIB})
    if(WIN32)
        target_compile_definitions(test_text_commit PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_text_commit PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32)
    elseif(APPLE)
        target_link_libraries(test_text_commit PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_text_commit PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_text_commit)
    set_tests_properties(test_text_commit PROPERTIES
        LABELS "regression;editor;typing" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_text_commit")
endif()

# ─── v0.1.141 big documents: limits, bulk load, typing cost, memory ────────
# Editor's link closure only (as test_text_commit). Generates 3-64 MB files at
# runtime; RUN_SERIAL because it times opens and keys and reads peak memory.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_large_doc.cpp")
    add_executable(test_large_doc
        test_large_doc.cpp
        ${CMAKE_SOURCE_DIR}/src/editor.cpp
        ${CMAKE_SOURCE_DIR}/src/np_a11y.cpp
        ${CMAKE_SOURCE_DIR}/src/large_doc.cpp
        ${CMAKE_SOURCE_DIR}/src/hindi_words.cpp
        ${CMAKE_SOURCE_DIR}/src/editor_symbols.cpp
        ${CMAKE_SOURCE_DIR}/src/npp_palette.cpp
        ${CMAKE_SOURCE_DIR}/src/lexerutils.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_csv.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_extras.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_go.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_kotlin.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_plaintext.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_powershell.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_rust.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_swift.cpp
        ${CMAKE_SOURCE_DIR}/src/lexer_typescript.cpp
        ${CMAKE_SOURCE_DIR}/src/rustbridge.cpp
        ${CMAKE_SOURCE_DIR}/src/gitgutter.cpp
        ${CMAKE_SOURCE_DIR}/src/git_hunk_apply.cpp
        ${CMAKE_SOURCE_DIR}/src/path_denylist.cpp
        ${CMAKE_SOURCE_DIR}/src/gutter_hunk_popup.cpp
        ${CMAKE_SOURCE_DIR}/src/diff_view.cpp)
    add_dependencies(test_large_doc rust_core)
    target_include_directories(test_large_doc PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_large_doc PRIVATE
        Qt5::Widgets Qt5::Test ${QSCINTILLA_LIB} ${RUST_LIB})
    if(WIN32)
        target_compile_definitions(test_large_doc PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_large_doc PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32)
    elseif(APPLE)
        target_link_libraries(test_large_doc PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_large_doc PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_large_doc)
    set_tests_properties(test_large_doc PROPERTIES
        LABELS "regression;editor;perf;large-file" TIMEOUT 300 RUN_SERIAL TRUE)
    message(STATUS "Regression test enabled — target: test_large_doc")
endif()

# ─── v0.1.92 Find→Replace carry-forward regression ──────────────────────
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_findreplace_carry_forward.cpp")
    set(FR_CARRY_SOURCES ${SOURCES})
    list(FILTER FR_CARRY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_findreplace_carry_forward
        test_findreplace_carry_forward.cpp ${FR_CARRY_SOURCES} ${HEADERS})
    add_dependencies(test_findreplace_carry_forward rust_core)
    target_compile_definitions(test_findreplace_carry_forward PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_findreplace_carry_forward PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_findreplace_carry_forward PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_findreplace_carry_forward PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_findreplace_carry_forward PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_findreplace_carry_forward PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_findreplace_carry_forward PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_findreplace_carry_forward PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_findreplace_carry_forward PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_findreplace_carry_forward PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_findreplace_carry_forward PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_findreplace_carry_forward PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_findreplace_carry_forward COMMAND $<TARGET_FILE:test_findreplace_carry_forward>)
    set_tests_properties(test_findreplace_carry_forward PROPERTIES
        LABELS "integration;findreplace;v0192"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
    message(STATUS "Regression test enabled — target: test_findreplace_carry_forward")
endif()

# ─── Project Search deep regression test ────────────────────────────────
# Exercises ProjectSearchWorker against a hermetic on-disk fixture:
# coordinate correctness, heavy-dir pruning, binary skip, unicode columns,
# whole-word regex, cancellation, and elapsed-ms reporting. Runs headless
# via QT_QPA_PLATFORM=offscreen (set inside the test binary).
# ─── Updater pure-logic deep test ───────────────────────────────────────
# Covers the two safety-critical PURE functions: asset picker and
# SHA256SUMS parser. Anything impure (network, file I/O, widgets) is
# exercised manually + integration-tested by running the binary — the
# pure pieces are where a silent wrong-install bug would actually hide.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_updater.cpp")
    add_executable(test_updater
        test_updater.cpp
        src/updater.cpp
        src/install_kind.cpp
    )
    target_include_directories(test_updater PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_updater PRIVATE
        Qt5::Widgets       # Updater uses QMessageBox/QProgressDialog
        Qt5::Network
    )
    if(WIN32)
        # install_kind.cpp reads the registry (RegOpenKeyExW & co.)
        target_link_libraries(test_updater PRIVATE advapi32)
    endif()
    add_test(NAME test_updater COMMAND $<TARGET_FILE:test_updater>)
    set_tests_properties(test_updater PROPERTIES
        LABELS "unit;updater"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_updater")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_projectsearch.cpp")
    add_executable(test_projectsearch
        test_projectsearch.cpp
        src/projectsearch.cpp
        src/rustbridge.cpp
    )
    target_include_directories(test_projectsearch PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_projectsearch PRIVATE
        Qt5::Widgets        # projectsearch.cpp defines ProjectSearch (QWidget)
        Qt5::Concurrent
        ${RUST_LIB}
    )
    if(WIN32)
        # Rust staticlib needs these system libs on MSVC — same set the
        # main notepatra target links against. Without ntdll the stdlib's
        # sync I/O references go unresolved (LNK2019 NtWriteFile etc.).
        target_link_libraries(test_projectsearch PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_projectsearch PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_projectsearch PRIVATE pthread dl m)
    endif()
    add_dependencies(test_projectsearch rust_core)
    add_test(NAME test_projectsearch COMMAND $<TARGET_FILE:test_projectsearch>)
    set_tests_properties(test_projectsearch PROPERTIES
        LABELS "unit;search"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_projectsearch")
endif()

# Project Search over Hindi / CJK text, BOM files and UTF-16 files.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_projectsearch_unicode.cpp")
    add_executable(test_projectsearch_unicode
        test_projectsearch_unicode.cpp
        src/projectsearch.cpp
        src/rustbridge.cpp
    )
    target_include_directories(test_projectsearch_unicode PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_projectsearch_unicode PRIVATE
        Qt5::Widgets Qt5::Concurrent ${RUST_LIB})
    if(WIN32)
        target_link_libraries(test_projectsearch_unicode PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_projectsearch_unicode PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_projectsearch_unicode PRIVATE pthread dl m)
    endif()
    add_dependencies(test_projectsearch_unicode rust_core)
    notepatra_add_qt_test(test_projectsearch_unicode)
    set_tests_properties(test_projectsearch_unicode PROPERTIES
        LABELS "unit;search;unicode" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_projectsearch_unicode")
endif()

# Headless UI smoke test — proves the ProjectSearch widget's status
# label cycles through the walk → scan → finish text states and that
# the progress bar fills 0→100 without bouncing. Bypasses xdotool.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_projectsearch_ui.cpp")
    add_executable(test_projectsearch_ui
        test_projectsearch_ui.cpp
        src/projectsearch.cpp
        src/rustbridge.cpp
    )
    target_include_directories(test_projectsearch_ui PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_projectsearch_ui PRIVATE
        Qt5::Widgets
        Qt5::Concurrent
        ${RUST_LIB}
    )
    if(WIN32)
        target_link_libraries(test_projectsearch_ui PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_projectsearch_ui PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_projectsearch_ui PRIVATE pthread dl m)
    endif()
    add_dependencies(test_projectsearch_ui rust_core)
    add_test(NAME test_projectsearch_ui COMMAND $<TARGET_FILE:test_projectsearch_ui>)
    set_tests_properties(test_projectsearch_ui PROPERTIES
        LABELS "ui;search"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_projectsearch_ui")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ollama.cpp")
    add_executable(test_ollama
        test_ollama.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp   # v0.1.72 — gated in ollama.cpp under NOTEPATRA_NO_CLOUD
    )
    target_include_directories(test_ollama PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_ollama PRIVATE
        Qt5::Core
        Qt5::Network
        Qt5::Sql
    )
    add_test(NAME test_ollama COMMAND $<TARGET_FILE:test_ollama>)
    set_tests_properties(test_ollama PROPERTIES LABELS "integration;ollama")
    message(STATUS "Regression test enabled — target: test_ollama")
endif()

# Ollama NDJSON frames split across reads (mid-line, mid-UTF-8). Local fake
# server only: no model, no network.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ollama_stream.cpp")
    add_executable(test_ollama_stream
        test_ollama_stream.cpp
        src/ollama.cpp
        src/ollamastatus.h
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp
    )
    target_include_directories(test_ollama_stream PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_ollama_stream PRIVATE Qt5::Core Qt5::Network Qt5::Sql Qt5::Widgets)
    notepatra_add_qt_test(test_ollama_stream)
    set_tests_properties(test_ollama_stream PROPERTIES LABELS "unit;ollama;unicode" TIMEOUT 120)
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_llamacpp.cpp")
    add_executable(test_llamacpp
        test_llamacpp.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp   # v0.1.72 — gated in ollama.cpp under NOTEPATRA_NO_CLOUD
    )
    target_include_directories(test_llamacpp PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_llamacpp PRIVATE
        Qt5::Core
        Qt5::Network
        Qt5::Sql
    )
    add_test(NAME test_llamacpp COMMAND $<TARGET_FILE:test_llamacpp>)
    set_tests_properties(test_llamacpp PROPERTIES LABELS "integration;llamacpp;openai-compat")
    message(STATUS "Regression test enabled — target: test_llamacpp")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_aifix.cpp")
    add_executable(test_aifix
        test_aifix.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp   # v0.1.72 — gated in ollama.cpp under NOTEPATRA_NO_CLOUD
    )
    target_include_directories(test_aifix PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_aifix PRIVATE
        Qt5::Core
        Qt5::Network
        Qt5::Sql
    )
    add_test(NAME test_aifix COMMAND $<TARGET_FILE:test_aifix>)
    set_tests_properties(test_aifix PROPERTIES LABELS "integration;ollama;aifix")
    message(STATUS "Regression test enabled — target: test_aifix")
endif()

# v0.1.98 — guards the streaming-error fix: a bad cloud API key must surface a
# prompt error(), not hang until the caller's timeout. Network integration
# test; SKIPs (return 0) when offline. See onFinishedOpenAI in src/ollama.cpp.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_stream_error.cpp")
    add_executable(test_stream_error
        test_stream_error.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp   # v0.1.72 — gated in ollama.cpp under NOTEPATRA_NO_CLOUD
    )
    target_include_directories(test_stream_error PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_stream_error PRIVATE
        Qt5::Core
        Qt5::Network
        Qt5::Sql
    )
    add_test(NAME test_stream_error COMMAND $<TARGET_FILE:test_stream_error>)
    set_tests_properties(test_stream_error PROPERTIES
        LABELS "integration;ollama;openrouter;streaming"
        TIMEOUT 40
    )
    set_property(GLOBAL APPEND PROPERTY notepatra_test_targets test_stream_error)
    message(STATUS "Regression test enabled — target: test_stream_error")
endif()

# v0.1.55 — credential scrubber test. Validates that the redactor catches
# every vendor pattern we know about and never lets a real-shape secret
# through to the model.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_credscrub.cpp")
    add_executable(test_credscrub
        test_credscrub.cpp
        src/credscrub.cpp
    )
    target_include_directories(test_credscrub PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_credscrub PRIVATE
        Qt5::Core
    )
    add_test(NAME test_credscrub COMMAND $<TARGET_FILE:test_credscrub>)
    set_tests_properties(test_credscrub PROPERTIES LABELS "unit;security;credscrub")
    message(STATUS "Security test enabled — target: test_credscrub")
endif()

# v0.1.72 — network policy test. Covers the by-construction allowlist that
# powers the cloud-free build flavor: every loopback/RFC1918/CGNAT/ULA range
# is private, every cloud LLM endpoint we know about is public.  Always
# built (the helper compiles in regardless of NOTEPATRA_NO_CLOUD — only the
# *use* of it inside aipanel/ollama is gated).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_network_policy.cpp")
    add_executable(test_network_policy
        test_network_policy.cpp
        src/network_policy.cpp
    )
    target_include_directories(test_network_policy PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_network_policy PRIVATE
        Qt5::Core
        Qt5::Network
    )
    notepatra_add_qt_test(test_network_policy)
    set_tests_properties(test_network_policy PROPERTIES LABELS "unit;security;network-policy;v0172")
    message(STATUS "Security test enabled — target: test_network_policy")
endif()

# v0.1.90 — Vega-Lite translator regression test. Pure-logic: builds
# the chart_spec_to_vega.cpp translator on its own and asserts that
# every supported chart type emits a well-formed Vega-Lite v5 spec,
# multi-metric overlay emits a fold transform, dual-axis emits a 2-
# layer spec with independent y scales, and the facet wrapper composes
# with all of the above.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_chart_spec_to_vega.cpp")
    add_executable(test_chart_spec_to_vega
        test_chart_spec_to_vega.cpp
        src/chart_spec_to_vega.cpp
    )
    target_include_directories(test_chart_spec_to_vega PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_chart_spec_to_vega PRIVATE Qt5::Core)
    add_test(NAME test_chart_spec_to_vega COMMAND $<TARGET_FILE:test_chart_spec_to_vega>)
    set_tests_properties(test_chart_spec_to_vega PROPERTIES LABELS "unit;charts;v0190")
    message(STATUS "Vega translator test enabled — target: test_chart_spec_to_vega")
endif()

# v0.1.76 — expanded chart-type catalogue regression test. Validates
# that every new type in src/chartrender.cpp (area, horizontal-bar,
# stacked-bar, stacked-horizontal-bar, grouped-bar, donut, histogram,
# boxplot) renders without error.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_chart_types.cpp")
    add_executable(test_chart_types
        test_chart_types.cpp
        src/chartrender.cpp
        src/chart_modal.cpp
        src/chart_spec_to_vega.cpp
    )
    target_include_directories(test_chart_types PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_chart_types PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Charts
    )
    notepatra_add_qt_test(test_chart_types)
    set_tests_properties(test_chart_types PROPERTIES LABELS "unit;charts;v0176")
    message(STATUS "Chart-types test enabled — target: test_chart_types")
endif()

# Chart values written the Indian way (lakh grouping, ₹, Devanagari digits).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_chart_unicode.cpp")
    add_executable(test_chart_unicode
        test_chart_unicode.cpp
        src/chartrender.cpp
        src/chart_modal.cpp
        src/chart_spec_to_vega.cpp
    )
    target_include_directories(test_chart_unicode PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_chart_unicode PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Charts)
    notepatra_add_qt_test(test_chart_unicode)
    set_tests_properties(test_chart_unicode PROPERTIES LABELS "unit;charts;unicode" TIMEOUT 60)
endif()

# v0.1.75 — font-pack manifest + scan-and-load regression test. Builds
# only fontpack.cpp + its deps; no UI tree linkage.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_fontpack.cpp")
    add_executable(test_fontpack
        test_fontpack.cpp
        src/fontpack.cpp
    )
    target_include_directories(test_fontpack PRIVATE
        ${CMAKE_SOURCE_DIR}/src
    )
    target_link_libraries(test_fontpack PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Network
    )
    notepatra_add_qt_test(test_fontpack)
    set_tests_properties(test_fontpack PROPERTIES LABELS "unit;fontpack;v0175")
    message(STATUS "Font-pack test enabled — target: test_fontpack")
endif()

# Git tool engine (v0.1.141): every action and its Undo, the activity log,
# history rewrite, against temp repos and a bare "server". No network.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_engine.cpp")
    add_executable(test_git_engine
        test_git_engine.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_engine PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_engine PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_engine)
    set_tests_properties(test_git_engine PROPERTIES LABELS "unit;git;engine" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_git_engine")
endif()

# Git engine Undo, differential fuzz (v0.1.141): random action sequences on
# temp repos with a bare "server"; every Undo is checked against a full state
# capture (refs, index, files, in-progress state, config, server refs) and no
# file content may ever be lost. Fixed seeds; NOTEPATRA_FUZZ_SEEDS adds more.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_engine_undo_fuzz.cpp")
    add_executable(test_git_engine_undo_fuzz
        test_git_engine_undo_fuzz.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_engine_undo_fuzz PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_engine_undo_fuzz PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_engine_undo_fuzz)
    # v0.1.141's first CI run: 122 s on Linux, 353 s on macOS; Windows (Git
    # for Windows starts a process ~25x slower) was cut off at 600 s three
    # seeds in. At least twice the slowest healthy run.
    if(WIN32)
        set(NP_GIT_FUZZ_TIMEOUT 3000)
    elseif(APPLE)
        set(NP_GIT_FUZZ_TIMEOUT 900)
    else()
        set(NP_GIT_FUZZ_TIMEOUT 600)
    endif()
    set_tests_properties(test_git_engine_undo_fuzz PROPERTIES LABELS "unit;git;engine;fuzz"
        TIMEOUT ${NP_GIT_FUZZ_TIMEOUT})
    message(STATUS "Regression test enabled — target: test_git_engine_undo_fuzz")
endif()

# Git engine stopped half-way (v0.1.141): git or the whole app killed during
# commit, merge, pick, rewrite, stash, push and undo; after a restart fsck is
# clean, lock files are reported (never deleted), the interruption is logged
# and nothing is lost. POSIX only; prints SKIP elsewhere.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_engine_crash.cpp")
    add_executable(test_git_engine_crash
        test_git_engine_crash.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_engine_crash PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_engine_crash PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_engine_crash)
    set_tests_properties(test_git_engine_crash PROPERTIES LABELS "unit;git;engine" TIMEOUT 600)
    message(STATUS "Regression test enabled — target: test_git_engine_crash")
endif()

# Git engine next to a terminal git (v0.1.141): a lock held for the whole
# action or grabbed between the engine's commands (POSIX wrapper), a merge,
# rebase, cherry-pick, revert, am or bisect left stopped in the terminal,
# gc --prune=now before Undo, and refreshes that never take the index lock.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_engine_concurrency.cpp")
    add_executable(test_git_engine_concurrency
        test_git_engine_concurrency.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_engine_concurrency PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_engine_concurrency PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_engine_concurrency)
    # Every case runs dozens of git processes, and a process starts ~4x
    # slower on macOS and ~25x slower with Git for Windows than on Linux:
    # v0.1.141's first CI run took 585 s on Linux and was cut off at 1200 s
    # on macOS (in part 2) and Windows (in part 3). The test prints what
    # each part took; part 2 (POSIX only) is most of it.
    if(WIN32)
        set(NP_GIT_CC_TIMEOUT 3600)
    elseif(APPLE)
        set(NP_GIT_CC_TIMEOUT 3000)
    else()
        set(NP_GIT_CC_TIMEOUT 1200)
    endif()
    set_tests_properties(test_git_engine_concurrency PROPERTIES LABELS "unit;git;engine"
        TIMEOUT ${NP_GIT_CC_TIMEOUT})
    message(STATUS "Regression test enabled — target: test_git_engine_concurrency")
endif()

# Git engine on real-world repositories (v0.1.141): dirty and uninitialised
# submodules, Git LFS (when installed), linked worktrees, shallow clones, a
# detached HEAD, hooks that say no or fail late, SSH commit signing, symlinks,
# odd names, case-only renames, CRLF. Every action and its Undo works, or it
# refuses in words, changing nothing. NOTEPATRA_MATRIX_BIG / _SELF add a
# 100k-file, 50k-commit repository and a copy of a real one.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_engine_matrix.cpp")
    add_executable(test_git_engine_matrix
        test_git_engine_matrix.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_engine_matrix PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_engine_matrix PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_engine_matrix)
    # Windows took 1214 s of 1500 in v0.1.141's first CI run with git unable
    # to commit (most actions refused at once). With commits working expect
    # what the smaller git tests show there: 10-22x Linux's 109 s. macOS: 377 s.
    if(WIN32)
        set(NP_GIT_MATRIX_TIMEOUT 3600)
    else()
        set(NP_GIT_MATRIX_TIMEOUT 1500)
    endif()
    set_tests_properties(test_git_engine_matrix PROPERTIES LABELS "unit;git;engine"
        TIMEOUT ${NP_GIT_MATRIX_TIMEOUT})
    message(STATUS "Regression test enabled — target: test_git_engine_matrix")
endif()

# Git engine against servers that ask for a password (v0.1.141): clone,
# fetch, pull and push through git http-backend behind a local Python server
# with basic auth, and ssh to a closed port. Right, wrong and no password,
# a server that breaks or never answers (Cancel), no prompt ever, and no
# password or token in the activity log, Notepatra's files or the outcome.
# Skips the HTTP part, saying so, without python3 or git-http-backend.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_engine_remote_auth.cpp")
    add_executable(test_git_engine_remote_auth
        test_git_engine_remote_auth.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_engine_remote_auth PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_engine_remote_auth PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_engine_remote_auth)
    set_tests_properties(test_git_engine_remote_auth PROPERTIES LABELS "unit;git;engine" TIMEOUT 600)
    message(STATUS "Regression test enabled — target: test_git_engine_remote_auth")
endif()

# Tahni over SSH with a key the user picks (v0.1.142): key files of any name
# (locked or not, OpenSSH or PEM, with or without the .pub), core.sshCommand,
# GitAskpass (ssh asks Notepatra for a passphrase over a local socket), and
# a real sshd on 127.0.0.1 (Linux): test, clone, push and fetch with a
# locked key outside ~/.ssh, remember or not, Cancel, a refused key, the
# time limit pausing, Undo, and the passphrase in no file. Skips the parts
# whose tools (ssh-keygen, sshd) are missing, saying so.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_ssh_keys.cpp")
    add_executable(test_git_ssh_keys
        test_git_ssh_keys.cpp
        src/git_engine.cpp
        src/git_ssh.cpp
        src/git_engine_extra.cpp
        src/git_engine_undo.cpp
        src/git_engine_registry.cpp
        src/git_activity.cpp
        src/atomic_write.cpp
    )
    target_include_directories(test_git_ssh_keys PRIVATE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_git_ssh_keys PRIVATE Qt5::Core Qt5::Network)
    notepatra_add_qt_test(test_git_ssh_keys)
    set_tests_properties(test_git_ssh_keys PROPERTIES LABELS "unit;git;engine" TIMEOUT 300)
endif()

# Git tool tab (v0.1.141): Tools > Git in a real MainWindow on a temp repo and a
# bare "server": guide identity, stage/commit, Undo from the activity log,
# branches, a merge conflict, Add remote, Publish, Delete on server, squash +
# Undo, Simple mode save/restore, an .xlsx diff, terminal and MCP entries.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_tool.cpp")
    set(GIT_TOOL_TEST_SOURCES ${SOURCES})
    list(FILTER GIT_TOOL_TEST_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_git_tool
        test_git_tool.cpp
        ${GIT_TOOL_TEST_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_git_tool rust_core)
    # Its live-language section switches to the pseudo-locale (<build>/i18n).
    if(TARGET notepatra_pseudo)
        add_dependencies(test_git_tool notepatra_pseudo)
    endif()
    target_compile_definitions(test_git_tool PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
    )
    target_include_directories(test_git_tool PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_git_tool PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_git_tool PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_git_tool PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_git_tool PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_git_tool PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_git_tool PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_git_tool PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_git_tool PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_git_tool PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_git_tool PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_git_tool COMMAND $<TARGET_FILE:test_git_tool>)
    set_tests_properties(test_git_tool PROPERTIES
        LABELS "integration;mainwindow;git" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_git_tool")
endif()

# Tahni's everyday flows end to end, by keyboard, in Light, Dark and Monokai:
# clone, commit and push, branch + merge conflict + Keep mine + Continue, Undo
# of the merge, stash and pop, squash and Undo, a terminal commit the panels
# follow, and the live language switch. Every control is reached with Tab.
# NP_SHOTS_DIR=<dir> leaves a screenshot per flow and theme.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_git_tool_flows.cpp")
    set(GIT_FLOWS_TEST_SOURCES ${SOURCES})
    list(FILTER GIT_FLOWS_TEST_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_git_tool_flows
        test_git_tool_flows.cpp
        ${GIT_FLOWS_TEST_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_git_tool_flows rust_core)
    # The language flow switches to the pseudo-locale (<build>/i18n).
    if(TARGET notepatra_pseudo)
        add_dependencies(test_git_tool_flows notepatra_pseudo)
    endif()
    target_compile_definitions(test_git_tool_flows PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
    )
    target_include_directories(test_git_tool_flows PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    # notepatra_i18n: Preferences offers the bundled languages.
    target_link_libraries(test_git_tool_flows PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_git_tool_flows PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_git_tool_flows PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_git_tool_flows PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_git_tool_flows PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_git_tool_flows PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_git_tool_flows PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_git_tool_flows PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_git_tool_flows PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_git_tool_flows PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_git_tool_flows COMMAND $<TARGET_FILE:test_git_tool_flows>)
    set_tests_properties(test_git_tool_flows PROPERTIES
        LABELS "integration;mainwindow;git" TIMEOUT 400)
    message(STATUS "Regression test enabled — target: test_git_tool_flows")
endif()

# ── MCP bridge protocol test (v0.1.118) ──
# Offscreen-safe: fake editor host + real QLocalServer round-trip. Links
# Widgets because the write tier's human-approval card is a real QFrame the
# test clicks programmatically. singleinstance.cpp is only for the
# server-name derivation; the handshake is covered by test_single_instance.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_bridge.cpp")
    add_executable(test_mcp_bridge
        test_mcp_bridge.cpp
        src/mcp_bridge.cpp
        ${NOTEPATRA_MCP_GIT_SOURCES}
        src/path_denylist.cpp
        src/singleinstance.cpp
        # v0.1.118 — list_notes/read_note go through the real NotesStorage
        # layer (QtCore-only; notes_template.cpp resolves shellHtml).
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        # v0.1.119 — validate_npd calls the REAL parse-only entry point
        # Npd::parse (pure QtCore, no widgets).
        src/diagram/npd_parser.cpp
        # phase 2 — run_query/list_tables exercise the REAL classifier + QSQLITE
        # runQuery (compiled with NO NOTEPATRA_HAVE_DUCKDB, so no DuckDB link).
        src/dbconnections.cpp
    )
    target_include_directories(test_mcp_bridge PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_mcp_bridge PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        # v0.1.127 (NP-14): the suite LINTS mcp_bridge.cpp for direct
        # m_host.tabText / m_host.selection calls, so it needs the source
        # path. A test that reads its own subject's source is unusual; the
        # alternative was a fourth release of the same credential leak.
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_link_libraries(test_mcp_bridge PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Concurrent
        Qt5::Sql Qt5::Test)
    notepatra_add_qt_test(test_mcp_bridge)
    set_tests_properties(test_mcp_bridge PROPERTIES LABELS "unit;mcp;ipc")
    message(STATUS "Regression test enabled — target: test_mcp_bridge")
endif()

# The real mcp_bridge.cpp compiled as a Full flavor WITHOUT WebEngine (the
# macOS Full configuration) on every OS: the chart gate must not tell a Full
# build to get the Full edition. Only the bridge sees NOTEPATRA_HAVE_DUCKDB
# here; nothing that needs libduckdb is linked.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_mcp_chart_gate.cpp")
    add_executable(test_mcp_chart_gate
        test_mcp_chart_gate.cpp
        src/mcp_bridge.cpp
        ${NOTEPATRA_MCP_GIT_SOURCES}
        src/path_denylist.cpp
        src/singleinstance.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/diagram/npd_parser.cpp
    )
    target_include_directories(test_mcp_chart_gate PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_mcp_chart_gate PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_HAVE_DUCKDB=1)
    target_link_libraries(test_mcp_chart_gate PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Concurrent Qt5::Test)
    notepatra_add_qt_test(test_mcp_chart_gate)
    set_tests_properties(test_mcp_chart_gate PROPERTIES LABELS "unit;mcp" TIMEOUT 60)
    message(STATUS "Regression test enabled — target: test_mcp_chart_gate")
endif()

# v0.2 Coding-mode revamp — smoke test for EditPlanList + DiffView. Builds
# only the two new sources plus rustbridge (the Rust diff path) so it stays
# cheap and never accidentally links aipanel.cpp (which would drag in the
# whole UI tree).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_edit_plan.cpp")
    add_executable(test_edit_plan
        test_edit_plan.cpp
        src/edit_plan.cpp
        src/diff_view.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_edit_plan rust_core)
    target_include_directories(test_edit_plan PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_edit_plan PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        ${RUST_LIB}
    )
    if(WIN32)
        # Rust staticlib pulls in winsock / crypto / ntdll. Same set the
        # main notepatra target links against — without these the stdlib's
        # sync I/O symbols go unresolved.
        target_link_libraries(test_edit_plan PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_edit_plan PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_edit_plan PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_edit_plan)
    set_tests_properties(test_edit_plan PROPERTIES LABELS "smoke;ui;coding-mode")
    message(STATUS "Smoke test enabled — target: test_edit_plan")
endif()

# v0.1.111 — Myers inline-edit diff mapping. Asserts that a shifted insert
# highlights exactly the inserted line (the naive line-index diff's failure
# mode) and that the trailing-newline off-by-one between Qt split and Rust
# from_lines is handled without crashing.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_inline_diff.cpp")
    add_executable(test_inline_diff
        test_inline_diff.cpp
        src/inlineedit_diff.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_inline_diff rust_core)
    target_include_directories(test_inline_diff PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_inline_diff PRIVATE
        Qt5::Core
        ${RUST_LIB}
    )
    if(WIN32)
        target_link_libraries(test_inline_diff PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_inline_diff PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_inline_diff PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_inline_diff)
    set_tests_properties(test_inline_diff PROPERTIES LABELS "smoke;diff;ui")
    message(STATUS "Smoke test enabled — target: test_inline_diff")
endif()

# v0.1.55 — DuckDB smoke test. Validates RAII handle lifecycle, streaming
# row callback, schema introspection, error path, and CSV register-then-
# query. Skipped automatically if NOTEPATRA_USE_DUCKDB is OFF or libduckdb
# wasn't found at configure time.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_duckdb.cpp"
   AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
    add_executable(test_duckdb
        test_duckdb.cpp
        src/duckdb_client.cpp
    )
    target_include_directories(test_duckdb PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${DUCKDB_INCLUDE_DIR}
    )
    target_compile_definitions(test_duckdb PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
    target_link_libraries(test_duckdb PRIVATE
        Qt5::Core
        ${DUCKDB_LIBRARY}
    )
    if(UNIX AND NOT APPLE)
        set_target_properties(test_duckdb PROPERTIES
            BUILD_RPATH "${CMAKE_SOURCE_DIR}/vendor/duckdb"
        )
    elseif(APPLE)
        set_target_properties(test_duckdb PROPERTIES
            BUILD_RPATH "${CMAKE_SOURCE_DIR}/vendor/duckdb"
        )
    endif()
    add_test(NAME test_duckdb COMMAND $<TARGET_FILE:test_duckdb>)
    set_tests_properties(test_duckdb PROPERTIES LABELS "unit;duckdb;data" TIMEOUT 120)
    message(STATUS "DuckDB smoke test enabled — target: test_duckdb")
endif()

# DB query cancel test — the SHIPPING interrupt path: DbConnections::runQuery
# threaded with a QueryInterruptToken so a controller thread aborts a running
# DuckDB query mid-flight (duckdb_interrupt), plus the DuckDb engine-level
# read-only contract, the row-cap, and the SQL classifier port. DuckDB-gated
# exactly like the test_duckdb smoke test above; links the real query path deps.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_db_query_runner.cpp"
   AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
    add_executable(test_db_query_runner
        test_db_query_runner.cpp
        src/dbconnections.cpp
        src/dbtree.cpp
        src/atomic_write.cpp
        src/duckdb_client.cpp
    )
    target_include_directories(test_db_query_runner PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${DUCKDB_INCLUDE_DIR}
    )
    target_compile_definitions(test_db_query_runner PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
    target_link_libraries(test_db_query_runner PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Sql
        ${DUCKDB_LIBRARY}
    )
    if(UNIX AND NOT APPLE)
        set_target_properties(test_db_query_runner PROPERTIES
            BUILD_RPATH "${CMAKE_SOURCE_DIR}/vendor/duckdb"
        )
    elseif(APPLE)
        set_target_properties(test_db_query_runner PROPERTIES
            BUILD_RPATH "${CMAKE_SOURCE_DIR}/vendor/duckdb"
        )
    endif()
    # notepatra_add_qt_test → runs under QT_QPA_PLATFORM=offscreen and adds the
    # target to the notepatra_all_tests meta-target so CI always builds it.
    notepatra_add_qt_test(test_db_query_runner)
    # ALWAYS set a TIMEOUT (enable_testing() has no default; the heavy cancel/
    # timeout sub-tests each self-abort at a 25s failsafe in the red state).
    set_tests_properties(test_db_query_runner PROPERTIES
        LABELS "unit;duckdb;data;async" TIMEOUT 180)
    message(STATUS "DB query cancel test enabled — target: test_db_query_runner")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_fmtpanel_diff.cpp")
    add_executable(test_fmtpanel_diff
        test_fmtpanel_diff.cpp
        src/fmtpanel.cpp
        src/npp_palette.cpp
        # EditorSymbols::applyFromConfig() is header-only, but apply() itself
        # is not — these panels draw Show Symbol on their own Scintilla views.
        src/editor_symbols.cpp
    )
    target_include_directories(test_fmtpanel_diff PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_fmtpanel_diff PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::PrintSupport
        ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_fmtpanel_diff PRIVATE QSCINTILLA_DLL)
    endif()
    notepatra_add_qt_test(test_fmtpanel_diff)
    set_tests_properties(test_fmtpanel_diff PROPERTIES LABELS "regression;ui")
    message(STATUS "Regression test enabled — target: test_fmtpanel_diff")
endif()

# JSON / HTML / Bracket Tools end to end: the same FormatterPanel buttons
# MainWindow adds (src/formatter_tools.cpp) over the real rustbridge wrappers
# and Rust core. Invalid input must be left untouched with a "line L, column
# C" reason; reports go to the banner, never into the text.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_json_bracket_tools.cpp")
    add_executable(test_json_bracket_tools
        test_json_bracket_tools.cpp
        src/fmtpanel.cpp
        src/formatter_tools.cpp
        src/npp_palette.cpp
        src/editor_symbols.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_json_bracket_tools rust_core)
    target_include_directories(test_json_bracket_tools PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_json_bracket_tools PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::PrintSupport
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_json_bracket_tools PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_json_bracket_tools PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32
        )
    elseif(APPLE)
        target_link_libraries(test_json_bracket_tools PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_json_bracket_tools PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_json_bracket_tools)
    set_tests_properties(test_json_bracket_tools PROPERTIES
        LABELS "regression;ui;json;brackets" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_json_bracket_tools")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_compare_widget.cpp")
    add_executable(test_compare_widget
        test_compare_widget.cpp
        src/compare.cpp
        # EditorSymbols::applyFromConfig() is header-only, but apply() itself
        # is not — these panels draw Show Symbol on their own Scintilla views.
        src/editor_symbols.cpp
        src/lexerutils.cpp
        src/npp_palette.cpp
        src/rustbridge.cpp
        # v0.1.26: lexerutils.cpp now references these custom lexer
        # subclasses for PowerShell / Rust / Go / Swift / TS / Kotlin.
        # Without compiling them in, the linker can't find their vtables
        # or constructors. Same fix applies to every test target that
        # links lexerutils.cpp.
        src/lexer_go.cpp
        src/lexer_kotlin.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_swift.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
        src/lexer_plaintext.cpp
        src/lexer_csv.cpp
    )
    add_dependencies(test_compare_widget rust_core)
    target_include_directories(test_compare_widget PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_compare_widget PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::PrintSupport
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_compare_widget PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_compare_widget PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32
        )
    elseif(APPLE)
        target_link_libraries(test_compare_widget PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_compare_widget PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_compare_widget)
    set_tests_properties(test_compare_widget PROPERTIES LABELS "regression;compare;ui")
    message(STATUS "Regression test enabled — target: test_compare_widget")
endif()

# v0.1.42 — integration tests that programmatically toggle Preferences
# controls + verify the active editor's actual state changes. This is
# the test suite that would have caught the v0.1.41 stub-Preferences
# regression.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_options_actually_work.cpp")
    add_executable(test_options_actually_work
        test_options_actually_work.cpp
        src/preferences.cpp
        src/ui_language.cpp      # the Language group lists the bundled translations
        src/editor.cpp
        src/np_a11y.cpp          # Editor asks NpA11y::fullSupportWanted()
        src/large_doc.cpp        # Editor size limits
        src/hindi_words.cpp      # Editor's Hindi word suggestions
        src/editor_symbols.cpp   # Editor::applySymbolSettings() links against it
        src/gitgutter.cpp
        src/git_hunk_apply.cpp
        src/path_denylist.cpp
        src/gutter_hunk_popup.cpp
        src/diff_view.cpp
        src/lexerutils.cpp
        src/network_policy.cpp
        src/npp_palette.cpp
        src/rustbridge.cpp
        src/lexer_go.cpp
        src/lexer_kotlin.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_swift.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
        src/lexer_plaintext.cpp
        src/lexer_csv.cpp
    )
    add_dependencies(test_options_actually_work rust_core)
    target_include_directories(test_options_actually_work PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_options_actually_work PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::Network
        Qt5::PrintSupport
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_options_actually_work PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_options_actually_work PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_options_actually_work PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_options_actually_work PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_options_actually_work)
    set_tests_properties(test_options_actually_work PROPERTIES LABELS "regression;preferences;options")
    message(STATUS "Regression test enabled — target: test_options_actually_work")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_palette.cpp")
    add_executable(test_palette
        test_palette.cpp
        src/npp_palette.cpp
        src/lexer_powershell.cpp
        src/lexer_rust.cpp
        src/lexer_go.cpp
        src/lexer_swift.cpp
        src/lexer_kotlin.cpp
        src/lexer_typescript.cpp
        src/lexer_extras.cpp
    )
    target_include_directories(test_palette PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_palette PRIVATE
        Qt5::Core
        Qt5::Gui
        Qt5::Widgets
        Qt5::PrintSupport
        ${QSCINTILLA_LIB}
    )
    if(WIN32)
        target_compile_definitions(test_palette PRIVATE QSCINTILLA_DLL)
    endif()
    # Pass the source dir as a string macro so the structural fold-margin
    # check (v0.1.34) can read sqlfmtpanel.cpp / fmtpanel.cpp / compare.cpp /
    # editor.cpp at test time and verify each pairs setFolding() with
    # setFoldMarginColors().
    target_compile_definitions(test_palette PRIVATE
        SOURCE_DIR_FOR_TEST="${CMAKE_SOURCE_DIR}")
    notepatra_add_qt_test(test_palette)
    set_tests_properties(test_palette PROPERTIES LABELS "regression;palette")
    message(STATUS "Regression test enabled — target: test_palette")
endif()

# ─── SQL formatter regression test ──────────────────────────────────────
# Drives the spec for the upcoming Claude-style pretty-printer + AI Fix.
# Handles either the 3-arg (legacy) or 4-arg (dialect-aware) formatSql
# signature — selected at configure time by grep'ing rustbridge.h.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_sqlfmt.cpp")
    add_executable(test_sqlfmt
        test_sqlfmt.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_sqlfmt rust_core)
    target_include_directories(test_sqlfmt PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_sqlfmt PRIVATE
        Qt5::Core
        ${RUST_LIB}
    )
    # Detect whether rustbridge.h exposes the 4-arg formatSql (with dialect)
    # by grep'ing the header. Lets the test compile against either shape.
    file(READ "${CMAKE_SOURCE_DIR}/src/rustbridge.h" _rb_hdr)
    if(_rb_hdr MATCHES "formatSql[^;]*dialect")
        target_compile_definitions(test_sqlfmt PRIVATE SQLFMT_HAS_DIALECT=1)
        message(STATUS "test_sqlfmt: SQLFMT_HAS_DIALECT enabled")
    endif()
    if(WIN32)
        target_link_libraries(test_sqlfmt PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_sqlfmt PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_sqlfmt PRIVATE pthread dl m)
    endif()
    add_test(NAME test_sqlfmt COMMAND $<TARGET_FILE:test_sqlfmt>)
    set_tests_properties(test_sqlfmt PROPERTIES
        LABELS "regression;sqlfmt"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_sqlfmt")
endif()

# ─── HTML formatter FFI contract ────────────────────────────────────────
# The DOM-equivalence fuzzing lives in rust-core (cargo test); this pins
# the bridge: formatted text + empty message, or the input unchanged + a
# message with line and column.
# Phonetic typing engine through the C++ bridge (Rust translit/).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_translit_ffi.cpp")
    add_executable(test_translit_ffi
        test_translit_ffi.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_translit_ffi rust_core)
    target_include_directories(test_translit_ffi PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_translit_ffi PRIVATE
        Qt5::Core
        ${RUST_LIB}
    )
    if(WIN32)
        target_link_libraries(test_translit_ffi PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_translit_ffi PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_translit_ffi PRIVATE pthread dl m)
    endif()
    add_test(NAME test_translit_ffi COMMAND $<TARGET_FILE:test_translit_ffi>)
    set_tests_properties(test_translit_ffi PROPERTIES
        LABELS "regression;translit"
        TIMEOUT 60
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_translit_ffi")
endif()

# Word / Excel / OpenDocument compare through the C++ bridge (Rust office.rs).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_office_diff.cpp")
    add_executable(test_office_diff
        test_office_diff.cpp
        src/git_office_diff.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_office_diff rust_core)
    target_include_directories(test_office_diff PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_office_diff PRIVATE
        Qt5::Core
        ${RUST_LIB}
    )
    if(WIN32)
        target_link_libraries(test_office_diff PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_office_diff PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_office_diff PRIVATE pthread dl m)
    endif()
    add_test(NAME test_office_diff COMMAND $<TARGET_FILE:test_office_diff>)
    set_tests_properties(test_office_diff PROPERTIES
        LABELS "regression;office"
        TIMEOUT 120
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_office_diff")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_htmlfmt.cpp")
    add_executable(test_htmlfmt
        test_htmlfmt.cpp
        src/rustbridge.cpp
    )
    add_dependencies(test_htmlfmt rust_core)
    target_include_directories(test_htmlfmt PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/rust-core/include
    )
    target_link_libraries(test_htmlfmt PRIVATE
        Qt5::Core
        ${RUST_LIB}
    )
    if(WIN32)
        target_link_libraries(test_htmlfmt PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32
        )
    elseif(APPLE)
        target_link_libraries(test_htmlfmt PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_htmlfmt PRIVATE pthread dl m)
    endif()
    add_test(NAME test_htmlfmt COMMAND $<TARGET_FILE:test_htmlfmt>)
    set_tests_properties(test_htmlfmt PROPERTIES
        LABELS "regression;htmlfmt"
        TIMEOUT 120
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
    )
    message(STATUS "Regression test enabled — target: test_htmlfmt")
endif()

# ── QSS arrow lint (v0.1.128) ──
# Source lint: a stylesheet must not delete a spin box's or combo's arrows.
# Reads the real src/*.cpp, so a panel added later cannot reintroduce it.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_qss_arrows.cpp")
    add_executable(test_qss_arrows test_qss_arrows.cpp)
    target_include_directories(test_qss_arrows PRIVATE ${CMAKE_SOURCE_DIR})
    target_link_libraries(test_qss_arrows PRIVATE Qt5::Core)
    target_compile_definitions(test_qss_arrows PRIVATE
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    notepatra_add_qt_test(test_qss_arrows)
    set_tests_properties(test_qss_arrows PROPERTIES LABELS "unit;lint;theme" TIMEOUT 60)
    message(STATUS "Regression test enabled — target: test_qss_arrows")
endif()

# ── Password Generator core (v0.1.128) ──
# Pure Qt Core: alphabet composition, inclusion-exclusion entropy, and the
# rejection-sampled CSPRNG draw. The statistical assertions use 6-sigma
# envelopes so a correct generator cannot fail them by chance.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_passwordgen.cpp")
    add_executable(test_passwordgen
        test_passwordgen.cpp
        src/passwordgen_core.cpp
    )
    add_dependencies(test_passwordgen rust_core)
    target_include_directories(test_passwordgen PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/rust-core/include)
    target_link_libraries(test_passwordgen PRIVATE Qt5::Core ${RUST_LIB})
    if(WIN32)
        target_link_libraries(test_passwordgen PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32)
    elseif(APPLE)
        target_link_libraries(test_passwordgen PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_passwordgen PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_passwordgen)
    set_tests_properties(test_passwordgen PROPERTIES
        LABELS "unit;passwordgen" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_passwordgen")
endif()

# ── Password Generator panel (v0.1.128) ──
# Offscreen-safe: drives the real widgets and asserts the clipboard wipe
# only reclaims a value the panel itself put there. Opens no modal.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_passwordgen_panel.cpp")
    add_executable(test_passwordgen_panel
        test_passwordgen_panel.cpp
        src/passwordgen.cpp
        src/passwordgen_core.cpp
    )
    add_dependencies(test_passwordgen_panel rust_core)
    target_include_directories(test_passwordgen_panel PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/rust-core/include)
    target_link_libraries(test_passwordgen_panel PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Test Qt5::Concurrent ${RUST_LIB})
    if(WIN32)
        target_link_libraries(test_passwordgen_panel PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32)
    elseif(APPLE)
        target_link_libraries(test_passwordgen_panel PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_passwordgen_panel PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_passwordgen_panel)
    set_tests_properties(test_passwordgen_panel PROPERTIES
        LABELS "unit;passwordgen;panel" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_passwordgen_panel")
endif()

# ── v0.1.133 chat + privacy regressions ──
# test_ai_chat_privacy: real AIPanel vs a fake local Ollama (no-model notice
# keeps history, send-while-streaming keeps the partial, cloud-free Settings
# gate, quick actions honour Auto-attach, Data mode from a CSV).
# test_openai_param_retry: rejected max_tokens/temperature 400 → one re-send.
# test_config_permissions: config.json (API keys) is owner-only on Unix.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_ai_chat_privacy.cpp")
    set(AI_CHAT_PRIVACY_SOURCES ${SOURCES})
    list(FILTER AI_CHAT_PRIVACY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_ai_chat_privacy
        test_ai_chat_privacy.cpp
        ${AI_CHAT_PRIVACY_SOURCES}
        ${HEADERS}
    )
    add_dependencies(test_ai_chat_privacy rust_core)
    target_compile_definitions(test_ai_chat_privacy PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
    )
    target_include_directories(test_ai_chat_privacy PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_ai_chat_privacy PRIVATE
        Qt5::Widgets
        Qt5::PrintSupport
        Qt5::Network
        Qt5::Concurrent
        Qt5::Sql
        Qt5::Charts
        ${QSCINTILLA_LIB}
        ${RUST_LIB}
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_ai_chat_privacy PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_ai_chat_privacy PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_ai_chat_privacy PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_ai_chat_privacy PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization
            advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_ai_chat_privacy PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_ai_chat_privacy PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_ai_chat_privacy PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_ai_chat_privacy PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_ai_chat_privacy PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_ai_chat_privacy)
    set_tests_properties(test_ai_chat_privacy PROPERTIES
        LABELS "unit;ai;privacy" TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_ai_chat_privacy")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_openai_param_retry.cpp")
    add_executable(test_openai_param_retry
        test_openai_param_retry.cpp
        src/ollama.cpp
        src/ai_interaction_log.cpp
        src/credscrub.cpp
        src/network_policy.cpp
    )
    target_include_directories(test_openai_param_retry PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_openai_param_retry PRIVATE Qt5::Core Qt5::Network Qt5::Sql)
    notepatra_add_qt_test(test_openai_param_retry)
    set_tests_properties(test_openai_param_retry PROPERTIES
        LABELS "unit;ai;openai" TIMEOUT 90)
    message(STATUS "Regression test enabled — target: test_openai_param_retry")
endif()

if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_config_permissions.cpp")
    add_executable(test_config_permissions test_config_permissions.cpp)
    target_include_directories(test_config_permissions PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_config_permissions PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_config_permissions)
    set_tests_properties(test_config_permissions PROPERTIES
        LABELS "unit;config;security" TIMEOUT 60)
    message(STATUS "Regression test enabled — target: test_config_permissions")
endif()

# v0.1.133 — coding-agent write-path regressions: encoding/EOL/BOM round-trip
# (apply_diff/write_file), search deny-list + symlink escape, Compose same-file
# merge, and agent writes never discarding a dirty tab.
if(NOTEPATRA_BUILD_TESTS)
    foreach(_agent_t test_agent_edit_encoding test_ai_search_denylist test_ai_write_denylist)
        add_executable(${_agent_t}
            ${_agent_t}.cpp
            src/ai_tools.cpp
            src/path_denylist.cpp
            src/atomic_write.cpp
            src/git_tools.cpp
            src/csvanalyst.cpp
            src/dbconnections.cpp
        )
        target_include_directories(${_agent_t} PRIVATE ${CMAKE_SOURCE_DIR}/src)
        target_link_libraries(${_agent_t} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
        add_test(NAME ${_agent_t} COMMAND $<TARGET_FILE:${_agent_t}>)
        set_tests_properties(${_agent_t} PROPERTIES
            LABELS "unit;ai;tools" ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 60)
    endforeach()

    add_executable(test_edit_plan_same_file
        test_edit_plan_same_file.cpp src/edit_plan.cpp src/diff_view.cpp src/rustbridge.cpp)
    add_dependencies(test_edit_plan_same_file rust_core)
    target_include_directories(test_edit_plan_same_file PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/rust-core/include)
    target_link_libraries(test_edit_plan_same_file PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets ${RUST_LIB})
    if(WIN32)
        target_link_libraries(test_edit_plan_same_file PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp kernel32 user32 gdi32)
    elseif(APPLE)
        target_link_libraries(test_edit_plan_same_file PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_edit_plan_same_file PRIVATE pthread dl m)
    endif()
    notepatra_add_qt_test(test_edit_plan_same_file)
    set_tests_properties(test_edit_plan_same_file PROPERTIES
        LABELS "unit;coding-mode" TIMEOUT 60)

    set(AGENT_DIRTY_TAB_SOURCES ${SOURCES})
    list(FILTER AGENT_DIRTY_TAB_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_agent_write_dirty_tab
        test_agent_write_dirty_tab.cpp ${AGENT_DIRTY_TAB_SOURCES} ${HEADERS})
    add_dependencies(test_agent_write_dirty_tab rust_core)
    target_compile_definitions(test_agent_write_dirty_tab PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_agent_write_dirty_tab PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_agent_write_dirty_tab PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_agent_write_dirty_tab PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_agent_write_dirty_tab PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_agent_write_dirty_tab PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_agent_write_dirty_tab PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_agent_write_dirty_tab PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_agent_write_dirty_tab PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_agent_write_dirty_tab PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_agent_write_dirty_tab PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_agent_write_dirty_tab PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_agent_write_dirty_tab COMMAND $<TARGET_FILE:test_agent_write_dirty_tab>)
    set_tests_properties(test_agent_write_dirty_tab PROPERTIES
        LABELS "integration;mainwindow;ai;write-gate"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 180)
    message(STATUS "Regression tests enabled — coding-agent write path (4 targets)")
endif()

# v0.1.133 follow-ups — secret files stay out of git/MCP/list_dir output.
if(NOTEPATRA_BUILD_TESTS)
    foreach(_sec_t test_git_tools_secrets test_ai_list_dir_denylist test_csv_column_name_guidance)
        add_executable(${_sec_t}
            ${_sec_t}.cpp
            src/ai_systemprompt.cpp
            src/ai_tools.cpp
            src/path_denylist.cpp
            src/atomic_write.cpp
            src/git_tools.cpp
            src/csvanalyst.cpp
            src/dbconnections.cpp
        )
        target_include_directories(${_sec_t} PRIVATE ${CMAKE_SOURCE_DIR}/src)
        target_link_libraries(${_sec_t} PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql)
        add_test(NAME ${_sec_t} COMMAND $<TARGET_FILE:${_sec_t}>)
        set_tests_properties(${_sec_t} PROPERTIES
            LABELS "unit;ai;tools;security" ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 120)
    endforeach()

    add_executable(test_mcp_search_symlink
        test_mcp_search_symlink.cpp
        src/mcp_bridge.cpp
        ${NOTEPATRA_MCP_GIT_SOURCES}
        src/path_denylist.cpp
        src/singleinstance.cpp
        src/notes_storage.cpp
        src/atomic_write.cpp
        src/notes_template.cpp
        src/diagram/npd_parser.cpp
        src/dbconnections.cpp
    )
    target_include_directories(test_mcp_search_symlink PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_mcp_search_symlink PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_link_libraries(test_mcp_search_symlink PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Test)
    notepatra_add_qt_test(test_mcp_search_symlink)
    set_tests_properties(test_mcp_search_symlink PROPERTIES
        LABELS "unit;mcp;security" TIMEOUT 120)

    set(COMPOSE_ENC_SOURCES ${SOURCES})
    list(FILTER COMPOSE_ENC_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_compose_apply_encoding
        test_compose_apply_encoding.cpp ${COMPOSE_ENC_SOURCES} ${HEADERS})
    add_dependencies(test_compose_apply_encoding rust_core)
    target_compile_definitions(test_compose_apply_encoding PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_compose_apply_encoding PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_compose_apply_encoding PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_compose_apply_encoding PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_compose_apply_encoding PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_compose_apply_encoding PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_compose_apply_encoding PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_compose_apply_encoding PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_compose_apply_encoding PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_compose_apply_encoding PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_compose_apply_encoding PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_compose_apply_encoding PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_compose_apply_encoding COMMAND $<TARGET_FILE:test_compose_apply_encoding>)
    set_tests_properties(test_compose_apply_encoding PROPERTIES
        LABELS "unit;ai;coding-mode;encoding"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen" TIMEOUT 120)
endif()

# ── Install ──
if(APPLE)
    install(TARGETS ${EXE_NAME} BUNDLE DESTINATION .)
elseif(WIN32)
    install(TARGETS ${EXE_NAME} RUNTIME DESTINATION bin)
else()
    install(TARGETS ${EXE_NAME} DESTINATION bin)
endif()

# ── notepatra_all_tests meta-target ──
# Auto-discovers every executable target named test_* and aggregates them
# under one custom target. CI uses `cmake --build . --target
# notepatra_all_tests` so adding a new test_xxx.cpp + add_executable just
# works in CI without touching build.yml.
#
# v0.1.63 — Vega-Lite chart renderer regression test.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_vega_chart.cpp")
    add_executable(test_vega_chart
        test_vega_chart.cpp
        src/ai_tools.cpp
        src/path_denylist.cpp
        src/atomic_write.cpp
        src/git_tools.cpp
        src/csvanalyst.cpp
        src/dbconnections.cpp
        src/charts/vega_chart_renderer.cpp
        src/plugin_loader.cpp
    )
    target_include_directories(test_vega_chart PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
    )
    target_link_libraries(test_vega_chart PRIVATE
        Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Sql
    )
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_vega_chart PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_vega_chart PRIVATE Qt5::WebEngineWidgets)
    endif()
    add_test(NAME test_vega_chart COMMAND
        ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=offscreen $<TARGET_FILE:test_vega_chart>)
    set_tests_properties(test_vega_chart PROPERTIES
        LABELS "unit;ai;data-analyst;charts;v0163"
    )
    message(STATUS "Regression test enabled — target: test_vega_chart")
endif()

# v0.1.133 — REST client: .http parser + variables + environments + history
# redaction (test_http_file), Import/Copy as cURL (test_curl_convert), and the
# panel + .http editor wiring against fake servers on 127.0.0.1
# (test_rest_client). Pure tests list their sources; the panel test links the app.
if(NOTEPATRA_BUILD_TESTS)
    add_executable(test_http_file test_http_file.cpp src/http_file.cpp src/rest_history.cpp)
    target_include_directories(test_http_file PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_http_file PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_http_file)
    set_tests_properties(test_http_file PROPERTIES LABELS "unit;rest" TIMEOUT 60)

    add_executable(test_curl_convert test_curl_convert.cpp src/curl_convert.cpp)
    target_include_directories(test_curl_convert PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_curl_convert PRIVATE Qt5::Core)
    notepatra_add_qt_test(test_curl_convert)
    set_tests_properties(test_curl_convert PROPERTIES LABELS "unit;rest" TIMEOUT 60)

    set(REST_CLIENT_TEST_SOURCES ${SOURCES})
    list(FILTER REST_CLIENT_TEST_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_rest_client test_rest_client.cpp ${REST_CLIENT_TEST_SOURCES} ${HEADERS})
    add_dependencies(test_rest_client rust_core)
    target_compile_definitions(test_rest_client PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_rest_client PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include
        ${QSCINTILLA_INCLUDE}
    )
    target_link_libraries(test_rest_client PRIVATE
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_rest_client PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_rest_client PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_rest_client PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_rest_client PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_rest_client PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_rest_client PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_rest_client PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_rest_client PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_rest_client PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_rest_client)
    set_tests_properties(test_rest_client PROPERTIES LABELS "integration;rest" TIMEOUT 180)
    message(STATUS "Regression tests enabled — targets: test_http_file, test_curl_convert, test_rest_client")
endif()

# v0.1.139 — UI translations. test_i18n: the language list derived from the
# :/i18n/ resource, install() for every bundled language (seeded Preferences
# strings + Qt's standard buttons), English fallback, and the Preferences
# Language combo (userData codes, save). test_i18n_render: Devanagari shaping
# and CJK glyph coverage with whatever system font supports the script; skips
# with the missing font's name when there is none.
if(NOTEPATRA_BUILD_TESTS)
    add_executable(test_i18n test_i18n.cpp src/ui_language.cpp src/preferences.cpp
        src/network_policy.cpp src/preferences.h)
    target_include_directories(test_i18n PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_i18n PRIVATE
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_link_libraries(test_i18n PRIVATE notepatra_i18n Qt5::Widgets Qt5::Network Qt5::Test)
    notepatra_add_qt_test(test_i18n)
    set_tests_properties(test_i18n PROPERTIES LABELS "unit;i18n" TIMEOUT 60)

    add_executable(test_i18n_render test_i18n_render.cpp)
    target_link_libraries(test_i18n_render PRIVATE Qt5::Widgets Qt5::Test)
    notepatra_add_qt_test(test_i18n_render)
    set_tests_properties(test_i18n_render PROPERTIES LABELS "unit;i18n" TIMEOUT 60)

    # The singular/plural string pairs that became one %n message render the
    # old English exactly (notepatra_en.ts), for counts 0, 1, 2, 5.
    add_executable(test_i18n_plurals test_i18n_plurals.cpp src/ui_language.cpp)
    target_include_directories(test_i18n_plurals PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_compile_definitions(test_i18n_plurals PRIVATE
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
        NOTEPATRA_LRELEASE="$<TARGET_FILE:Qt5::lrelease>")
    target_link_libraries(test_i18n_plurals PRIVATE notepatra_i18n Qt5::Core Qt5::Test)
    notepatra_add_qt_test(test_i18n_plurals)
    set_tests_properties(test_i18n_plurals PROPERTIES LABELS "unit;i18n" TIMEOUT 60)
    message(STATUS "Regression tests enabled — targets: test_i18n, test_i18n_render, test_i18n_plurals")
endif()

# v0.1.140 — Preferences > AI Base URL: a stored http:// public URL no longer
# blocks OK/Apply, a new one is still refused; home-network names
# (single label, .home.arpa, .ts.net) pass the http check but not the strict
# cloud-free rule (test_preferences_base_url.cpp).
if(NOTEPATRA_BUILD_TESTS)
    add_executable(test_preferences_base_url test_preferences_base_url.cpp src/ui_language.cpp
        src/preferences.cpp src/network_policy.cpp src/preferences.h)
    target_include_directories(test_preferences_base_url PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_preferences_base_url PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::Network Qt5::Test)
    notepatra_add_qt_test(test_preferences_base_url)
    set_tests_properties(test_preferences_base_url PROPERTIES
        LABELS "unit;security;network-policy;preferences" TIMEOUT 60)
    message(STATUS "Regression test enabled — target: test_preferences_base_url")
endif()

# v0.1.139 — every bundled language (and the pseudo-locale) on the real UI:
# missing glyphs and duplicate top-level mnemonics fail; clipping, menu-bar
# overflow and in-menu mnemonic clashes are reported (test_i18n_ui_audit.cpp).
if(NOTEPATRA_BUILD_TESTS)
    set(I18N_AUDIT_SOURCES ${SOURCES})
    list(FILTER I18N_AUDIT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_i18n_ui_audit test_i18n_ui_audit.cpp ${I18N_AUDIT_SOURCES} ${HEADERS})
    add_dependencies(test_i18n_ui_audit rust_core)
    if(TARGET notepatra_pseudo)
        add_dependencies(test_i18n_ui_audit notepatra_pseudo)
    endif()
    target_compile_definitions(test_i18n_ui_audit PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_i18n_ui_audit PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_i18n_ui_audit PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_i18n_ui_audit PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_i18n_ui_audit PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_i18n_ui_audit PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_i18n_ui_audit PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_i18n_ui_audit PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_i18n_ui_audit PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_i18n_ui_audit PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_i18n_ui_audit PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_i18n_ui_audit PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_i18n_ui_audit COMMAND $<TARGET_FILE:test_i18n_ui_audit>)
    set_tests_properties(test_i18n_ui_audit PROPERTIES
        LABELS "integration;i18n;mainwindow"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen;NOTEPATRA_I18N_DIR=${_np_i18n_dir};NOTEPATRA_AUDIT_REPORT=${CMAKE_BINARY_DIR}/i18n/ui_audit_report.txt"
        TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_i18n_ui_audit")
endif()

# v0.1.140 — the interface language switches live (Preferences OK / Apply):
# one window switched through every language and back must show exactly
# the texts of a fresh window in that language, with the user's tabs, edits,
# AI prompt, Find text, terminal and keyboard intact (test_i18n_live_switch.cpp).
if(NOTEPATRA_BUILD_TESTS)
    set(I18N_LIVE_SOURCES ${SOURCES})
    list(FILTER I18N_LIVE_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_i18n_live_switch test_i18n_live_switch.cpp ${I18N_LIVE_SOURCES} ${HEADERS})
    add_dependencies(test_i18n_live_switch rust_core)
    target_compile_definitions(test_i18n_live_switch PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_i18n_live_switch PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_i18n_live_switch PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_i18n_live_switch PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_i18n_live_switch PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_i18n_live_switch PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_i18n_live_switch PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_i18n_live_switch PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_i18n_live_switch PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_i18n_live_switch PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_i18n_live_switch PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_i18n_live_switch PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_i18n_live_switch COMMAND $<TARGET_FILE:test_i18n_live_switch>)
    set_tests_properties(test_i18n_live_switch PROPERTIES
        LABELS "integration;i18n;mainwindow"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 600)
    message(STATUS "Regression test enabled — target: test_i18n_live_switch")
endif()

# Monkey test (seeded random input into a real MainWindow); Linux only, offscreen message boxes crash Windows.
if(NOTEPATRA_BUILD_TESTS AND UNIX AND NOT APPLE AND EXISTS "${CMAKE_SOURCE_DIR}/test_monkey.cpp")
    set(MONKEY_SOURCES ${SOURCES})
    list(FILTER MONKEY_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_monkey test_monkey.cpp ${MONKEY_SOURCES} ${HEADERS})
    add_dependencies(test_monkey rust_core)
    target_compile_definitions(test_monkey PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_monkey PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_monkey PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB} pthread dl m xcb)
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_monkey PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_monkey PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_monkey PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_monkey PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_monkey PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_monkey COMMAND $<TARGET_FILE:test_monkey>)
    # 30 s by default (NOTEPATRA_MONKEY_SECS); its watchdog ends a run at that plus 240 s.
    set_tests_properties(test_monkey PROPERTIES
        LABELS "integration;mainwindow;monkey"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 420)
    message(STATUS "Regression test enabled — target: test_monkey")
endif()

# v0.1.141 — the brand orange as TEXT reads at WCAG AA (4.5:1) in Light, Dark
# and Monokai: the text shades, every orange text a real MainWindow draws
# (also under the mouse), and no orange literal outside theme_detect.h
# (test_theme_orange_text.cpp).
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_theme_orange_text.cpp")
    set(ORANGE_TEXT_SOURCES ${SOURCES})
    list(FILTER ORANGE_TEXT_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_theme_orange_text test_theme_orange_text.cpp ${ORANGE_TEXT_SOURCES} ${HEADERS})
    add_dependencies(test_theme_orange_text rust_core)
    target_compile_definitions(test_theme_orange_text PRIVATE
        NOTEPATRA_VERSION="${PROJECT_VERSION}"
        NOTEPATRA_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
    target_include_directories(test_theme_orange_text PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_theme_orange_text PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_theme_orange_text PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_theme_orange_text PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_theme_orange_text PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_theme_orange_text PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_theme_orange_text PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_theme_orange_text PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_theme_orange_text PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_theme_orange_text PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_theme_orange_text PRIVATE ${DUCKDB_LIBRARY})
    endif()
    add_test(NAME test_theme_orange_text COMMAND $<TARGET_FILE:test_theme_orange_text>)
    set_tests_properties(test_theme_orange_text PROPERTIES
        LABELS "integration;theme;palette;mainwindow"
        ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        TIMEOUT 600)
    message(STATUS "Regression test enabled — target: test_theme_orange_text")
endif()

# v0.1.139 — Numbers setting (src/numerals.h): Devanagari digits in the
# numbers the app reports under the Hindi UI (status bar with ASCII label
# properties, Find counts, Search Results), ASCII under Hindi + latin and
# every other bundled language, the Preferences choice, and the document,
# line-number margin and an MCP get_status reply staying ASCII. Real
# MainWindow; links the translation catalogues to install each language.
if(NOTEPATRA_BUILD_TESTS)
    set(NUMERALS_SOURCES ${SOURCES})
    list(FILTER NUMERALS_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_numerals test_numerals.cpp ${NUMERALS_SOURCES} ${HEADERS})
    add_dependencies(test_numerals rust_core)
    target_compile_definitions(test_numerals PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_numerals PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_numerals PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_numerals PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_numerals PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_numerals PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_numerals PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_numerals PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_numerals PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_numerals PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_numerals PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_numerals PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_numerals)
    set_tests_properties(test_numerals PROPERTIES LABELS "integration;i18n;mainwindow" TIMEOUT 180)
    message(STATUS "Regression test enabled — target: test_numerals")
endif()

# v0.1.140 — phonetic typing on by itself in text under the Hindi interface
# (src/typing_auto.h, MainWindow typing wiring, Preferences) and Hindi word
# suggestions (src/hindi_words.*, resources/hindi/hi_words.txt). Real
# MainWindows with the real engine; links the catalogues to install en, hi.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_typing_auto.cpp")
    set(TYPING_AUTO_SOURCES ${SOURCES})
    list(FILTER TYPING_AUTO_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_typing_auto test_typing_auto.cpp ${TYPING_AUTO_SOURCES} ${HEADERS})
    add_dependencies(test_typing_auto rust_core)
    target_compile_definitions(test_typing_auto PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_typing_auto PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_typing_auto PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_typing_auto PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_typing_auto PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_typing_auto PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_typing_auto PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_typing_auto PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_typing_auto PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_typing_auto PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_typing_auto PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_typing_auto PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_typing_auto)
    set_tests_properties(test_typing_auto PROPERTIES
        LABELS "regression;editor;typing;i18n" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_typing_auto")
endif()

# v0.1.141 — speed regressions (test_perf_v0141.cpp): Find All maps hits to
# lines in one pass, Replace All keeps the view (and its Undo restyles only
# the top), project search columns continue along a line, scrolling deep in
# a big file no longer counts its characters (no screen reader), other
# tabs' Hindi words are counted off the GUI thread, the font family list is
# read once per process, emoji search waits for typing to pause, and whether
# a screen reader runs comes from the platform (a private D-Bus session bus
# with a stand-in AT-SPI launcher on Linux), not Qt's own state. One binary,
# one ctest test per section (argv[1]); real MainWindows. RUN_SERIAL: the
# sections compare timings measured in the same run.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_perf_v0141.cpp")
    set(PERF_V0141_SOURCES ${SOURCES})
    list(FILTER PERF_V0141_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_perf_v0141 test_perf_v0141.cpp ${PERF_V0141_SOURCES} ${HEADERS}
                   ${NP_A11Y_WATCH_SOURCES})
    add_dependencies(test_perf_v0141 rust_core)
    target_compile_definitions(test_perf_v0141 PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_perf_v0141 PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_perf_v0141 PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts Qt5::Test
        ${QSCINTILLA_LIB} ${RUST_LIB} ${NP_A11Y_WATCH_LIBS})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_perf_v0141 PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_perf_v0141 PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_perf_v0141 PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_perf_v0141 PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_perf_v0141 PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_perf_v0141 PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_perf_v0141 PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_perf_v0141 PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_perf_v0141 PRIVATE ${DUCKDB_LIBRARY})
    endif()
    foreach(_section find_all replace_all project_columns hindi accessibility fonts emoji
                     typing_end a11y_status)
        add_test(NAME test_perf_${_section}
            COMMAND ${CMAKE_COMMAND} -E env QT_QPA_PLATFORM=offscreen
                    $<TARGET_FILE:test_perf_v0141> ${_section})
        set_tests_properties(test_perf_${_section} PROPERTIES
            LABELS "regression;perf;v0141" TIMEOUT 300 RUN_SERIAL TRUE)
    endforeach()
    message(STATUS "Regression test enabled — target: test_perf_v0141")
endif()

# v0.1.141 — screen-reader support (src/np_a11y.*): the decision for Linux,
# Windows and macOS from injected answers, the cached answer and its signal,
# Qt's own "accessibility active" deciding only when there is no status to
# read, the environment variable, the Preferences value. Pure logic; the platform readers and the editor's
# use of it are test_perf_a11y_status.
if(NOTEPATRA_BUILD_TESTS AND EXISTS "${CMAKE_SOURCE_DIR}/test_a11y_decision.cpp")
    add_executable(test_a11y_decision test_a11y_decision.cpp
        ${CMAKE_SOURCE_DIR}/src/np_a11y.cpp ${CMAKE_SOURCE_DIR}/src/np_a11y.h)
    target_include_directories(test_a11y_decision PRIVATE ${CMAKE_SOURCE_DIR}/src)
    target_link_libraries(test_a11y_decision PRIVATE Qt5::Gui Qt5::Test)
    notepatra_add_qt_test(test_a11y_decision)
    set_tests_properties(test_a11y_decision PROPERTIES
        LABELS "regression;a11y;v0141" TIMEOUT 120)
    message(STATUS "Regression test enabled — target: test_a11y_decision")
endif()

# v0.1.139 — Edit > Insert > Emoji & Symbols and Alt+X (src/emoji_picker.*,
# src/emoji_data.*, src/unicode_hex.h, resources/emoji/emoji_table.txt):
# table integrity, search and the Characters pack interface, every cell draws
# a glyph, Alt+X both ways with refusals and undo, the picker by mouse and by
# keyboard, every caret, skin tones, Recent. Real MainWindow.
if(NOTEPATRA_BUILD_TESTS)
    set(EMOJI_PICKER_SOURCES ${SOURCES})
    list(FILTER EMOJI_PICKER_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_emoji_picker test_emoji_picker.cpp ${EMOJI_PICKER_SOURCES} ${HEADERS})
    add_dependencies(test_emoji_picker rust_core)
    target_compile_definitions(test_emoji_picker PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_emoji_picker PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_emoji_picker PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::Test Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_emoji_picker PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_emoji_picker PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_emoji_picker PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_emoji_picker PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_emoji_picker PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_emoji_picker PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_emoji_picker PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_emoji_picker PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_emoji_picker PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_emoji_picker)
    set_tests_properties(test_emoji_picker PROPERTIES LABELS "integration;unicode;mainwindow" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_emoji_picker")
endif()

# v0.1.141 — the Built-in Tools toolbar at 1x, 1.25x, 1.5x and 2x: every icon
# is whole at the screen's density (it was drawn at scale², cut to its
# top-left quarter at 2x) and every label fits. Real MainWindow, one child
# process per QT_SCALE_FACTOR.
if(NOTEPATRA_BUILD_TESTS)
    set(TOOLBAR_HIDPI_SOURCES ${SOURCES})
    list(FILTER TOOLBAR_HIDPI_SOURCES EXCLUDE REGEX "src/main\\.cpp$")
    add_executable(test_toolbar_icons_hidpi test_toolbar_icons_hidpi.cpp ${TOOLBAR_HIDPI_SOURCES} ${HEADERS})
    add_dependencies(test_toolbar_icons_hidpi rust_core)
    target_compile_definitions(test_toolbar_icons_hidpi PRIVATE NOTEPATRA_VERSION="${PROJECT_VERSION}")
    target_include_directories(test_toolbar_icons_hidpi PRIVATE
        ${CMAKE_SOURCE_DIR}/src ${CMAKE_SOURCE_DIR}/src/charts
        ${CMAKE_SOURCE_DIR}/rust-core/include ${QSCINTILLA_INCLUDE})
    target_link_libraries(test_toolbar_icons_hidpi PRIVATE notepatra_i18n
        Qt5::Widgets Qt5::Test Qt5::PrintSupport Qt5::Network Qt5::Concurrent Qt5::Sql Qt5::Charts
        ${QSCINTILLA_LIB} ${RUST_LIB})
    if(NOTEPATRA_WITH_WEBENGINE)
        target_compile_definitions(test_toolbar_icons_hidpi PRIVATE NOTEPATRA_WITH_WEBENGINE=1)
        target_link_libraries(test_toolbar_icons_hidpi PRIVATE Qt5::WebEngineWidgets)
    endif()
    if(WIN32)
        target_compile_definitions(test_toolbar_icons_hidpi PRIVATE QSCINTILLA_DLL)
        target_link_libraries(test_toolbar_icons_hidpi PRIVATE
            ws2_32 userenv bcrypt ntdll synchronization advapi32 ole32 shell32 dbghelp
            kernel32 user32 gdi32 winspool comdlg32)
    elseif(APPLE)
        target_link_libraries(test_toolbar_icons_hidpi PRIVATE pthread dl m
            "-framework Security" "-framework CoreFoundation")
    else()
        target_link_libraries(test_toolbar_icons_hidpi PRIVATE pthread dl m xcb)
    endif()
    if(NOTEPATRA_USE_DUCKDB AND DUCKDB_INCLUDE_DIR AND DUCKDB_LIBRARY)
        target_compile_definitions(test_toolbar_icons_hidpi PRIVATE NOTEPATRA_HAVE_DUCKDB=1)
        target_include_directories(test_toolbar_icons_hidpi PRIVATE ${DUCKDB_INCLUDE_DIR})
        target_link_libraries(test_toolbar_icons_hidpi PRIVATE ${DUCKDB_LIBRARY})
    endif()
    notepatra_add_qt_test(test_toolbar_icons_hidpi)
    set_tests_properties(test_toolbar_icons_hidpi PROPERTIES LABELS "integration;hidpi;mainwindow" TIMEOUT 300)
    message(STATUS "Regression test enabled — target: test_toolbar_icons_hidpi")
endif()

# v0.1.139 — every Qt test binary can run under a UI language: one that does
# not already compile src/ui_language.cpp (the ${SOURCES} integration tests
# do) gets it here, so its NOTEPATRA_UI_LANGUAGE startup hook installs the
# catalogues from NOTEPATRA_I18N_DIR for scripts/i18n-suite.sh (the leak run
# covers the wire, MCP and AI tool tests this way). Unset, it does nothing.
if(NOTEPATRA_BUILD_TESTS)
    get_property(_np_i18n_targets DIRECTORY "${CMAKE_SOURCE_DIR}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(_t IN LISTS _np_i18n_targets)
        if(NOT _t MATCHES "^test_")
            continue()
        endif()
        get_target_property(_type ${_t} TYPE)
        get_target_property(_srcs ${_t} SOURCES)
        get_target_property(_libs ${_t} LINK_LIBRARIES)
        if(_type STREQUAL "EXECUTABLE" AND _libs MATCHES "Qt5::"
           AND NOT _srcs MATCHES "ui_language\\.cpp")
            target_sources(${_t} PRIVATE "${CMAKE_SOURCE_DIR}/src/ui_language.cpp")
        endif()
    endforeach()
endif()

# v0.1.57 hit a CI regression because test_edit_plan was registered with
# CTest but missing from build.yml's hardcoded --target list — this
# discovery loop prevents that class of failure forever.
if(NOTEPATRA_BUILD_TESTS)
    get_property(_all_targets DIRECTORY "${CMAKE_SOURCE_DIR}" PROPERTY BUILDSYSTEM_TARGETS)
    set(_test_targets "")
    foreach(_t IN LISTS _all_targets)
        if(_t MATCHES "^test_")
            get_target_property(_type ${_t} TYPE)
            if(_type STREQUAL "EXECUTABLE")
                list(APPEND _test_targets ${_t})
            endif()
        endif()
    endforeach()
    if(_test_targets)
        add_custom_target(notepatra_all_tests DEPENDS ${_test_targets})
        list(LENGTH _test_targets _n)
        message(STATUS "Aggregated ${_n} test_* executables into notepatra_all_tests")
    endif()
endif()

# Sanitizer subset: tests that do not compile the whole app, plus these integration tests.
if(NOTEPATRA_BUILD_TESTS AND NOTEPATRA_SANITIZE)
    set(_np_san_integration test_git_tool test_edit_journal test_ai_agent_loop test_monkey)
    get_property(_np_targets DIRECTORY "${CMAKE_SOURCE_DIR}" PROPERTY BUILDSYSTEM_TARGETS)
    set(_np_san_targets "")
    foreach(_t IN LISTS _np_targets)
        if(NOT _t MATCHES "^test_")
            continue()
        endif()
        get_target_property(_type ${_t} TYPE)
        if(NOT _type STREQUAL "EXECUTABLE")
            continue()
        endif()
        get_target_property(_srcs ${_t} SOURCES)
        list(FILTER _srcs INCLUDE REGEX "src/mainwindow\\.cpp$")
        if(NOT _srcs OR _t IN_LIST _np_san_integration)
            list(APPEND _np_san_targets ${_t})
        endif()
    endforeach()
    add_custom_target(notepatra_sanitize_tests DEPENDS ${_np_san_targets})
    list(JOIN _np_san_targets "\n" _np_san_lines)
    file(WRITE "${CMAKE_BINARY_DIR}/sanitize-tests.txt" "${_np_san_lines}\n")
    list(LENGTH _np_san_targets _n)
    message(STATUS "Sanitizer subset: ${_n} test targets in notepatra_sanitize_tests")
endif()

# v0.1.114's second tag run: a test with no TIMEOUT hung macOS CI for 2 hours
# (plain enable_testing() has no default — a wedged test waits for the 6-hour
# job kill). Every test gets a ceiling; explicit per-test TIMEOUTs win.
if(NOTEPATRA_BUILD_TESTS)
    get_property(_all_tests DIRECTORY "${CMAKE_SOURCE_DIR}" PROPERTY TESTS)
    foreach(_t IN LISTS _all_tests)
        get_test_property(${_t} TIMEOUT _to)
        if(NOT _to)
            set_tests_properties(${_t} PROPERTIES TIMEOUT 600)
        endif()
    endforeach()
endif()

# Tests never run the startup update check. Many tests build a real MainWindow
# and outlive its 3 s update-check timer; they used to call GitHub, and on a
# branch older than the newest release a modal "new version" box failed or
# hung them. APPEND keeps each test's own ENVIRONMENT (QT_QPA_PLATFORM=...);
# tests wrapped in `cmake -E env` inherit it through the wrapper. Keep this
# block LAST so every test registered above is covered;
# test_startup_update_check fails if any registered test lacks the variable.
if(NOTEPATRA_BUILD_TESTS)
    get_property(_all_tests DIRECTORY "${CMAKE_SOURCE_DIR}" PROPERTY TESTS)
    if(_all_tests)
        set_property(TEST ${_all_tests} APPEND PROPERTY ENVIRONMENT "NOTEPATRA_NO_UPDATE_CHECK=1")
        if(WIN32)
            # With no console window (CI), QtTest's report and qWarning() go to
            # OutputDebugString on Windows, so ctest showed a failing QtTest
            # binary with no output at all.
            set_property(TEST ${_all_tests} APPEND PROPERTY ENVIRONMENT "QT_FORCE_STDERR_LOGGING=1")
        endif()
    endif()
endif()
