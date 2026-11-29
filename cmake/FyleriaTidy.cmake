# The tidy target: clang-tidy, from the compiler's own LLVM release, with the
# checks in .clang-tidy, over the tests and the modernised engine files
# (cmake/FyleriaModernised.cmake): the sources themselves, and each header
# through the source that compiles it on its own. It reports in those headers
# and the test support; every other engine header stays quiet until its module
# is at the standard.

set(_files "${PROJECT_SOURCE_DIR}/Tests/" ${FYLERIA_HEADER_CHECKS})
foreach(_path IN LISTS FYLERIA_MODERNISED_SOURCES)
    list(APPEND _files "${PROJECT_SOURCE_DIR}/${_path}")
endforeach()
set(_headers "/Tests/(support|mocks)/")
foreach(_path IN LISTS FYLERIA_MODERNISED_HEADERS)
    string(REPLACE "." "\\." _escaped "${_path}")
    string(APPEND _headers "|/${_escaped}$")
endforeach()

if(FYLERIA_LLVM_MAJOR)
    find_program(FYLERIA_RUN_CLANG_TIDY NAMES run-clang-tidy-${FYLERIA_LLVM_MAJOR} run-clang-tidy
                 HINTS "${FYLERIA_LLVM_BIN}")
endif()
if(FYLERIA_CLANG_TIDY AND FYLERIA_RUN_CLANG_TIDY)
    # Handed to the run through a file, as the header filter's | and the list's ;
    # would each split a command-line definition
    set(_arguments "${PROJECT_BINARY_DIR}/FyleriaTidyArguments.cmake")
    file(WRITE "${_arguments}" "set(FILES [==[${_files}]==])\nset(HEADER_FILTER [==[${_headers}]==])\n")
    add_custom_target(tidy
        COMMAND "${CMAKE_COMMAND}"
            "-DRUN_CLANG_TIDY=${FYLERIA_RUN_CLANG_TIDY}"
            "-DCLANG_TIDY=${FYLERIA_CLANG_TIDY}"
            "-DBINARY_DIR=${PROJECT_BINARY_DIR}"
            "-DARGUMENTS=${_arguments}"
            -P "${PROJECT_SOURCE_DIR}/cmake/FyleriaRunTidy.cmake"
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        VERBATIM)
endif()
