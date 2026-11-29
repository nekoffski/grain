# Grain

Raw images rendering pipeline.

## Build

Supported platforms: macOS and Linux. Prerequisites:

- Python 3 and Make
- CMake 3.23 or newer
- Conan 2
- GCC 14+, Clang 18+, or Apple Clang 17+

```sh
git submodule update --init --recursive
make bootstrap
make build
./build/Release/src/cli/grain
```

`make bootstrap` selects the compiler and saves a local Conan profile in
`.grain/bootstrap.profile`. Set `CC` and `CXX` to select another compiler.
`make build-debug` builds Debug binaries in `build/Debug`.

## Layout

- `src/lib`: the `grain` static library, with foundational type and logging
  aliases in `base/Base.hh`. `base/Error.hh` provides Grain's error codes and
  category, plus `Error` and `Result<T>` aliases shared with kcore.
- `src/cli`: the `grain-cli` target, producing the `grain` executable.
- `external/kcore`: the [kcore](https://github.com/nekoffski/kcore) Git submodule,
  linked through `kcore::kcore` at the same pinned revision used by Anchor.

Run `make fmt` to format project C++ sources, `make fmt-check` to check them,
and `make clean` to remove build files and the local bootstrap profile.

## VS Code

Install the recommended Microsoft C/C++ extension. Run the `Bootstrap` task once,
then use the default build task (`Cmd+Shift+B` on macOS, `Ctrl+Shift+B` on Linux)
to build Debug. IntelliSense reads `build/Debug/compile_commands.json` generated
by that build. C++ files use `.clang-format` when formatting on save.
