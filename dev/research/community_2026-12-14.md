# Community and prior-art research (2026-12-14)

What the game, other mods and comparable games already do that bears on Structures. Nothing was posted anywhere.
Nexus pages refused automated fetches (HTTP 403), so the Nexus details below come from search-engine summaries of
those pages. Check them by hand before relying on them. "Inferred" means it is our guess.

## 1. Dirt Town itself

- **Developer and publisher: Skyturns.** Early Access since 2026-12-04. [Steam store, app 5275590](https://store.steampowered.com/app/5275590/),
  [Steam news](https://store.steampowered.com/news/app/5275590). Up to 4 players, layered soil, flowing water.
- **Store roadmap:** more maps and machines. Snow comes first ("next major update which will be winter focused",
  patch 2026-12-10), then forestry, **more road building**, mining, racing and mudding. **Concrete, bridges,
  structures, cranes and mixer trucks are not mentioned.**
- **Already in the game:**
  - **Creek pipes** are a placeable culvert bought under MATERIALS. Each costs $2,000, is 10.67 m long with a 1.6 m bore and weighs
    1,400 kg ([fan wiki](https://wikily.gg/dirt-town/attachments/creek-pipe)). You lift one with a tow chain and bury it.
    Patch 2026-12-10: "creek pipes laid end to end now connect and carry water", a small pipe two thirds the size,
    "you can no longer walk through the wall of a laid creek pipe", and "a pipe being buried no longer lifts".
    Patch 2026-12-07: pipes stay when their buyer leaves, and blasting around a laid pipe no longer makes endless gravel.
    **This is the game's own placed, physical, saved, multiplayer-shared object that interacts with ground and water.
    Our culverts should start from it.**
  - **Concrete and asphalt already exist as ground materials** ("tyres grip a little less on asphalt, rock,
    concrete and quartz", 2026-12-07). The Paving mod's notes say the stock concrete entry is something "the game's
    bridges depend on", so some maps may build bridges out of concrete ground material (not checked).
  - Lifting: the excavator has a lifting hook (it stays on with the tiltrotator), the loader can start with a jib or forks,
    and hooks, chains and the winch work. Since 2026-12-13, `[hooks]` attachments and `[bracket]` carriers are in the
    native mod format.
  - **Native mods (2026-12-13 "Vehicle mods in workshop"):** Workshop publishing, the host's mods downloaded on join,
    `[[requires]]`, 256 MB per mod. All of these are vehicles. **No placeable/prop/object mod type has been announced.**
  - There is a site editor, and Workshop sites can be up to 1024 m a side. Site `props.toml` holds static "box props" (posts, signs)
    that are placed only when the site is built (loader `docs/GAME_FILES.md`, `MAKING_MODS.md`).
- Patch notes found: [2026-12-13](https://steamstore-a.akamaihd.net/news/externalpost/steam_community_announcements/1851729137126804),
  [2026-12-10](https://steamstore-a.akamaihd.net/news/externalpost/steam_community_announcements/1851729137116590),
  [2026-12-07](https://steamstore-a.akamaihd.net/news/externalpost/steam_community_announcements/1851095567586302).
  The developers' example mods zip is shared on their Discord.

## 2. Existing mods that add objects, structures, materials or terrain tools

| Mod | What it does | How (as far as known) | What we can learn |
|---|---|---|---|
| [Bailey Bridges](https://www.nexusmods.com/dirttown/mods/217) (devilsbedxi) | Truss spans of 6.1, 12.2 and 18.3 m. Order one at the FOB, then mark two points on the banks with the crosshair | Needs loader 2.4.0. Its folder is `bailey_crawlers` in the profile mods dir. **Single player only** ("crosshair placement doesn't work in multiplayer"). Inferred: the bridge is a native-format machine with collision boxes, moved into place with Luau `world.move` | **Closest prior art.** It shows the "bridge = a machine with no engine" route works for collision and saving. Two-point placement is our span picker. The MP limit fits `world.move` running only where the machine is simulated |
| [Portable bridge v1](https://www.nexusmods.com/dirttown/mods/180) (Texmex2024) | A self-propelled 12 m girder bridge on tracks, with two 6 m ramps | Native format 2 only, no loader | A deck you can drive on, made with plain native bodies |
| [Concrete Drainage Kit](https://www.nexusmods.com/dirttown/mods/226) (Bez27) v1.1.0 | Concrete pipes of 4, 7 and 10.67 m, manhole rings, a biscuit and a lid, bought at the Forward Station | Needs loader 2.4.0 and ships `mods` and `out` folders. Co-op not tested. Inferred: the 10.67 m length matches the creek pipe, so the pieces are clones of that object or of shop items | **Precast culvert pieces as shop items.** Find out whether they reuse the creek pipe class, and so get water flow and burying |
| [Paving: Pour Your Own Asphalt Roads](https://www.nexusmods.com/dirttown/mods/92) (Texmex2024) | Asphalt made at the screener, carried in a paving truck, then dumped, spread and compacted. Passes raise its density. A **Concrete Edition** gives wet concrete that is "light grey, runny, levels itself, sets hard when rolled" | A data mod: it edits the material and grain tables (`grains.toml`, `materials/materials.toml`). Editions are exclusive, and maps that bring their own material list conflict with them | **Pour and cure already works as a ground material**: a loose, low-repose grain that turns solid when compacted. That covers decks on fill, slabs and footings, but not hollow spans |
| [CZ asphalt Silo](https://www.nexusmods.com/dirttown/mods/364) (cz9085), optional CZ 580 Paver | A working silo and buildings on a map. A truck under the chute gets 25 t at $50/t | Loader 3.0+ (site package + props) | A batch-plant loop: park under a chute and the bed fills. The same works for a concrete plant feeding mixers |
| [TC-41 crane](https://www.nexusmods.com/dirttown/mods/213) (P0LIC3), DTCC-100 crane (Dale1967) | 41 m and 40 m telescopic crawler cranes with winch or powered hook and a load moment limiter | Native machines (winch, rams) | **Cranes already exist** for the precast stage. Precast pieces only need lift points that these hooks and chains can take |
| [RaresKeY/dirt-town-mods](https://github.com/RaresKeY/dirt-town-mods) (Vehicle Framework, [Nexus 128](https://www.nexusmods.com/dirttown/mods/128)) | Its own runtime with custom vehicles (skid steer, trencher, helicopter) | Native plugins. They add **their own Jolt bodies to the game's physics** (Box/Convex `StaticCompoundShape`, a "WalkableDeck" object layer, triggers), **draw their own meshes in the game's D3D12 scene** (`scene_post_site`), keep a **sidecar save per site**, and send their own MP opcodes. **No licence: read for ideas only, copy no code** | Proof that code can add static collision and draw meshes. This is the "mesh + collision" answer to PLAN's open question, at a high maintenance cost on every game build |
| [nykez/DirtTownTrainerPlus](https://github.com/nykez/DirtTownTrainerPlus) (MIT) | Breaks rocks and fills beds with any material | A loader code mod | Filling a bed with a chosen material, for a mixer truck's load (MIT, code may be reused with credit) |
| [Qsage/DirtTownMissionEditor](https://github.com/Qsage/DirtTownMissionEditor), [connorp2311/DirtTownMapGen](https://github.com/connorp2311/DirtTownMapGen) | Mission and site TOML editors | Offline tools | Shows site TOML round-tripping, which we need if structures get baked into a site as props |
| [NightPotato/Dirt-Town-Modding-Tools](https://github.com/NightPotato/Dirt-Town-Modding-Tools) | A Blender-to-native-machine suite: collision boxes, joints | Offline tool | A quick way to author precast pieces as native items |

[Loader issue #2](https://github.com/veilednet/DirtTownModLoader/issues/2) shows the 2.x loader could spawn **loose
boxes** (`loose_box = true`, a shipping-container mod). They vanished on reload because they had no owner `Claim()`.
That route was removed in 3.0. The same issue names game limits of **16 dirt-carrying containers** and
**1024 collision boxes**. Many structure pieces built as machines could hit the collision-box limit.

## 3. The loader: what helps us and what is missing

- **Available now** (`docs/LUAU.md`, `CODE_MODS.md`): `terrain.height/material/dig/fill/flatten` (host only, edit
  budget, saved, synced), `loader.marker` (pins and labels, local), `loader.spawn` (shop items, MP-safe through the game's
  order), `world.move/remove` (only where the machine is simulated), `world.machines/nearest`, `store` (saved values),
  `world.events`, and `loader.session/is_host`. For code: `frame` (ImGui), `draw_item` (every drawn item: axes and position, so we can
  move or hide parts of our own models), `camera`, `HookCall`, and `MLApi.luau` to add Luau functions.
- **Missing:** spawning props or static objects live, custom meshes outside machines, adding collision, mod-to-mod
  network messages, and site scripts with no machine. The roadmap at [v2.4.0](https://github.com/veilednet/DirtTownModLoader/blob/v2.4.0/docs/ROADMAP.md)
  says of props: "**on hold.** Play stands a site's props only when the site is built; adding one live means the
  editor's rebuild or the game's draw lists, both deep. Later." It also lists "Messages between the players'
  scripts" and "Stage 4: site scripts" as not done, plus "a material by name for `fill`" and "dirt depth at a point".
  In 4.0.1 `docs/ROADMAP.md` is only a release checklist.
- **Issues/PRs:** [#4](https://github.com/veilednet/DirtTownModLoader/pull/4) shows a community SDK example
  that adds Luau functions writing game memory with build guards, a pattern we could copy for a native helper.
  [#3](https://github.com/veilednet/DirtTownModLoader/issues/3), [#5](https://github.com/veilednet/DirtTownModLoader/issues/5)
  and [#6](https://github.com/veilednet/DirtTownModLoader/issues/6) are about controls only. There are no Discussions.
- **Our options, cheapest first:**
  1. Ghosts drawn with markers or ImGui over the camera, as Survey and Design does.
  2. Ground edits (`fill`) for abutments and approaches.
  3. Pieces as **native items** (bridge deck, pier, wall panel, culvert) placed with `loader.spawn` + `world.move`, which is how Bailey Bridges works.
  4. A paving-style material for poured concrete.
  5. Our own Jolt shapes and meshes, which is RaresKeY's route and the most work.

## 4. How comparable games simplify concrete and formwork: design ideas

- **Ghost first, then deliver materials** ([RoadCraft](https://store.epicgames.com/news/how-roadcraft-puts-giant-physics-powered-machinery-at-the-heart-of-disaster-recovery)):
  you place a bridge blueprint only where it is valid, it lists what it needs, and trucks deliver it.
  For us: a ghost formwork with a cubic-metre counter that fills as mixers unload inside it.
- **Pour as a job, not fluid simulation** (Construction Simulator series): drive the mixer or pump to the
  marked spot and hold discharge until a progress bar fills. The structure then jumps to the next visual stage.
  Use volume, not particles.
- **Curing as a timer or state machine:** wet, then green (no traffic), then cured, with a visual tint per stage.
  Load it too early and it cracks or costs money. A curing site timer (`world.tick`, `store`) is enough.
- **Compaction as the "set" trigger** (the Paving mod's Concrete Edition): reuse the game's grain and compaction model for
  slabs, footings and approach fills. There is no new physics.
- **Precast pieces with ghost targets** ([FS22 buildable box girder bridge](https://jrbrownoverland.itch.io/fs22buildableconcreteboxgirder)):
  the crane lifts a segment and a ghost shows where the next pier or segment goes. It snaps when it is within tolerance.
  Cantilever and staged construction become a sequence of snap targets.
- **Stages instead of continuous geometry:** forms, then rebar, then concrete, then forms stripped. Each is a mesh
  swap at 100% of its stage (like the FS25 construction placeables that consume delivered pallets).
  This fits `draw_item` part hiding on native items.
- **Snap and tolerance, not exact physics:** Teardown, SnowRunner and RoadCraft allow placement within a few
  cm or degrees and then weld the piece. Precast set by cranes should do the same: freeze the piece once it is placed.
- **A plant feeds the trucks** (CZ asphalt Silo): a batch plant fills mixers, and the concrete has a "working time"
  before it goes off. That adds time pressure without simulating hydration.

## 5. Questions worth asking upstream

**veilednet (loader):**
1. Is live **prop/static-object spawning** still on hold? Would a minimal API help us: spawn a native item as
   *static* (no physics), or freeze a machine in place (`world.freeze(name)`)?
2. Can `world.move` (or a new call) be made **MP-safe for structures**, through the host's game like `loader.spawn` is?
   Bailey Bridges is single player only for this reason.
3. Are **site scripts** (Stage 4: Luau with no machine) planned? Structures have no machine to host a step script.
4. Could the loader expose **adding a static box or convex collider** to the game's physics, or confirm the game's
   **1024 collision-box** limit and whether it covers static pieces?
5. Would you add a **material by name for `terrain.fill`**, and depth by layer? We need these for concrete fills and the paving-style pour.
6. Are mod-to-mod or **host-to-guest messages** coming, so structure state can be shared?

**Skyturns (game dev):**
1. Are **placeable objects or props in native mods** planned, like the creek pipe but mod-defined (culverts, wall
   panels, beams)?
2. Can the creek pipe's behaviour (water flow, burying, connections) be used by mod items such as box culverts?
3. Are concrete (pour or cure), bridges or structures on the roadmap after winter? Is "more road building" about this?
4. What does "the game's bridges" built of concrete material mean: maps, or the editor?

## Sources not reached

- Nexus mod pages (HTTP 403 to automated fetches). dirttowngame.com was blocked by the network filter. The
  developers' Discord (where the example mods are).
