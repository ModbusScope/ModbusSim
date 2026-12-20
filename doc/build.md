# Build

Requirements: Qt 6 (Widgets, Network, Xml, SerialBus), C++20 compiler, CMake, Ninja.

```bash
mkdir -p build && cmake -GNinja -S . -B build
ninja -C build
```

Linux CI build (in the `jgeudens/qt-linux` image): `scripts/build_linux.sh`.
Windows CI build: `scripts\full_build_and_deploy_windows.bat [qt-install-path]`, with `QT_CACHE_HIT=true` to skip the Qt download.

## Code quality

All checks must pass (clang-tidy and clazy also run in CI on pull requests to master):

```bash
./scripts/run_precommit.sh
```

Single checks:

```bash
./scripts/run_clang_format.sh [--check]
./scripts/run_clang_tidy.sh [file]
./scripts/run_clazy.sh [file]
```

`QT_PREFIX` (default `/opt/qt/6.8.3/gcc_64`) and `BUILD_DIR` (default `build`) can be overridden.
