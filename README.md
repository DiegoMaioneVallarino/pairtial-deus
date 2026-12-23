# Pairtial DeusFX
Build 0010 | 0.0.10-dev | First Procedural Graph

Independent C++20 procedural platform bootstrap. Typed graph editing and demand-driven functional evaluation are available; no graphics yet.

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
Include `deusfx/data.hpp`. UUIDs support canonical text round trips; strong IDs distinguish node, port, type and asset identities. Value supports ten storage alternatives. TypeRegistry rejects duplicate names and IDs. Limited DFXG1 graph persistence is available.

## Serialization
Include `deusfx/serialization.hpp`. DFX1 records support all ten Value alternatives, UUIDs and double buffers. Atomic replacement is separate from encoding. Full project schema and crash durability are not implemented.

## Transactions
Include `deusfx/transaction.hpp`. Commit a batch of key/value edits atomically, undo or redo it, and inspect the last touched keys. A missing optional value deletes a key. History is bounded by entry count; state snapshots are in memory only. Single-threaded use; validators must not mutate the engine. Graph integration remains pending.

## Node registry
Include `deusfx/node_registry.hpp`. Four built-in descriptors with stable operator and port IDs, explicit versions, typed ports and parameter defaults. Contracts are metadata only; execution is provided separately by the evaluator.

## Graph evaluation
Include `deusfx/evaluator.hpp`. Call `evaluate(graph, node_id, output_port_id)` to execute the required ancestors and return a typed value and node count. Four built-in implementations are registered by operator ID and version. Custom callbacks must honor pure deterministic functional contracts. No cross-process cache, parallel execution or cross-platform floating-point reproducibility guarantee yet.

## Incremental evaluation
Use `EvaluationSession::run` for session-local canonical-value caching, LRU eviction, execution counts and cooperative cancellation. Serial only; budget is encoded payload bytes, not total heap usage.

## Procedural CLI

`deusfx-cli demo demo.dfxg` creates a sample graph. `deusfx-cli inspect demo.dfxg` lists node UUIDs and edge count. `deusfx-cli run demo.dfxg` cooks twice; optionally append the first node UUID, `value 7` to cook again with an in-memory override. DFXG1 is a provisional built-in-only graph format, not a full project schema.

### Build 0011
Point geometry container (`deusfx/geometry.hpp`): stable IDs, finite positions, typed point attributes, defaults, removal and bounds. Standalone CPU reference model; topology and graph integration pending.

### Build 0012
Geometry now supports polygon primitives with stable primitive and corner IDs, derived undirected edges and directed incidence, adjacency queries and structural validation. Referenced points cannot be removed until their polygons are removed. Nonmanifold topology is representable; geometric validity is not guaranteed.

### Build 0013

Reference box, grid and UV sphere generators in `deusfx/primitives.hpp`. Linux 67/67 tests in Debug, Release and Clang ASan/UBSan.

Build 0014: `deusfx/geometry_ops.hpp` provides position-only affine transforms, translation, axis-angle rotation and pivot scaling. Linux 73/73 tests in each of three configurations.

Build 0015 adds point attribute schema edits, validated column replacement, non-destructive fill and real mapping, real statistics and UUID-based transfer. See `deusfx/attribute_ops.hpp` and the build roadmap.
