# Architecture Alignments — Pairtial DeusFX

> Revision 0.1 | 2026-12-09 | Baseline: Build 0002 | Proposed normative baseline; changes via ADR and review.

## Dependency direction
apps/editor/CLI/SDK → public graph/domain APIs → core/runtime → standard library and isolated adapters. Core never imports UI, GPU or AI. Monorepo initially; CMake targets enforce boundaries. C++20, CMake/Ninja baseline; Qt6/Vulkan proposed, Metal/WebGPU future; Python/pybind11, LLVM/MLIR, OpenUSD, OpenVDB, MaterialX, OCIO, Bullet, ONNX and OCCT are candidates subject to prototypes and license review. Rust optional only with ADR. No proprietary source reuse.

## ARC contracts
| ID | Rule |
|---|---|
| ARC-001 | Headless core and explicit module dependencies |
| ARC-002 | Typed versioned operator descriptors, ports and parameters |
| ARC-003 | Stable entity IDs; separate topology identity from array indices |
| ARC-004 | RAII, immutable published outputs, explicit view lifetime and thread safety |
| ARC-005 | Transactional edits; atomic commit and rollback |
| ARC-006 | Versioned schemas, migration and unknown-node preservation |
| ARC-007 | Structured diagnostics with node ID and causal context |
| ARC-008 | Cancellation, progress, memory budgets and bounded parsing |
| ARC-009 | Canonical cache keys distinct from process-local hashes |
| ARC-010 | Determinism tiers: performance, tolerance-based, strict supported environment |
| ARC-011 | Units and dimensional checks; explicit coordinate and precision conventions |
| ARC-012 | Provenance and external dependency fingerprints |
| ARC-013 | Regional evaluation only with declared dependencies/halo; full fallback |
| ARC-014 | Plugin trust boundary; native plugins trusted or isolated process; WASM limited capabilities |
| ARC-015 | AI patches validated, previewed, approved and reversible |
| ARC-016 | Stable C ABI only after ownership/version contracts; no STL across ABI |
| ARC-017 | Local-first, no required cloud, opt-in telemetry |
| ARC-018 | Scientific solvers experimental until independently validated |
| ARC-019 | Tests, benchmarks and license audit accompany changes |
| ARC-020 | ADR for changes to contracts, dependencies, formats or scope |

## Evaluation domains
Functional: pure DAG per context; Stateful: explicit previous state, time step and checkpoints; Stream: bounded sampled data and backpressure; Task: work items, retries and side effects; Composition: ordered layers and opinions; Event: discrete ordered events; Reactive: subscriptions and invalidation; Differentiable: gradients only for declared differentiable operators. Shared type system and IR, not one universal scheduler semantics. Cross-domain bridges explicitly convert time, units, ownership and data types. Cycles rejected except explicit feedback constructs with defined semantics.

## Data and execution
Current Value is std::variant with ten alternatives; TypeRegistry is not thread-safe and built-in stable IDs are not yet established. UUID is identity, not authentication. Build 0003 introduces typed owned buffers, read-only views with explicit lifetime, AoS/SoA and memory accounting; no unsafe dangling views. Geometry uses point/corner/primitive/edge/detail domains; volumes and instances have separate schemas. Matrices require documented layout, handedness and units before transforms. Proposed right-handed Y-up, meters, seconds, radians; adapters convert explicitly. CPU double reference; mixed precision only with tolerance tests.

Graph evaluation: snapshot revision → validate → compute requested dependency closure → iterative topological schedule → evaluate → publish immutable output only if revision still valid. Cache key = canonical operator ID/version + parameter encoding + ordered upstream keys + relevant time/seed/backend/dependency fingerprints. Never hash all geometry on every cook; content digest once at ingestion or mutation when needed. Stateful cache includes checkpoint identity. Side effects never silently replay. Failed or cancelled work cannot publish partial results as valid.

## Agent and change control
Planner assigns IDs and acceptance; implementer edits bounded scope; verifier runs clean builds independently; reviewer checks contracts, evidence and risks; maintainer approves merge. Agents may not approve their own work, invent test results, disable tests to pass, or silently change roadmap. Human approval required for license, public release, breaking contracts and scope changes. ADR includes context, alternatives, decision, consequences, migration and status.
