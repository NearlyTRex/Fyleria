# The tidy target: clang-tidy, from the compiler's own LLVM release, over the
# tests and the engine modules already brought up to the standard, with the
# checks in .clang-tidy. A module joins FYLERIA_TIDY_PATHS, and the
# HeaderFilterRegex in .clang-tidy, when it is modernised.

set(FYLERIA_TIDY_PATHS
    Tests/
    Project/Fyleria/Utility/Converters.cpp
    Project/Fyleria/Utility/Errors.cpp
    Project/Fyleria/Utility/FantasyName.cpp
    Project/Fyleria/Utility/Logging.cpp
    Project/Fyleria/Utility/Random.cpp
    Project/Fyleria/Utility/Time.cpp)

if(FYLERIA_LLVM_MAJOR)
    find_program(FYLERIA_RUN_CLANG_TIDY NAMES run-clang-tidy-${FYLERIA_LLVM_MAJOR} run-clang-tidy
                 HINTS "${FYLERIA_LLVM_BIN}")
endif()
if(FYLERIA_CLANG_TIDY AND FYLERIA_RUN_CLANG_TIDY)
    set(_files "")
    foreach(_path IN LISTS FYLERIA_TIDY_PATHS)
        list(APPEND _files "${PROJECT_SOURCE_DIR}/${_path}")
    endforeach()
    add_custom_target(tidy
        COMMAND "${FYLERIA_RUN_CLANG_TIDY}" -quiet -p "${PROJECT_BINARY_DIR}"
            -clang-tidy-binary "${FYLERIA_CLANG_TIDY}" ${_files}
        WORKING_DIRECTORY "${PROJECT_SOURCE_DIR}"
        VERBATIM)
endif()
