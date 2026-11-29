# Unit tests: one GoogleTest program per engine module, from the test files
# that mirror it under unit/Project/Fyleria/<Module>/, each test registered
# with ctest on its own.

include(FetchContent)
include(GoogleTest)

FetchContent_Declare(googletest
    URL https://github.com/google/googletest/releases/download/v1.17.0/googletest-1.17.0.tar.gz
    URL_HASH SHA256=65fab701d9829d38cb77c14acdc431d2108bfdbf8979e40eb8ae567edf10b27c
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
# The engine links MSVC's runtime as a DLL; GoogleTest's default is the static one
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Warnings as errors in the tests, which the engine's code reaches as system
# headers until its modules are brought up to the same standard
add_library(FyleriaTestOptions INTERFACE)
if(MSVC)
    target_compile_options(FyleriaTestOptions INTERFACE /W4 /WX /external:anglebrackets /external:W0)
else()
    target_compile_options(FyleriaTestOptions INTERFACE -Wall -Wextra -Wpedantic -Werror)
endif()

# What the tests share: fixtures, sample data and mocks. The engine is linked
# whole, so code no test reaches still lands in each program and counts as
# uncovered instead of vanishing from the report.
file(GLOB_RECURSE FYLERIA_TEST_SUPPORT CONFIGURE_DEPENDS support/*.cpp)
add_library(FyleriaTestSupport STATIC ${FYLERIA_TEST_SUPPORT})
target_include_directories(FyleriaTestSupport PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(FyleriaTestSupport
    PUBLIC "$<LINK_LIBRARY:WHOLE_ARCHIVE,FyleriaLib>" GTest::gtest GTest::gmock
    PRIVATE FyleriaTestOptions)

# Every header under support/ compiles on its own
file(GLOB_RECURSE FYLERIA_TEST_HEADERS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS support/*.h)
set(FYLERIA_HEADER_CHECKS "")
foreach(header IN LISTS FYLERIA_TEST_HEADERS)
    set(check "${CMAKE_CURRENT_BINARY_DIR}/header_checks/${header}.cpp")
    file(CONFIGURE OUTPUT "${check}" CONTENT "#include \"${header}\"\n")
    list(APPEND FYLERIA_HEADER_CHECKS "${check}")
endforeach()
if(FYLERIA_HEADER_CHECKS)
    add_library(FyleriaTestHeaderChecks OBJECT ${FYLERIA_HEADER_CHECKS})
    target_link_libraries(FyleriaTestHeaderChecks PRIVATE FyleriaTestSupport FyleriaTestOptions)
endif()

set(FYLERIA_TEST_PROGRAMS "")
file(GLOB FYLERIA_TESTED_MODULES LIST_DIRECTORIES TRUE RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/unit/Project/Fyleria"
     CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/unit/Project/Fyleria/*")
foreach(module IN LISTS FYLERIA_TESTED_MODULES)
    file(GLOB_RECURSE tests CONFIGURE_DEPENDS "unit/Project/Fyleria/${module}/*.test.cpp")
    if(NOT tests)
        continue()
    endif()
    set(target FyleriaTest${module})
    add_executable(${target} ${tests})
    target_link_libraries(${target} PRIVATE FyleriaTestSupport GTest::gtest_main FyleriaTestOptions)
    fyleria_program(${target})
    # A test runs in well under a second; one stuck in a loop is ended
    gtest_discover_tests(${target} DISCOVERY_MODE PRE_TEST PROPERTIES TIMEOUT 30)
    list(APPEND FYLERIA_TEST_PROGRAMS "$<TARGET_FILE:${target}>")
endforeach()

# The tests run instrumented, their profiles merged and exported as the lcov
# tracefile TestRex measures: Build/<preset>/coverage/coverage.lcov
if(FYLERIA_COVERAGE)
    add_custom_target(coverage
        COMMAND "${CMAKE_COMMAND}"
            "-DBINARY_DIR=${PROJECT_BINARY_DIR}"
            "-DCONFIG=$<CONFIG>"
            "-DLLVM_PROFDATA=${FYLERIA_LLVM_PROFDATA}"
            "-DLLVM_COV=${FYLERIA_LLVM_COV}"
            # Joined with |, as a ; would split the definition into arguments of its own
            "-DTEST_PROGRAMS=$<JOIN:${FYLERIA_TEST_PROGRAMS},|>"
            -P "${PROJECT_SOURCE_DIR}/cmake/FyleriaCoverage.cmake"
        WORKING_DIRECTORY "${PROJECT_BINARY_DIR}"
        VERBATIM)
endif()
