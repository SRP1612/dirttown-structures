# Milestones (draft, 2026-12-14)

Prototype first, refine later. In the prototype everything is placed instantly to test logic and behaviour; physical
models, collisions, pouring and machines come in the refinement phase. One bullet per milestone, to be tweaked by
hand; each gets its own plan before work starts. Background: `PLAN.md`, `research/README.md`.

## Phase 1: prototype (piecemeal, placed instantly)

- **P0 Skeleton in game:** the DLL loads, logs and shows its status window (builds already).
- **P1 Link to Survey and Design:** read an SD design (alignments, stations, grade, bank) into this mod.
- **P2 First ghost:** one wireframe box in the world at a fixed point, then at the player.
- **P3 Ghost on the design:** a ghost element placed at a station and offset of an SD alignment.
- **P4 Static-ish placement:** turn a ghost into a plain solid block instantly and check it stays put.
- **P5 Footings:** a spread footing as a ghost and an instant block, with a quick stake-out of its corners.
- **P6 Foundations:** a few pre-configured foundation layouts (strip, slab, pad grid) for future walls and buildings.
- **P7 Retaining wall:** a wall along a design line with a top height, ghost and instant.
- **P8 Box culvert:** a box under a road between two points with inlet and outlet inverts, ghost and instant.
- **P9 Pipe culvert:** the same with a round pipe (check the game's creek pipes first).
- **P10 Bridge:** abutments, piers and a deck along an alignment, ghost and instant.
- **P11 CIP or precast:** each element can be marked cast-in-place or precast (precast splits it into pieces).
- **P12 Cement liquid test:** can we add our own liquid or ground material with properties (flows, then sets)?

## Phase 2: refinement (after the logic is proven)

- **R1 Models:** real meshes for each element instead of plain blocks.
- **R2 Collisions and physics:** elements you can drive on that don't creep or jitter.
- **R3 Pour and cure:** CIP elements filled with the cement liquid, hardening over time.
- **R4 Precast setting:** precast pieces lifted and set by cranes.
- **R5 Multiplayer:** guests see and use placed structures.

## Related mods (may be separate, work together)

- **Vehicle package:** mixer, pump, flatbed, crane; reuse other mods' vehicles first.
- **Road water and cross slope:** make the game's water flow follow crowns and superelevation on two-lane roads.

## Ecosystem (plan, later)

- **Hub repo:** a small `dirttown-civil` repo for a civil/structural package set: index of the mods, shared
  conventions (coordinates, file formats, data folders), cross-mod roadmap; mods stay separate and talk through files.
- **Shared code later:** move SD's alignment headers into a header-only core in the hub once two or three mods use them.
- **Repo cleanup later:** each mod's repo keeps to its own features and only mentions its links to the others once
  those links exist.
