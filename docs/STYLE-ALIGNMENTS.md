# Style Alignments — Pairtial DeusFX

> Revision 0.1 | 2026-12-09 | Baseline: Build 0002 | Proposed normative baseline; changes via ADR and review.

## Visual direction
Reference A: editor mockup (`references/editor.webp`). Reference B: technical poster (`references/roadmap.webp`). Dark industrial Dorfic-inspired interface, restrained orange, white and black, dense professional panels, geometric icons. The poster specifies #FF8A00; earlier conversation proposed #FF6500. Use #FF8A00 as provisional primary and #FF6500 as active accent; ratify via visual review. The two images show different logos: retain the original X-shaped symbol inside a circle from the poster as provisional brand; do not treat the editor's P-like mark as approved.

| Token | Value | Use |
|---|---|---|
| primary | #FF8A00 | selection, primary action |
| active | #FF6500 | active node, playback |
| background | #0B0B0B | canvas |
| surface | #161616 | panels |
| raised | #222222 | controls |
| border | #383838 | separators |
| text | #FFFFFF | primary text |
| muted | #B8B8B8 | secondary text |
| success | #72C472 | status with icon/text |
| warning | #FFC15A | warning with icon/text |
| error | #FF7777 | error with icon/text |

Typography: Inter preferred, IBM Plex Sans fallback, system sans fallback; monospace for code and numeric diagnostics. Proposed 4 px spacing grid, 12–14 px dense UI text, 16 px panel headings, 6–10 px radii. Scale with OS settings; no fixed pixel layouts. Test contrast (WCAG AA target), focus and color-independent states. No orange text on orange background; use dark text on primary buttons.

## Workspace contract
Top: brand, File/Edit/Create/View/Tools, workspace tabs Procedural/Modeling/Simulation/Materials/Animation/Render, settings and help. Left: searchable Scene Explorer and Assets. Center upper: viewport and render preview, camera/shading controls, transform toolbar, axis indicator, measured geometry/cook statistics. Center lower: Node Graph, Spreadsheet, Performance; breadcrumbs, search, zoom, minimap and bookmarks. Right: Properties with Parameters/Attributes, collapsible sections, typed sliders and numeric inputs. Bottom: timeline, playback, range and frame entry. Panels dockable/resizable; persist layout. Unimplemented workspaces disabled and labeled, never simulate successful computation.

## Interaction
Node cards show name, operator, actual cook time, typed ports and status; selected outline orange, errors explicit. Drag connections with type validation; keyboard alternative; undoable parameter edits grouped per gesture. Viewport and graph selection synchronize via stable IDs. Long operations show progress and cancel where supported. Empty, loading, error and unavailable states mandatory. Reference torus is aspirational artwork, not a guaranteed output of the illustrated graph.

## Engineering style
C++20, namespace deusfx, PascalCase types, snake_case functions/variables, explicit ownership, RAII, no raw owning pointers. Existing public names remain compatible or migrate explicitly. clang-format and clang-tidy configurations are authoritative until revised. Python follows PEP 8; docs and code identifiers English, UI strings translatable. Avoid unrelated formatting changes. Document public APIs, units, errors, thread safety and lifetime. Tests named by behavior. No generated binaries in Git.
