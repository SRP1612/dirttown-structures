# Research plan (2026-12-14)

What is possible, what we need, and the smallest test for each piece. Written on the code-only PC (no game, no
`data.pack`) from the Mod Loader 4.0.1 source, Survey and Design (SD) and the web. Nothing here has run in the game.
Items marked **[GAME PC]** in the notes need the game PC or `dirttown.exe`.

| note | topic |
|---|---|
| [solids_2026-12-14.md](solids_2026-12-14.md) | how a mod puts solid things in the world; structural component models |
| [vehicles_2026-12-14.md](vehicles_2026-12-14.md) | machines: mixer, flatbed, crane, pump; new item vs re-skin |
| [concrete_2026-12-14.md](concrete_2026-12-14.md) | concrete as ground material; delivery; curing |
| [ghost_forms_2026-12-14.md](ghost_forms_2026-12-14.md) | drawing formwork outlines with the game camera; geometry from SD alignments |
| [community_2026-12-14.md](community_2026-12-14.md) | the game's roadmap, existing mods (Bailey Bridges, Paving, Drainage Kit), questions for upstream |
| [cranes_2026-12-14.md](cranes_2026-12-14.md) | cranes, erecting towers, gantries; lifting formwork and precast; the reuse-first policy |

**Redo all of this on the game PC** with the game files (`tools\dt_files.py`), and add what was learned.

**Use existing vehicles first.** If another mod already has a vehicle we need (crane, mixer, pump, flatbed), we
use it and credit it instead of making our own, unless the way it is made does not work well with our system. See
[cranes_2026-12-14.md](cranes_2026-12-14.md#policy-use-existing-vehicles-first).

## What we learned

- **Ghost forms: yes, now.** SD's world overlay (own projection with the game's render camera, ImGui background
  draw list) carries over. There's no depth test, so ghosts show through hills; dashing/dimming by terrain height
  softens that. Copy `dt_game.h`, `align.h`, `bank.h`, `stakeout.h` from SD (MIT, with a source line).
- **Solid structures: as machines.** The loader's C API cannot add meshes or collision. A solid piece is an item in
  the game's own mod format (format 2): a `.mesh` + a `.walk.toml` (collision boxes), spawned and then placed at
  x, y, z, yaw. Bailey Bridges (Nexus) already works this way, but only in single player (`world.move` runs only
  where the machine is simulated). It is still a physics body resting on supports; there is no "static" flag, and
  there may be a 1024 collision-box limit. **Use prefab segments** (deck 5 m, pier, cap, wall panel, culvert
  section); curves are chords (5 m chord on R50 is off by about 0.06 m).
- **Ground edits** (Luau `terrain.fill`, host only, 12 m circles, 0.25 m cells, 4 material layers per cell) are
  solid, saved and shared: good for abutment benches, approach fills, fill behind walls, culvert cover. Not decks.
- **Concrete: probably yes, as a ground material.** The game already has concrete and asphalt ground materials,
  and the Paving mod's Concrete Edition (a data mod over `grains.toml` / `materials.toml`) gives runny concrete
  that levels itself and sets when rolled. Footings, slabs and fills can be poured; hollow spans can't.
- **Culverts: the game already has one.** Creek pipes (10.67 m, 1.6 m bore) connect and carry water. The Concrete
  Drainage Kit sells precast pipes. Check whether mod items can reuse the creek-pipe behaviour before making our own.
- **Vehicles: only as new format-2 items.** The loader dropped adding machines in 3.0; loader overrides only
  replace a stock class for every truck. A format-2 item can have any part on a hinge driven by a Luau `step`
  script, so a spinning mixer drum and a swinging chute are possible. No stock mixer, pump, crane or flatbed;
  cranes exist as mods (TC-41, DTCC-100).
- **Skeleton bug (fixed in this commit):** `structures.cpp` drew with ImGui without the game's context and
  allocator; it now sets them each frame as `sdk/modloader.h:71-86` asks. Still not built.

## Test ladder (simplified versions, easiest first)

Each rung is small enough to build and check on its own. Rungs in the same column don't depend on each other.

| # | ghost forms | solid pieces | concrete | vehicles |
|---|---|---|---|---|
| 0 | skeleton builds, loads, shows the status window | drive a truck onto a stock trailer: do wheels ride on another machine's walk boxes? | Luau: list material ids under the player; fill a patch with rock / concrete; try to dig it | `dt_files.py list machines`; read the game's own mod guide and example truck |
| 1 | one hardcoded 10 x 2 x 4 m wireframe box at a fixed point | a 4 x 1 x 10 m grey box item (format 2), spawned and placed by `kit_cmd.txt place` | a key raises a 2 x 2 m square to a set level with one material; log the cell bytes | a re-coloured stock hook truck called "mixer" (loader override) |
| 2 | box at the player on a key press | the DLL places the box at a station of an SD alignment | re-stamp the square every tick; does a dozer still dig it? | a new format-2 "Concrete mixer" copied from the example truck |
| 3 | straight deck between two clicked points | deck segment on two terrain benches: does it creep on a grade? | pour timer + per-save file + colour change wet to cured | drum modelled into the body |
| 4 | deck along a `.dtdesign` alignment with grade and bank (check: on SD's banked edges) | chain of segments along a curve; count collision boxes | pour only while a truck named "mixer" is parked by the form | drum on a hinge, spun by a Luau `step` script |
| 5 | piers at a spacing, abutments at span ends | multiplayer: does a guest see and drive on a placed piece? | Paving-style concrete grain that sets when rolled | chute; then flatbed with a beam, crane test |

## Research still to do, by priority

1. **[GAME PC] The four rung-0 tests.** They decide the route for everything else. Most important: solid-piece
   rung 0 (machine-on-machine driving) and concrete rung 0 (is there a material a bucket cannot cut?).
2. **[GAME PC] Extract the game files** with `tools\dt_files.py`: `machines/*.toml`, the format-2 example item and
   guide, `grains.toml`, `materials/materials.toml`, a site `props.toml`. Commit only notes, not game data.
3. **[GAME PC] Format-2 item keys** for a seatless, engineless body; whether it jitters or creeps; machines-per-site
   and collision-box limits.
4. **Upstream questions** (community note section 5), only after rung 0, so we ask with evidence: a static/frozen
   spawn or a static collider call, MP-safe `world.move`, `terrain.fill` by material name, host-guest messages.
5. **Prior art to read in game:** Bailey Bridges (placement, MP limit), Concrete Drainage Kit (creek-pipe reuse?),
   Paving Concrete Edition (material keys).
6. **Later:** hooking the dig routine (only if no hard material exists), a depth-tested ghost through `draw_item`
   or the game's grade-line renderer, cantilever / staged construction, precast setting with cranes.

## Suggested route

Ghost forms (column 1, rungs 1-5) can be built now on the code-only PC with SD's code and only need checking in
game. In parallel, run the four rung-0 tests on the game PC. Then: deck/pier/wall pieces as format-2 items on
`terrain.fill` benches, concrete as a ground material for footings and fills, and a mixer truck last.
