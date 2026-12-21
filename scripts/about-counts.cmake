# about-counts.cmake — the lexer and file-extension counts the About box
# shows, derived from src/lexerutils.cpp exactly as scripts/stale-text-check.sh
# derives them (that script runs this file with -P and compares).
#
#   include(scripts/about-counts.cmake)      sets NOTEPATRA_LEXER_COUNT and
#                                            NOTEPATRA_FILE_EXT_COUNT
#   cmake -DNP_ROOT=<repo> -P scripts/about-counts.cmake
#                                            prints "lexers=N extensions=M"

if(NOT NP_ROOT)
    if(CMAKE_SOURCE_DIR)
        set(NP_ROOT "${CMAKE_SOURCE_DIR}")
    else()
        get_filename_component(NP_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." ABSOLUTE)
    endif()
endif()
set(_np_lexutils_file "${NP_ROOT}/src/lexerutils.cpp")
file(READ "${_np_lexutils_file}" _np_text)
# ';' would split CMake lists; no count below depends on it.
string(REPLACE ";" "" _np_text "${_np_text}")

# Lines that create a lexer (grep -cE 'return new Qsci|return new Lexer|new Lexer[A-Z]').
string(REGEX MATCHALL "[^\n]*(return new Qsci|return new Lexer|new Lexer[A-Z])[^\n]*"
       _np_lexer_lines "${_np_text}")
list(LENGTH _np_lexer_lines NOTEPATRA_LEXER_COUNT)

# Distinct keys of the extMap block, from its opening line to the first
# line that is exactly four spaces and "};".
string(FIND "${_np_text}" "static const QHash<QString, QString> extMap = {" _np_begin)
string(SUBSTRING "${_np_text}" ${_np_begin} -1 _np_block)
string(FIND "${_np_block}" "\n    }" _np_end)
string(SUBSTRING "${_np_block}" 0 ${_np_end} _np_block)
string(REGEX MATCHALL "{ *\"[^\"]+\" *," _np_pairs "${_np_block}")
set(_np_keys "")
foreach(_np_pair IN LISTS _np_pairs)
    string(REGEX REPLACE "^{ *\"([^\"]+)\" *,$" "\\1" _np_key "${_np_pair}")
    list(APPEND _np_keys "${_np_key}")
endforeach()
list(REMOVE_DUPLICATES _np_keys)
list(LENGTH _np_keys NOTEPATRA_FILE_EXT_COUNT)

if(CMAKE_SCRIPT_MODE_FILE)
    message("lexers=${NOTEPATRA_LEXER_COUNT} extensions=${NOTEPATRA_FILE_EXT_COUNT}")
else()
    set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_np_lexutils_file}")
endif()
