cmake_minimum_required(VERSION 3.25)

project(Fyleria LANGUAGES C CXX)

# Debug and Release only, so every generator offers the same two configurations
set(CMAKE_CONFIGURATION_TYPES Debug Release CACHE STRING "" FORCE)

# Instrumented builds, each from its own preset and build tree
option(FYLERIA_COVERAGE "Instrument for clang source-based coverage, and add the coverage target" OFF)
option(FYLERIA_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer" OFF)

# Compiler options
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(MSVC)
    add_compile_options(/utf-8)
endif()

# Helpers
list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(FyleriaOutput)
include(FyleriaTools)
include(FyleriaModernised)

# Third party
add_subdirectory(Project/Libs)

# Engine
add_subdirectory(Project/Fyleria)

# Tests
enable_testing()
add_subdirectory(Tests)

# Checks
include(FyleriaTidy)
