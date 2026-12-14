# Structures: plan (started 2026-12-14)

Plans, not promises. Moved here from
[dirttown-survey-design#8](https://github.com/SRP1612/dirttown-survey-design/issues/8) ("Bridges along our
alignments!"), with the owner's comments on it.

## Direction

- A separate mod, not part of Survey and Design. It reads Survey and Design's designs instead of sharing code with it.
- Cast in place before precast: ghost forms first, then an automatic build, then (maybe) concrete you pour and that
  hardens.
- Use other mods' vehicles (cranes, mixers, flatbeds) when they exist, with credit; make our own only when theirs
  don't work well with this mod (`dev/research/cranes_2026-12-14.md`).
- Structures follow the design: a bridge deck takes the road's line, grade and bank from the alignment.

## Where the design comes from

Survey and Design already writes everything a bridge needs to know, so this mod can read it with no link to that DLL:

- `Ctrl+E` exports: `.dtdesign` (v3: `radius`, `bank` columns), `.sticks.csv`, LandXML feature lines.
- Per save: `<save>_curve_radii.txt`, `<save>_curve_bank.txt`, since SD 0.8.1 in
  `<game>\mod_configs\survey_design\site_data\<site>\`. They are keyed by live stick ids, so read the `.dtdesign`.
- Alignment maths (PIs, circular curves PC to PT, banks and runoff) is in its `mod/src/align.h`, `bank.h` and
  `proj.h` (MIT). Copy what is needed, with a note of where it came from, rather than linking the two mods.

Coordinates as Survey and Design: easting = x + E0, northing = -z + N0, elevation = y.

## Roadmap, easiest first

The working list is now `MILESTONES.md` (one bullet per milestone); this roadmap is kept as background.

1. **Skeleton** (done, untested): loads, logs, a key toggles a status window.
2. **Read a design:** load a Survey and Design export, rebuild the alignments, list the roads on the status window.
3. **Mark a bridge span:** pick a road and two stations (start, end); the mod finds where the design is above the
   ground by more than a set clearance and suggests the span.
4. **Ghost forms in the world:** abutments, piers at a chosen spacing, deck outline following line, grade and bank.
   Drawn with the game camera as Survey and Design's world overlay does.
5. **Auto build:** turn the ghost into something the game treats as ground or an object. Needs research (below).
6. **Retaining walls:** a wall along a design line with a top height; ghost forms, then auto build.
7. **Culverts:** a pipe or box under a road between two points; inlet / outlet inverts.
8. **Pour and cure (maybe):** concrete as a material that hardens over time.
9. **Precast (later):** beams, wall panels, culvert sections set by cranes or other attachments.

## Open questions

- How can a mod add solid things to the world? Change the ground heightfield (a fill under a deck is not a bridge),
  spawn game objects, or draw a mesh and add collision? This decides most of the plan. Research first.
- Cantilevers and staged construction: build in segments from the piers out; what holds a segment before it is closed?
- Precast: which machines and attachments (crane, spreader beam, hooks) does the game have or could a mod add?
- Do workshop items or other mods already place structures? Their methods may be reusable (algorithms, not code).
- Multiplayer: does a structure need to be shared with guests, as Survey and Design shares owners files?

## Research

`dev/research/README.md` is the research plan (2026-12-14): findings, a test ladder of simplified versions for
ghost forms, solid pieces, concrete and vehicles, and what still needs the game PC. Short version: ghosts as an
ImGui overlay now; solid pieces as format-2 items (`.mesh` + `.walk.toml`) on `terrain.fill` benches; concrete as a
ground material; a mixer truck as a format-2 item with a Luau-driven drum.
