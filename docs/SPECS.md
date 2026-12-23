# Technical Specifications — Pairtial DeusFX

> Revision 0.1 | 2026-12-09 | Baseline: Build 0002 | Proposed normative baseline; changes via ADR and review.

## Product and scope
Open-source, local-first procedural creation platform. First user: technical artist building reusable environment assets. Alpha: editable typed graph, CPU geometry, viewport, project persistence, CLI. Long-term: VFX, rendering, imaging, animation, audio, CAD, CAE, worlds/Atlas, BioGenesis, Cortex, robotics, reconstruction and Chronos. No claim of Houdini file compatibility or scientific certification. Apache-2.0 proposed, not yet approved.

## Requirements and acceptance
| Requirement | Contract | Acceptance |
|---|---|---|
| SPEC-001 | Headless C++20 core; UI optional | CLI builds without Qt/GPU |
| SPEC-002 | Persistent strong IDs; null rejected at entity boundary | UUID round-trip, duplicate and wrong-tag tests |
| SPEC-003 | Typed values and registry | All ten variants round-trip through kind; reject duplicate ID/name; stable built-in IDs before persistence |
| SPEC-004 | Owned typed buffers, checked access, explicit lifetime | Empty/large/overflow/alignment/move/view tests; sanitizer clean |
| SPEC-005 | Versioned readable project schema | Save/load equivalence; reject malformed input; preserve unknown operators; atomic replace |
| SPEC-006 | Transactions | Multi-edit commit/rollback, undo/redo, failed edit leaves graph unchanged |
| SPEC-007 | Typed graph | Reject invalid ports/types/cycles; stable IDs and deterministic topological order |
| SPEC-008 | Evaluation | Demand-driven output; invalidate descendants only; cancellation and structured errors |
| SPEC-009 | Cache | Keys include operator version, canonical parameters, input keys, context and relevant environment; test hit/miss and eviction |
| SPEC-010 | Geometry | Points, corners, primitives, edges and detail attributes; topology invariants; reference mesh tests |
| SPEC-011 | Editor | Create/connect/edit nodes, inspect attributes, save/reopen; keyboard navigation |
| SPEC-012 | Viewport | Display actual graph output; camera, picking, transforms; no fabricated metrics |
| SPEC-013 | PXL/Python | Typed expressions, sandbox boundary, CPU reference equivalence |
| SPEC-014 | Pipeline | USD/glTF/Alembic adapters; report unsupported data; round-trip fixtures |
| SPEC-015 | Simulation | Explicit time/state, checkpoints, solver-specific convergence and conservation tests |
| SPEC-016 | Rendering/imaging | Linear color pipeline, OCIO, AOVs and backend reference images |
| SPEC-017 | AI | Editable validated graph patch; preview, approval, undo; no mandatory cloud |
| SPEC-018 | Scale | Bounded memory, regional evaluation, worker retry and content integrity |
| SPEC-019 | SDK | Versioned C ABI, explicit ownership, cancellation; external sample plugin |
| SPEC-020 | Advanced domains | Independent contracts and reference datasets; experimental label until validated |
| SPEC-021 | Security | Untrusted files bounded and validated; plugin permissions; fuzz tests; no secrets in logs |
| SPEC-022 | Accessibility | Keyboard traversal, visible focus, semantic status, scalable UI; manual and automated checks |
| SPEC-023 | Reproducibility | Record seeds, versions, precision and backend; strict mode only for supported environments |
| SPEC-024 | Release | Source, license audit, reproducible instructions, migration and regression evidence |

## Nonfunctional targets (proposed, not measured)
60 FPS viewport on a defined moderate scene; UI lightweight operations p95 under 16 ms; million-point benchmark; no known critical memory/security defects. Establish hardware, scene, warmup, sample count and baseline before enforcing performance gates. Windows/Linux x64 first; macOS ARM64, Linux ARM64, web and other targets later. No online activation. Local files and explicit opt-in telemetry only.

## Alpha acceptance scenario
Create Grid and Box, scatter seeded points, instance Box, adjust density, inspect attributes, save/reopen, export a supported geometry format. Compare deterministic CPU result, verify invalid input handling, undo parameter change and confirm unrelated branch cache reuse. USD and materials are M7 extensions, not required for early geometry-only alpha.

## Traceability
Every build selects SPEC IDs and DFX-F IDs, records concrete tests and evidence in BUILD-ROADMAP.md. No broad requirement is complete merely because one component exists.
