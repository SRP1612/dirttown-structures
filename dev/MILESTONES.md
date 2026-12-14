# Milestones (draft, 2026-12-14)

One bullet per milestone, roughly in order. To be tweaked by hand, then each milestone gets its own plan.
Background: `PLAN.md` (roadmap) and `research/README.md` (test ladder).

- **M0 Skeleton in game:** the built DLL loads, logs and shows its status window in game (builds on the code-only PC already).
- **M1 Game files:** extract and read the game's machine, material and format-2 example files on the game PC; notes only.
- **M2 Rung-0 tests:** run the four rung-0 tests (truck on a trailer, materials under the player, list machines, re-skin a truck) and write down the results.
- **M3 Read a design:** load a Survey and Design `.dtdesign` export and list its roads on the status window.
- **M4 First ghost:** draw one wireframe box in the world at a fixed point, then at the player.
- **M5 Ghost deck:** draw a deck outline between two clicked points, then along an alignment with grade and bank.
- **M6 Ghost bridge:** add piers at a spacing and abutments at the span ends.
- **M7 First solid piece:** a plain grey deck box as a format-2 item, spawned and placed by the mod.
- **M8 Solid deck on the alignment:** place deck segments along the alignment on `terrain.fill` benches.
- **M9 Auto-built bridge:** turn a ghost bridge into solid pieces and ground fills with one command.
- **M10 Retaining wall:** ghost and auto-build a wall along a design line with a top height.
- **M11 Culvert:** a pipe or box under a road between two points (reuse the game's creek pipes if possible).
- **M12 Concrete:** pour concrete as a ground material into footings and fills, and let it harden.
- **M13 Mixer truck:** use an existing mod's mixer or make one, needed for pouring.
- **M14 Precast:** set beams, wall panels and culvert sections with a crane.
- **M15 Multiplayer:** guests see and drive on placed structures.
