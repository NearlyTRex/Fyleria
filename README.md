# Fyleria

The game engine for an upcoming RPG: a C++ core that runs the game, with its scenes written in
HTML5, CSS and JavaScript and shown in a native web view, WebKitGTK on Linux and WebView2 on
Windows.

## Badges

[![CI](https://github.com/NearlyTRex/Fyleria/actions/workflows/ci.yml/badge.svg)](https://github.com/NearlyTRex/Fyleria/actions/workflows/ci.yml)
[![Security](https://github.com/NearlyTRex/Fyleria/actions/workflows/security.yml/badge.svg)](https://github.com/NearlyTRex/Fyleria/actions/workflows/security.yml)
[![Release](https://github.com/NearlyTRex/Fyleria/actions/workflows/release.yml/badge.svg)](https://github.com/NearlyTRex/Fyleria/actions/workflows/release.yml)
[![Latest release](https://img.shields.io/github/v/release/NearlyTRex/Fyleria?sort=semver)](https://github.com/NearlyTRex/Fyleria/releases/latest)
[![License: BSD 2-Clause](https://img.shields.io/badge/license-BSD%202--Clause-blue)](LICENSE)
[![C++23](https://img.shields.io/badge/C%2B%2B-23-00599C?logo=cplusplus&logoColor=white)](#building)
[![Platforms: Linux and Windows](https://img.shields.io/badge/platforms-Linux%20%7C%20Windows-informational)](#building)
[![Last commit](https://img.shields.io/github/last-commit/NearlyTRex/Fyleria)](https://github.com/NearlyTRex/Fyleria/commits/main)
[![Open issues](https://img.shields.io/github/issues/NearlyTRex/Fyleria)](https://github.com/NearlyTRex/Fyleria/issues)

## License

The engine itself is released here under the BSD 2-Clause License.
All other materials (such as game assets) are proprietary and confidential.
The third party libraries keep their own licenses; copies are in `Licenses`.

## Layout

| Path | What it holds |
|---|---|
| `Project/Fyleria` | The engine: battle, characters, items, scenes, saves, and its unit tests |
| `Project/Libs` | The third party libraries, each a git submodule under `orig` with a small CMake file beside it |
| `Tests` | The unit tests, mirroring the source they test, the support they share, and TestRex's meta suite |
| `Data` | What the programs load at run time: the config, the scenes' HTML, CSS and JavaScript, icons and trees |
| `Bin` | Where the built programs land, next to `Data`, which they look for beside themselves |
| `Build` | CMake's build trees, one per preset |
| `Licenses` | The third party libraries' licenses |

## Building

Fyleria is C++23, and builds with CMake 3.25 or newer, Ninja, and LLVM's clang and libc++ on
Linux or MSVC on Windows. The third party libraries are git submodules, so clone with
`--recurse-submodules`, or fetch them in an existing clone:

```bash
git submodule update --init
```

Each workflow preset configures, builds and runs the unit tests. The programs land in `Bin`,
named for the platform, architecture and configuration (`FyleriaMain_linux_x86_64_release`).

| Preset | Compiler | Build tree |
|---|---|---|
| `linux-debug`, `linux-release` | LLVM 23's clang and libc++ | `Build/linux` |
| `linux-coverage` | The same, instrumented for coverage, with a `coverage` target | `Build/linux-coverage` |
| `linux-asan` | The same, with AddressSanitizer and UndefinedBehaviorSanitizer | `Build/linux-asan` |
| `windows-debug`, `windows-release` | MSVC, from Visual Studio 2022 or newer | `Build/windows` |

### Scripts

`build.sh` and `run.sh` wrap the presets for everyday work, on Linux and from Git Bash on
Windows. Both take Debug unless given `--release`; `./build.sh -h`, `./run.sh --usage` and
`./gates.sh -h` list the rest:

```bash
./build.sh              # configure and build
./build.sh test         # and run the unit tests
./build.sh --release    # the same, Release
./gates.sh              # every check a change must pass (Linux)
./run.sh                # start FyleriaMain; further arguments go to it
./run.sh --test Character --gtest_filter='CharacterManagerTest.*'   # one module's tests
```

Every `build.sh` run configures from the preset first, so a change to the presets, such as a new
compiler, always reaches the build.

### Tests

The unit tests are [GoogleTest](https://github.com/google/googletest), fetched by CMake at a pinned
release. Each test file mirrors the source it tests, so `Project/Fyleria/Character/CharacterManager.cpp`
is tested by `Tests/unit/Project/Fyleria/Character/CharacterManager.test.cpp`, and each engine module's
tests build into a program of their own, `FyleriaTestCharacter`, whose tests ctest runs one by one.
They build with warnings as errors.

`./gates.sh` runs, in turn, and stops at the first that fails:

- **coverage**: the tests on the `linux-coverage` preset, exported as an lcov tracefile, then
  [TestRex](https://github.com/NearlyTRex/TestRex) over them. TestRex holds the tests to its rules,
  checks them and the test support with clang-format, and fails below the coverage floor in
  `gates.sh`, which rises as each module is brought up to the standard. It runs from `Build/venv`,
  made from the hash-locked `requirements-dev.txt`.
- **tidy**: clang-tidy, with the checks in `.clang-tidy`, over the tests and the modules listed in
  `cmake/FyleriaModernised.cmake`.
- **asan**: the tests on the `linux-asan` preset.

`./gates.sh tidy asan` runs only the ones named. They run at low priority, compiles and tests on
at most half the cores and clang-tidy on at most 6, unless `--jobs N` says otherwise. They need LLVM 23's clang-tidy,
clang-format, llvm-profdata and llvm-cov, and `python3-venv`.

### Linux

Needs Ninja, LLVM 23's clang and libc++ (`clang-23` and `libc++-23-dev`, from
[apt.llvm.org](https://apt.llvm.org); JoyBox's `llvm` bootstrap component installs them), and the
GTK, WebKitGTK and libdw development packages. The release is `FYLERIA_LLVM_VERSION` in
`CMakePresets.json`. On Ubuntu:

```bash
sudo apt install cmake ninja-build pkg-config binutils-dev libdw-dev libgtk-3-dev libwebkit2gtk-4.1-dev
```

```bash
cmake --workflow --preset linux-debug
cmake --workflow --preset linux-release
```

### Windows

Needs Visual Studio 2022 or newer with the C++ workload. The presets build with Ninja and
MSVC, as CI does, so run them from a Developer PowerShell or Developer Command Prompt for VS:

```bash
cmake --workflow --preset windows-debug
cmake --workflow --preset windows-release
```

To work in Visual Studio, open the folder and pick a preset; it sets up MSVC itself. A
`Build/windows` left from the older Visual Studio generator has to be deleted first.

## Dependencies

Each library in `Project/Libs` is a submodule pointing at a fork under
[NearlyTRex](https://github.com/NearlyTRex), kept in step with its upstream. Where Fyleria needs a
change of its own, it lives on the fork's `dev` branch, which `.gitmodules` names; the rest follow
their upstream's default branch. Boost is a plain import of each release's source archive
rather than a fork, as upstream's own repository is a tree of submodules. GoogleTest, which only the
tests use, is fetched by CMake at a pinned release and checked against its hash.

A plain `git pull` or `git checkout` leaves the submodules where they were, so after either, bring
them to the commits the branch records:

```bash
git submodule update --init
```

Or have git do it every time, for this clone:

```bash
git config submodule.recurse true
```

## Continuous Integration

The workflows build on [NearlyTRex/Workflows](https://github.com/NearlyTRex/Workflows):

- **CI** lints the shell scripts, Markdown, JSON, YAML and workflows, runs the gates, and builds
  and tests the Debug and Release presets on Linux and Windows, on every push to `main` and every
  pull request. ccache keeps the compiles between
  runs on both, so a build recompiles only what changed. Each build's programs are kept as an
  artifact.
- **Security** scans the history for leaked secrets, audits the workflows with zizmor, runs
  CodeQL over the C++ and the workflows, and reviews the dependencies a pull request changes,
  on every push and pull request and once a week.
- **Release** tags and publishes the version in `VERSION`, with an archive of `Bin` and `Data` for
  each platform and configuration, checksums and build provenance. To release, run **Prepare
  Release** from the Actions tab, then merge the pull request it opens.

## Third Party Libraries

The following libraries are used.

**Library**|**Language**|**License**
:-----:|:-----:|:-----:
[JSMin](https://github.com/NearlyTRex/CJSMin)|C|[MIT](https://opensource.org/license/mit)
[ZLib](https://github.com/NearlyTRex/Zlib)|C|[zlib](https://opensource.org/license/zlib)
[Backward Cpp](https://github.com/NearlyTRex/Backward)|C++|[MIT](https://opensource.org/license/mit)
[Better Enums](https://github.com/NearlyTRex/BetterEnums)|C++|[BSD 2-Clause](https://opensource.org/license/bsd-2-clause)
[Boost](https://github.com/NearlyTRex/Boost)|C++|[Boost](https://opensource.org/license/bsl-1-0)
[Date](https://github.com/NearlyTRex/Date)|C++|[MIT](https://opensource.org/license/mit)
[Fantasy Name Generator](https://github.com/NearlyTRex/FantasyName)|C++|[Unlicense](https://opensource.org/license/unlicense)
[C++ Immutable String](https://github.com/NearlyTRex/ImmutableString)|C++|[MIT](https://opensource.org/license/mit)
[JSON for Modern C++](https://github.com/NearlyTRex/Json)|C++|[MIT](https://opensource.org/license/mit)
[LRU Cache](https://github.com/NearlyTRex/LRUCache)|C++|[MIT](https://opensource.org/license/mit)
[MicroPather](https://github.com/NearlyTRex/MicroPather)|C++|[zlib](https://opensource.org/license/zlib)
[Object Threadsafe](https://github.com/NearlyTRex/ObjectThreadsafe)|C++|[Apache 2.0](https://opensource.org/license/apache-2-0)
[PPK Assert](https://github.com/NearlyTRex/PPKAssert)|C++|[WTFPL](http://www.wtfpl.net/about/)
[SpdLog](https://github.com/NearlyTRex/SpdLog)|C++|[MIT](https://opensource.org/license/mit)
[WebView](https://github.com/NearlyTRex/WebView)|C++|[MIT](https://opensource.org/license/mit)
[WebView2 SDK](https://developer.microsoft.com/microsoft-edge/webview2/) (Windows, headers bundled with WebView)|C++|[BSD 3-Clause](https://opensource.org/license/bsd-3-clause)
[WebKitGTK](https://webkitgtk.org) (Linux, the system's package)|C++|[LGPL](https://opensource.org/license/lgpl-license-html) / [BSD 2-Clause](https://opensource.org/license/bsd-2-clause)
[GoogleTest](https://github.com/google/googletest) (tests only, fetched by CMake)|C++|[BSD 3-Clause](https://opensource.org/license/bsd-3-clause)
[Bootstrap](https://github.com/NearlyTRex/Bootstrap)|JavaScript|[MIT](https://opensource.org/license/mit)
[jQuery](https://github.com/NearlyTRex/jQuery)|JavaScript|[MIT](https://opensource.org/license/mit)
[jQuery Terminal](https://github.com/NearlyTRex/jQueryTerminal)|JavaScript|[MIT](https://opensource.org/license/mit)
[Phaser](https://github.com/NearlyTRex/Phaser)|JavaScript|[MIT](https://opensource.org/license/mit)
