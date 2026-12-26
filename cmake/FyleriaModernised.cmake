# The engine files brought up to ENGINE.md's standard. A modernised file joins
# FYLERIA_MODERNISED, header and source alike, and the tidy target holds it to
# .clang-tidy (cmake/FyleriaTidy.cmake).
#
# Each header also compiles on its own, as part of FyleriaLib, from a generated
# source that includes only it. That source is what tidy reads the header
# through: the tests reach the engine's headers as system headers, in which
# clang-tidy reports nothing.

# legacy: the engine files at the standard so far, until they are the whole of Project/Fyleria.
#   pyproject.toml's cpp_sources and require_tests_for name the same files for TestRex
set(FYLERIA_MODERNISED
    Project/Fyleria/Utility/Algorithms.h
    Project/Fyleria/Utility/Converters.h
    Project/Fyleria/Utility/Converters.cpp
    Project/Fyleria/Utility/Errors.h
    Project/Fyleria/Utility/Errors.cpp
    Project/Fyleria/Utility/FantasyName.h
    Project/Fyleria/Utility/FantasyName.cpp
    Project/Fyleria/Utility/Json.h
    Project/Fyleria/Utility/Logging.h
    Project/Fyleria/Utility/Logging.cpp
    Project/Fyleria/Utility/Random.h
    Project/Fyleria/Utility/Random.cpp
    Project/Fyleria/Utility/Time.h
    Project/Fyleria/Utility/Time.cpp)

set(FYLERIA_MODERNISED_SOURCES "")
set(FYLERIA_MODERNISED_HEADERS "")
set(FYLERIA_HEADER_CHECKS "")
foreach(_path IN LISTS FYLERIA_MODERNISED)
    if(_path MATCHES "\\.h$")
        list(APPEND FYLERIA_MODERNISED_HEADERS "${_path}")
        string(REGEX REPLACE "^Project/Fyleria/" "" _include "${_path}")
        set(_check "${PROJECT_BINARY_DIR}/generated/header_checks/${_include}.cpp")
        file(CONFIGURE OUTPUT "${_check}" CONTENT "#include \"${_include}\"\n")
        list(APPEND FYLERIA_HEADER_CHECKS "${_check}")
    else()
        list(APPEND FYLERIA_MODERNISED_SOURCES "${_path}")
    endif()
endforeach()
