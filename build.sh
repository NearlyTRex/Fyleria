#!/usr/bin/env bash
# build.sh — configure and build Fyleria from its CMake presets, run its tests, and run the
# gates a change must pass.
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
#   ./build.sh gates               # every gate, one after another (Linux)
#   ./build.sh gates tidy asan     # some of them: coverage, tidy and asan
#
# The gates: coverage builds the linux-coverage preset, runs the tests instrumented and
# runs TestRex over them, which holds the tests to its rules, checks clang-format and fails
# below the coverage floor; tidy runs clang-tidy over the tests and the modernised modules;
# asan runs the tests on the linux-asan preset. They run in turn and stop at the first that
# fails. TestRex runs from Build/venv, made from requirements-dev.txt when it changes.
#
# Every run configures from the preset first: a build's own reconfigure reuses the cache, so
# a preset change, such as a new compiler, would never reach it.

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
config="${FYLERIA_CONFIG:-debug}"
jobs="${FYLERIA_JOBS:-}"
command=build
build_args=()
gates=()
all_gates=(coverage tidy asan)

# The share of the engine's lines, functions and branch arms the tests must reach. It only
# rises, as each module is brought up to the standard, until it is 100.
coverage_floor=32.1

while [ "$#" -gt 0 ]; do
    case "$1" in
        --debug) config=debug ;;
        --release) config=release ;;
        --jobs)
            jobs="${2:-}"
            shift
            ;;
        build | test | gates) command="$1" ;;
        coverage | tidy | asan)
            if [ "$command" != gates ]; then
                echo "build.sh: '$1' is a gate; run it as ./build.sh gates $1" >&2
                exit 2
            fi
            gates+=("$1")
            ;;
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
            echo "build.sh: unknown argument '$1' (build, test, gates [coverage tidy asan], --debug, --release, --jobs N, or -- and cmake --build's own)" >&2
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

# The virtualenv TestRex runs from, remade when requirements-dev.txt changes
testrex_venv() {
    local venv="$root/Build/venv"
    if [ ! -x "$venv/bin/pytest" ] || [ "$root/requirements-dev.txt" -nt "$venv/.installed" ]; then
        rm -rf "$venv"
        python3 -m venv "$venv"
        "$venv/bin/pip" install --quiet --require-hashes -r "$root/requirements-dev.txt"
        touch "$venv/.installed"
    fi
    echo "$venv"
}

gate_coverage() {
    cmake --preset linux-coverage
    cmake --build --preset linux-coverage
    cmake --build --preset linux-coverage --target coverage
    local venv
    venv="$(testrex_venv)"
    "$venv/bin/pytest" -p no:cacheprovider \
        --cpp-cov-lcov Build/linux-coverage/coverage/coverage.lcov --cpp-cov-source Project/Fyleria \
        --cpp-cov-branch --cpp-cov-exclude 'Project/Fyleria/Main/*' --cpp-cov-fail-under "$coverage_floor"
}

gate_tidy() {
    cmake --preset linux
    cmake --build --preset linux-debug
    cmake --build --preset linux-debug --target tidy
}

gate_asan() {
    cmake --preset linux-asan
    cmake --build --preset linux-asan
    ctest --preset linux-asan
}

# cmake --preset reads CMakePresets.json from the current directory.
cd "$root"
if [ "$command" = gates ]; then
    if [ "$platform" != linux ]; then
        echo "build.sh: the gates run on Linux, where the coverage and sanitizer presets are" >&2
        exit 2
    fi
    if [ "${#gates[@]}" -eq 0 ]; then
        gates=("${all_gates[@]}")
    fi
    for gate in "${gates[@]}"; do
        echo "build.sh: gate $gate" >&2
        "gate_$gate"
    done
    echo "build.sh: every gate passed" >&2
    exit 0
fi
cmake --preset "$platform"
cmake --build --preset "$platform-$config" ${build_args[@]+"${build_args[@]}"}
if [ "$command" = test ]; then
    ctest --preset "$platform-$config"
fi
