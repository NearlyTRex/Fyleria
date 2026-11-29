#!/usr/bin/env bash
# build.sh — configure and build Fyleria from its CMake presets, and run its tests. The checks
# a change must pass are gates.sh's.
#
# The preset is the host's: linux (LLVM's clang and libc++) or, from Git Bash, windows (Ninja
# and MSVC, from a Visual Studio developer shell). Builds land in Build/<preset> and the
# programs in Bin, which run.sh starts. Debug is the default; --release (or
# FYLERIA_CONFIG=release) builds Release instead.
#
#   ./build.sh                     # configure and build Debug
#   ./build.sh --release           # the same, Release
#   ./build.sh test                # build, then run the unit tests
#   ./build.sh --release test
#   ./build.sh --jobs 4            # at most 4 compiles at once (or FYLERIA_JOBS=4)
#   ./build.sh -- --target FyleriaTestCharacter   # arguments after -- go to cmake --build
#
# Every run configures from the preset first: a build's own reconfigure reuses the cache, so
# a preset change, such as a new compiler, would never reach it.

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
config="${FYLERIA_CONFIG:-debug}"
jobs="${FYLERIA_JOBS:-}"
command=build
build_args=()

while [ "$#" -gt 0 ]; do
    case "$1" in
        --debug) config=debug ;;
        --release) config=release ;;
        --jobs)
            jobs="${2:-}"
            shift
            ;;
        build | test) command="$1" ;;
        --)
            shift
            build_args=("$@")
            break
            ;;
        -h | --help)
            sed -n '2,/^[^#]/{/^#/p}' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *)
            echo "build.sh: unknown argument '$1' (build, test, --debug, --release, --jobs N, or -- and cmake --build's own)" >&2
            exit 2
            ;;
    esac
    shift
done

case "$config" in
    debug | release) ;;
    *)
        echo "build.sh: FYLERIA_CONFIG is debug or release, not '$config'" >&2
        exit 2
        ;;
esac
if [ -n "$jobs" ]; then
    if ! [[ "$jobs" =~ ^[1-9][0-9]*$ ]]; then
        echo "build.sh: --jobs takes a number of jobs, not '$jobs'" >&2
        exit 2
    fi
    export CMAKE_BUILD_PARALLEL_LEVEL="$jobs"
fi

case "$(uname -s)" in
    Linux) platform=linux ;;
    MINGW* | MSYS* | CYGWIN*) platform=windows ;;
    *)
        echo "build.sh: no preset for $(uname -s); Fyleria builds on Linux and Windows" >&2
        exit 2
        ;;
esac

# cmake --preset reads CMakePresets.json from the current directory.
cd "$root"
cmake --preset "$platform"
cmake --build --preset "$platform-$config" ${build_args[@]+"${build_args[@]}"}
if [ "$command" = test ]; then
    ctest --preset "$platform-$config"
fi
