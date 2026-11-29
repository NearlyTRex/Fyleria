#!/usr/bin/env bash
# run.sh — start a Fyleria program that build.sh built.
#
# Runs Bin/FyleriaMain_<platform>_<arch>_<config> from the repo root, where Data is, with any
# arguments passed on. Debug is the default, as for build.sh; --release (or
# FYLERIA_CONFIG=release) runs the Release build. --test MODULE runs that module's test
# program instead, so GoogleTest's own arguments can be given; build.sh test runs them all
# through ctest.
#
#   ./run.sh                      # FyleriaMain, Debug
#   ./run.sh --release            # FyleriaMain, Release
#   ./run.sh --help               # arguments go to the program: its own help
#   ./run.sh --test Character     # FyleriaTestCharacter, Debug
#   ./run.sh --test Character --gtest_filter='CharacterManagerTest.*'

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
config="${FYLERIA_CONFIG:-debug}"
program=FyleriaMain

# run.sh's own options come first; the first argument that isn't one goes to the program.
while [ "$#" -gt 0 ]; do
    case "$1" in
        --debug) config=debug ;;
        --release) config=release ;;
        --test)
            if [ -z "${2:-}" ]; then
                echo "run.sh: --test takes a module, as in --test Character" >&2
                exit 2
            fi
            program="FyleriaTest$2"
            shift
            ;;
        --usage)
            sed -n '2,/^[^#]/{/^#/p}' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *) break ;;
    esac
    shift
done

case "$config" in
    debug | release) ;;
    *)
        echo "run.sh: FYLERIA_CONFIG is debug or release, not '$config'" >&2
        exit 2
        ;;
esac

# Named as cmake/FyleriaOutput.cmake names them.
suffix=""
case "$(uname -s)" in
    Linux) platform=linux ;;
    MINGW* | MSYS* | CYGWIN*)
        platform=windows
        suffix=.exe
        ;;
    *)
        echo "run.sh: no build for $(uname -s); Fyleria builds on Linux and Windows" >&2
        exit 2
        ;;
esac
arch="$(uname -m)"
if [ "$arch" = amd64 ]; then
    arch=x86_64
fi

exe="$root/Bin/${program}_${platform}_${arch}_${config}${suffix}"
if [ ! -x "$exe" ]; then
    echo "run.sh: no program at $exe" >&2
    hint=./build.sh
    if [ "$config" = release ]; then
        hint="$hint --release"
    fi
    echo "        build it first: $hint" >&2
    exit 127
fi
cd "$root"
exec "$exe" "$@"
