# Runs clang-tidy over the files the tidy target names, reporting in the headers
# its filter matches (cmake/FyleriaTidy.cmake). FYLERIA_TIDY_JOBS, read when the
# target runs, caps how many run at once: each takes a gigabyte or two, so a run
# on every core can exhaust the memory. Unset, run-clang-tidy takes every core.

include("${ARGUMENTS}")
set(_jobs "")
if(NOT "$ENV{FYLERIA_TIDY_JOBS}" STREQUAL "")
    set(_jobs -j "$ENV{FYLERIA_TIDY_JOBS}")
endif()
execute_process(
    COMMAND "${RUN_CLANG_TIDY}" -quiet ${_jobs} -p "${BINARY_DIR}" -clang-tidy-binary "${CLANG_TIDY}"
            "-header-filter=${HEADER_FILTER}" ${FILES}
    COMMAND_ERROR_IS_FATAL ANY)
