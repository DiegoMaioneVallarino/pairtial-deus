# Build Roadmap — Pairtial DeusFX

> Revision 0.1 | 2026-12-09 | Baseline: Build 0002 | Proposed normative baseline; changes via ADR and review.

## Actual baseline
Build 0001: bootstrap, CLI, errors/logging; prior report 5/5 Debug and Release. Build 0002: UUID, strong IDs, ten Value types, registry; reverified Linux Debug 9/9 on 2026-12-09. Windows, remote CI and sanitizers remain unverified. No license approval recorded. These are component builds, not completed M0/M1 milestones.

## Immediate build queue
| Build | Scope | Dependencies | Exit gate | Status |
|---|---|---|---|---|
| 0001 | Bootstrap | none | CLI and core tests | historical verified |
| 0002 | Data model | 0001 | UUID, IDs, values, registry tests | Linux Debug verified |
| 0003 | Memory/buffers | 0002 | SPEC-004; lifetime, bounds, alignment, overflow, AoS/SoA, accounting, benchmark | Linux verified; review pending |
| 0004 | Serialization | 0003 | SPEC-005; versioned round-trip, malformed files, atomic save | partial (Linux verified) |
| 0005 | Transactions | 0004 | SPEC-006; atomic rollback and undo/redo | partial (Linux verified; graph integration pending) |
| 0006 | Node registry | 0002 | typed descriptors, stable IDs, duplicate rejection | Linux verified; independent review pending |
| 0007 | Graph engine | 0005,0006 | SPEC-007; typed connections, cycle rejection | Linux verified; transaction integration partial |
| 0008 | Evaluator | 0007 | SPEC-008; deterministic DAG evaluation, diagnostics | Linux verified; cache and cancellation pending |
| 0009 | Cache/scheduler | 0008 | SPEC-009; incremental invalidation, cancellation, bounded cache | Linux verified; serial session, parallel scheduler and hash keys pending |
| 0010 | First procedural graph | 0009 | CLI computes (5+3)*2=16; edit input, verify selective recook and persistence | Linux verified; limited built-in graph format |
| 0011 | Geometry data model | 0002,0010 | Point IDs, typed attributes, bounds, validation | Linux verified; topology and graph integration pending |

| 0012 | Geometry topology | 0011 | Polygon identities, corners, edge incidence, cube and invalid references | Linux verified; geometric validity and graph integration pending |

## Milestones (engineering sequence, not calendar promises)
| Phase | Target | Work packages | Exit gate |
|---|---|---|---|
| M0 | 0.0.1 | repo, CMake, CI, docs, license, lint, tests, sanitizer | clean supported builds and approved governance |
| M1 | 0.0.2+ | identity, values, memory, units, precision, serialization, transactions, recovery | core independent, round-trip and rollback |
| M2 | 0.0.3+ | registry, graph, evaluator, cache, scheduler, subgraphs, domain contracts | CLI graph and selective recook |
| M3 | 0.0.4 | geometry, attributes, primitives, topology, scatter, instancing, curves, SDF, I/O | geometry generator export |
| M4 | 0.0.5 | GPU abstraction, Vulkan, camera, picking, gizmos, profiling | actual graph geometry visible |
| M5 | 0.1 alpha | Qt shell, graph editor, inspector, viewport, spreadsheet, timeline, accessibility | alpha scenario SPEC-011/012 |
| M6 | 0.2 | PXL parser, IR, CPU kernels, SIMD, Python, operator SDK | reference/compiler equivalence |
| M7 | 0.3 | USD, Alembic, glTF, MaterialX, OCIO, animation, tasks, assets, migration | interchange fixtures |
| M8 | 0.4 | stateful runtime, particles, RBD, fracture, cloth, hair, Pyro, FLIP, MPM | solver-specific validation |
| M9 | 0.5 | Hydra/backend, PBR, AOV, image graph, baking, EXR | render/composite reference scene |
| M10 | 0.6 | AI graph patches, local inference, datasets, inverse design, optimization, autodiff | approved reversible graph optimization |
| M11 | 0.7 | content cache, regions, streaming, LOD, workers, semantic merge, collaboration | interrupted distributed job resumes |
| M12 | 0.8 experimental | Atlas, Forge, CAE/CAM, BioGenesis, Cortex, robotics, Reality, Chronos, audio/data | per-domain demo and validation |
| M13 | 0.9 | C ABI, SDK, packages, sandbox, Blender/Godot/Unreal/Unity, WASM/WebGPU | external plugin and embedded example |
| M14 | RC | security/license audits, fuzz, performance, regression, accessibility, packaging | no critical open defects; documented matrix |
| M15 | 1.0 | stable contracts, migration, release, support, LTS and community roadmap | approved reproducible release |

Milestones may overlap; SDK contracts and security start early. Advanced engines remain in scope but do not block stable core if labeled experimental. Poster M0–M6 is a strategic summary, not the engineering numbering. No team capacity or dates have been approved.

## Build protocol for agents
1. Read all five master documents, latest accepted ADRs and prior build evidence. Inspect repository; never assume a planned feature exists.
2. Create build manifest: ID, parent commit/archive SHA256, feature/spec IDs, allowed paths, dependencies, acceptance tests, platform and risks. Planner approves scope.
3. Implement minimal coherent change; preserve previous tests and APIs or document migration. Record changed files and decisions.
4. Independent verifier uses clean checkout and runs `cmake --preset debug`, `cmake --build --preset debug`, `ctest --preset debug --output-on-failure`; repeat release. Run sanitizer preset if supported, otherwise record unavailable. Capture compiler, OS, commands, exit codes and raw logs. Add negative tests and benchmarks as appropriate.
5. Reviewer checks diff, architecture/style, license/security, coverage and regression. Failure blocks acceptance; fix and rerun. No self-approval or invented evidence.
6. Maintainer accepts, updates registry statuses and roadmap, records artifact hash and changelog. Preserve failed attempts and deviations; do not overwrite historical evidence. Package source separately from binaries.

## Evidence template (one file per build under docs/builds/)
```yaml
build: '0003'
parent_sha256: null
commit: null
status: planned
feature_ids: [DFX-F-0716, DFX-F-0717]
spec_ids: [SPEC-004]
platforms: []
commands: []
results: []
artifacts: []
known_failures: []
deviations: []
reviewer: null
approval: null
```
Status vocabulary: planned, in-progress, implemented-unverified, partial, verified-platform, blocked, superseded, accepted. Evidence must identify exact platform; accepted requires agreed gate and reviewer. A passing suite is not proof of complete feature parity.

## Git delivery rule (Build 0003 onward)
Every build ships a real commit, parent ID, commit message and Git bundle or equivalent history-preserving artifact. External delivery metadata binds the commit to archive hashes; do not embed a commit's own hash in its tracked content. Never push or rewrite remote history without authorization. Imported baselines must be identified as such.

### Build 0009 verification

Linux Debug, Release and Clang ASan/UBSan: 45/45 each. Initial eviction test failed in all three because 100 bytes fit three entries; corrected fixture to 75 bytes. Cold 6 executions; warm 6 hits; edit 4 executions and 2 hits; undo 6 hits. Canonical full keys include node identity, operator identity/version, input values, parameters and output schema; session owns registry snapshot. LRU budget counts encoded payload only, not heap overhead. Cancellation is cooperative between operators. Serial topological scheduling only; no hash/Merkle keys, environment fingerprint, parallel scheduler, or independent review. SPEC-009 partial. Windows/macOS and remote CI pending.

### Build 0010 verification

Linux Debug, Release and Clang ASan/UBSan: 50/50 each. Initial Clang compilation rejected implicit initialization of explicit Graph constructor; fixed and reran all configurations. DFXG1 stores built-in operator versions, node UUIDs, parameters, edges and target; load validates graph and preserves IDs. CLI demo, inspect and run exercise disk round-trip and cold/warm/edited evaluation (16/16/20; 6/0/4 executions). Limits: 1024 nodes, 4096 edges, 64 MiB input; real-valued CLI overrides are session-only; loaded graph has history disabled. No migrations, custom operators, full project assets, parallel scheduler or independent review. Windows/macOS, remote CI, license and maintainer acceptance pending. Initial ten-build queue verified locally; milestones not formally accepted.

### Proposed next build

0012: geometry topology (M3), polygon connectivity and validation; retain outstanding M0-M2 gates.

### Build 0011 verification

Linux Debug, Release and Clang ASan/UBSan: 56/56 each. Geometry supports stable point UUIDs, finite double positions, typed Value columns, defaults, removal alignment, bounds and copy isolation. P reserved for positions. Linear lookup and full copies on insertion/removal; no aligned storage integration, topology, graph Value integration, persistence, memory budget or independent review. Allocation exceptions may propagate. Windows/macOS, remote CI and maintainer acceptance pending. Existing compiler warnings remain.

### Build 0012 verification

Linux Debug, Release and Clang ASan/UBSan: 62/62 each. Initial build interrupted by execution timeout; resumed successfully. Polygon corner IDs, primitive IDs, derived undirected edges with directed uses, adjacency, referenced point removal rejection, copy isolation and nonmanifold incidence tested. Cube: 8 points, 6 quads, 12 edges, two uses per edge. Structural validation only; no geometric degeneracy, self-intersection, winding or manifold enforcement. Edge lookup is quadratic in corner count in worst case; no persistent edge IDs, corner attributes, topology correspondence, graph integration or independent review. Windows/macOS, CI, license and maintainer approval pending.

### Proposed next build

0013: primitive generators (M3), box, grid and sphere with validated parameters and topology. Linux verified.

### Build 0013 verification

Linux Debug, Release and Clang ASan/UBSan: 67/67 each. Initial compilation timed out; resumed. CLI version expectation was stale; corrected and reran all suites. Box, XZ grid and UV sphere with outward winding, shared poles, validated dimensions and resolution. Grid max 63 cells per axis; sphere max 64 segments/rings; dimensions 1e-100 to 1e100. Random IDs, no UV attributes, no graph integration, quadratic construction inherited. Independent review, Windows/macOS, remote CI, license and maintainer approval pending.

### Proposed next build

0014: geometry operators, affine transforms and validation.

### Build 0014 verification

Linux Debug, Release and Clang ASan/UBSan: 73/73 each. Initial builds interrupted by timeout, resumed successfully. Position-only affine transforms, translation, axis-angle rotation, pivot scaling, identity and attribute preservation. Row-major matrices, column vectors, radians. Negative and zero scales allowed; winding and directional attributes unchanged. Reject nonfinite results and projective matrices. Copy-based implementation with linear point lookup; no graph integration, independent review, Windows/macOS or remote CI. DFX-F-0049 partial.

### Proposed next build

0015: geometry attribute operations.

### Build 0015 verification

Linux Debug, Release and Clang ASan/UBSan: 79/79 each. Initial compilation interrupted by timeout; resumed successfully. Point attribute removal, rename, validated column replacement, non-destructive fill, affine real mapping, finite real statistics and UUID-matched transfer. Defaults unchanged by fill/map; transfer creates missing column with source default, preserves existing target default. No spatial transfer, vertex/primitive domains, graph integration or independent review. Allocation exceptions may propagate. Windows/macOS, remote CI and maintainer acceptance pending. DFX-F-0070 partial.

### Proposed next build

0016: geometry graph integration; immutable geometry values and executable geometry operators, with explicit cache and persistence semantics.
