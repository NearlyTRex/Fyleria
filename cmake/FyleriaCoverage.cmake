# Runs the tests instrumented, merges what they reached and exports it as an
# lcov tracefile, coverage/coverage.lcov under the build tree, for TestRex's
# C++ coverage gate. The third-party libraries and the tests themselves are
# left out of it; TestRex chooses what else to measure.

set(_profiles "${BINARY_DIR}/coverage")
file(REMOVE_RECURSE "${_profiles}")
file(MAKE_DIRECTORY "${_profiles}")

# Each test process writes its own profile, so they can run in parallel
set(ENV{LLVM_PROFILE_FILE} "${_profiles}/%p.profraw")
cmake_host_system_information(RESULT _cores QUERY NUMBER_OF_LOGICAL_CORES)
if(NOT "$ENV{CMAKE_BUILD_PARALLEL_LEVEL}" STREQUAL "")
    set(_cores "$ENV{CMAKE_BUILD_PARALLEL_LEVEL}")
endif()
execute_process(COMMAND ctest -C "${CONFIG}" -j ${_cores} --output-on-failure
                WORKING_DIRECTORY "${BINARY_DIR}" RESULT_VARIABLE _ctest)
if(_ctest)
    message(FATAL_ERROR "tests failed")
endif()

file(GLOB _raw "${_profiles}/*.profraw")
if(NOT _raw)
    message(FATAL_ERROR "no coverage profiles were written")
endif()
execute_process(COMMAND "${LLVM_PROFDATA}" merge -sparse ${_raw} -o "${_profiles}/merged.profdata"
                COMMAND_ERROR_IS_FATAL ANY)

string(REPLACE "|" ";" TEST_PROGRAMS "${TEST_PROGRAMS}")
list(POP_FRONT TEST_PROGRAMS _first)
set(_objects "")
foreach(_program IN LISTS TEST_PROGRAMS)
    list(APPEND _objects -object "${_program}")
endforeach()
execute_process(
    COMMAND "${LLVM_COV}" export -format=lcov "-instr-profile=${_profiles}/merged.profdata"
            "-ignore-filename-regex=^/usr/|/Project/Libs/|/Tests/|/_deps/|/generated/" "${_first}" ${_objects}
    OUTPUT_FILE "${_profiles}/coverage.lcov"
    COMMAND_ERROR_IS_FATAL ANY)
message(STATUS "coverage: ${_profiles}/coverage.lcov")
