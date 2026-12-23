# Pairtial DeusFX
Build 0004 | 0.0.4-dev | Serialization Engine

Independent C++20 procedural platform bootstrap. No graphics or graph runtime yet.

## Build
Install CMake 3.25+, Ninja and a C++20 compiler with syncstream support. On Windows use a Visual Studio Developer PowerShell with MSVC.

```sh
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```
Linux: `./out/debug/apps/deusfx-cli/deusfx-cli --version`
Windows: `.\out\debug\apps\deusfx-cli\deusfx-cli.exe --version`
Use `--help` or `--self-test` for other commands. Repeat with `release` for optimized builds.

No external C++ dependencies in this build. Catch2, spdlog and vcpkg integration deferred until approved. CI configuration is provided but hosted CI has not run. License approval pending; do not publish as open source until approved.

## Data model
Include `deusfx/data.hpp`. UUIDs support canonical text round trips; strong IDs distinguish node, port, type and asset identities. Value supports ten storage alternatives. TypeRegistry rejects duplicate names and IDs. No persistent project format yet.

## Serialization
Include `deusfx/serialization.hpp`. DFX1 records support all ten Value alternatives, UUIDs and double buffers. Atomic replacement is separate from encoding. Full project schema and crash durability are not implemented.
