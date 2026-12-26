#!/usr/bin/env bash
# gates.sh — run the checks a change must pass, on Linux.
#
#   ./gates.sh                  # every gate, one after another
#   ./gates.sh tidy asan        # some of them: coverage, tidy and asan
#   ./gates.sh --jobs 4 tidy    # at most 4 at once (or FYLERIA_JOBS=4)
#
# The gates: coverage builds the linux-coverage preset, runs the tests instrumented and runs
# TestRex over them, which holds the tests to its rules, checks clang-format and fails below the
# coverage floor; tidy runs clang-tidy over the tests and the modernised modules; asan runs the
# tests on the linux-asan preset. They run in turn and stop at the first that fails or at
# Ctrl+C. TestRex runs from Build/venv, made from requirements-dev.txt when it changes.
#
# Compiles and tests run at most half the cores at once, and clang-tidy, the hungriest, at most
# 6, unless told otherwise; all at low priority, so the machine keeps its memory and stays
# usable. Fewer jobs take longer.

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
jobs="${FYLERIA_JOBS:-}"
gates=()
all_gates=(coverage tidy asan)

# The share of the engine's lines, functions and branch arms the tests must reach. It only
# rises, as each module is brought up to the standard.
# legacy: below 100 until every module is at the standard
coverage_floor=32.1

while [ "$#" -gt 0 ]; do
    case "$1" in
        --jobs)
            jobs="${2:-}"
            shift
            ;;
        coverage | tidy | asan) gates+=("$1") ;;
        -h | --help)
            sed -n '2,/^[^#]/{/^#/p}' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *)
            echo "gates.sh: unknown argument '$1' (coverage, tidy, asan, or --jobs N)" >&2
            exit 2
            ;;
    esac
    shift
done

if [ "$(uname -s)" != Linux ]; then
    echo "gates.sh: the gates run on Linux, where the coverage and sanitizer presets are" >&2
    exit 2
fi

# Each clang-tidy takes a gigabyte or two, so unless the jobs are given, tidy runs at most 6
tidy_jobs="$jobs"
if [ -z "$jobs" ]; then
    jobs=$((($(nproc) + 1) / 2))
    tidy_jobs=$((jobs < 6 ? jobs : 6))
elif ! [[ "$jobs" =~ ^[1-9][0-9]*$ ]]; then
    echo "gates.sh: --jobs takes a number of jobs, not '$jobs'" >&2
    exit 2
fi
# The builds, and ctest inside the coverage target, take CMAKE_BUILD_PARALLEL_LEVEL; the tidy
# target takes FYLERIA_TIDY_JOBS
export CMAKE_BUILD_PARALLEL_LEVEL="$jobs" FYLERIA_TIDY_JOBS="$tidy_jobs"
if [ "${#gates[@]}" -eq 0 ]; then
    gates=("${all_gates[@]}")
fi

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
    nice -n 10 cmake --preset linux-coverage >/dev/null
    nice -n 10 cmake --build --preset linux-coverage
    nice -n 10 cmake --build --preset linux-coverage --target coverage
    local venv
    venv="$(testrex_venv)"
    nice -n 10 "$venv/bin/pytest" -p no:cacheprovider \
        --cpp-cov-lcov Build/linux-coverage/coverage/coverage.lcov --cpp-cov-source Project/Fyleria \
        --cpp-cov-branch --cpp-cov-exclude 'Project/Fyleria/Main/*' --cpp-cov-fail-under "$coverage_floor"
}

gate_tidy() {
    nice -n 10 cmake --preset linux >/dev/null
    nice -n 10 cmake --build --preset linux-debug
    nice -n 10 cmake --build --preset linux-debug --target tidy
}

gate_asan() {
    nice -n 10 cmake --preset linux-asan >/dev/null
    nice -n 10 cmake --build --preset linux-asan
    nice -n 10 ctest --preset linux-asan -j "$jobs"
}

# cmake --preset reads CMakePresets.json from the current directory.
cd "$root"
# A Ctrl+C reaches the gate's own processes too; once they stop, nothing more runs.
trap 'echo "gates.sh: interrupted" >&2; exit 130' INT TERM
for gate in "${gates[@]}"; do
    echo "== gates.sh: $gate" >&2
    "gate_$gate"
done
echo "== gates.sh: passed: ${gates[*]} ($jobs jobs, tidy $tidy_jobs)" >&2
