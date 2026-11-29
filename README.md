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
  aliases in `core/Core.hh` and a stub `core/Core.cpp`.
- `src/cli`: the `grain-cli` target, producing the `grain` executable.
- `external/kcore`: the [kcore](https://github.com/nekoffski/kcore) Git submodule,
  linked through `kcore::kcore` at the same pinned revision used by Anchor.

Run `make fmt` to format project C++ sources, `make fmt-check` to check them,
and `make clean` to remove build files and the local bootstrap profile.
