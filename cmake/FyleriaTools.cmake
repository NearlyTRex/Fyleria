# The LLVM tools that read what the compiler wrote, and the instrumentation the
# coverage and sanitizer builds add. The profile format and clang-tidy's checks
# change between releases, so every tool comes from the compiler's own release.

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    string(REGEX MATCH "^[0-9]+" FYLERIA_LLVM_MAJOR "${CMAKE_CXX_COMPILER_VERSION}")
    set(FYLERIA_LLVM_BIN "/usr/lib/llvm-${FYLERIA_LLVM_MAJOR}/bin")
    find_program(FYLERIA_CLANG_TIDY NAMES clang-tidy-${FYLERIA_LLVM_MAJOR} clang-tidy HINTS "${FYLERIA_LLVM_BIN}")
endif()

# Settings every Fyleria target takes on top of its own
add_library(FyleriaInstrumentation INTERFACE)

if(FYLERIA_COVERAGE)
    if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        message(FATAL_ERROR "FYLERIA_COVERAGE needs clang: coverage is clang's source-based coverage")
    endif()
    find_program(FYLERIA_LLVM_PROFDATA NAMES llvm-profdata-${FYLERIA_LLVM_MAJOR} llvm-profdata
                 HINTS "${FYLERIA_LLVM_BIN}" REQUIRED)
    find_program(FYLERIA_LLVM_COV NAMES llvm-cov-${FYLERIA_LLVM_MAJOR} llvm-cov HINTS "${FYLERIA_LLVM_BIN}" REQUIRED)
    # legacy: clang leaves code in system headers out of its coverage unless told otherwise,
    #   and the tests reach the engine's headers as system headers (Project/Fyleria/CMakeLists.txt)
    target_compile_options(FyleriaInstrumentation INTERFACE
        -fprofile-instr-generate -fcoverage-mapping "SHELL:-mllvm -system-headers-coverage")
    target_link_options(FyleriaInstrumentation INTERFACE -fprofile-instr-generate)
endif()

# The first error stops the run, so a test can't carry on past it
if(FYLERIA_SANITIZE)
    set(_sanitize -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_compile_options(FyleriaInstrumentation INTERFACE ${_sanitize})
    target_link_options(FyleriaInstrumentation INTERFACE ${_sanitize})
endif()
