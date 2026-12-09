# Pairtial DeusFX
Build 0001 | 0.0.1-dev | Foundation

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
"# pairtial-deus" 
