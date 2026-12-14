# Ghost formwork lines: research (2026-12-14)

Topic: draw the outline of abutments, piers, deck edges, wall faces and culverts in the 3D world before anything is
built (PLAN.md roadmap step 4). Desk research only: **this PC has no game install**. Sources:

- Survey and Design (SD), `C:\Users\Andrew\.t3\projects\dirttown-survey-design` at `444cd55` (0.8.1, 2026-12-14), MIT.
- Mod Loader 4.0.1 source, `C:\Users\Andrew\.t3\projects\DirtTownModLoader-4.0.1`, MIT.
- This repo's skeleton (`mod/src/structures.cpp`, `mod/build.bat`, `mod/mod.toml`).

Items that need the game PC are marked **[GAME PC]**.

---

## 0. Two things to fix before any drawing

1. **The skeleton never selects the game's ImGui context.** `structures.cpp:18-24` calls `ImGui::SetNextWindowPos`
   and `ImGui::Begin` straight away. The mod's own copy of Dear ImGui then has a null context and faults every frame.
   The loader disables the callback after 5 faults (CODE_MODS.md:297). The fix is the same as SD's
   (`survey_design.cpp:2887-2889`) and the docs' (CODE_MODS.md:256-281):
   `MLImGui g; if (!ml->ImGui(&g)) return; paper::Begin(g);` (`sdk/paper.h:32-35` sets the allocator once and the
   context each frame). Add `#include "paper.h"` instead of `imgui.h`.
2. **PLAN.md has an old path.** Since SD 0.8.1 the per-save files live in
   `<game>\mod_configs\survey_design\site_data\<site>\` (`datadir.h:3-9`, `persave.h:4-6`), not `sites\<site>\`.
   They are keyed by live stick ids (`survey_design.cpp:436-438`), so they are no use without the live sticks.
   Section 3 recommends the `.dtdesign` instead.

---

## 1. How SD draws world lines today

### 1.1 Camera source per game build (`mod/src/dt_game.h`)

`DtCamera(site, &DtCam)` (`dt_game.h:287-298`) returns the eye (doubles), a unit forward vector, the vertical FOV in
degrees, and the roll in radians.

| build (`ml->game_id`) | source | in a machine (chase / cab) |
|---|---|---|
| `5c25db8fe242` | render camera `site+0x35BA0`, gated on the bytes `498d8424a05b0300` at `0x89A6A7` (`dt_game.h:211`) | right |
| `25c710534b58` (public 0.2.0, current) | render camera `site+0x34EC0`, gated on `498d8424c04e0300` at `0x9097F6` (`dt_game.h:212`) | right (port tool; **[GAME PC]** confirm) |
| `3c3449b46d64`, `4b79ec0bbdee`, `48a77946f76f`, `6567…`, `d688…` | fallback `CamFind` search (`dt_game.h:112-152`, loader's rules `luau_bridge.cpp:828-849`) | **wrong**: it finds a stack copy at `site-0x1A8C0`. In a machine its eye becomes the machine position and its forward freezes (`overlay_vehicle_2026-12-13.md` cause 1) |

The render camera block, from `chase_eye_2026-12-13.md` §2: `double eye[3]` at +0; +0x18 must be ignored (in a machine
it is not z); then the floats `yaw, pitch` (rad; yaw 0 = north = -Z, +pi/2 = east = +X), `fov_deg`, `roll`, `z_near`
(0.3, or 0.05 zoomed) and `z_far` (2000). Forward = `(sin yaw cos pitch, sin pitch, -cos yaw cos pitch)`
(`dt_game.h:167-170`). It is written before `RenderScene`. `ML_FRAME` runs after it, so the overlay has **0 frames
of lag** (`chase_eye` §1, rows 2-5).

Bugs found in SD and how they were fixed (worth knowing before copying):

- **Vehicle drift.** The searched block is refreshed only on foot. Fix: read the render camera directly (`GameCam`,
  `dt_game.h:159-172`).
- **`e[3]==e[2]` test.** It rejected the render camera in machines, so the code silently fell back to the search.
  Fix: test only `e[0..2]` (`dt_game.h:163`, `chase_eye` §3).
- **Cab view roll.** Fix: `MakeView` turns right/up about forward by `roll` (`survey_design.cpp:2448-2450`).
- **Loader up-vector sign.** `luau_bridge.cpp:1478` has the y term's sign reversed, so the view tips. SD's `MakeView`
  has the right sign (`survey_design.cpp:2445-2447`). **Copy SD's code, not the loader's.**
- **Misleading log label.** Fix: `g_gameCamUsed` records which source was really used (`dt_game.h:158, 290`).

A possible way to get the render camera on every build, without per-build offsets **[GAME PC]**:

- The loader's camera event is the call `camCall → camFn`, recorded for all 7 builds (`kit.cpp:141, 151, 161, 171`;
  on 5c25 it is `0x8A2628 → 0x88A920`, the camera update in `chase_eye` §1 row 2, with `r8 = site+0x35BA0`).
- `ML_CAMERA` hands mods the **4th** argument, `r9` (`kit_light.cpp:27-31`), not `r8`. Log `cam - site` once per
  site on each build. If it is a fixed offset from the render camera, use it.
- Otherwise, `HookCall` that same call with a 7-argument pass-through and keep arg 3 (`r8`). Two limits:
  - `HookCall` refuses a call the loader already patched, which happens when any mod (Cab Screen) subscribes
    `camera` (CODE_MODS.md:189).
  - Check the struct with GameCam's rules plus `z_far == 2000`.
- 3c34 has the same site layout as 25c7 (`kit.cpp` comment above its row), so `+0x34EC0` is a likely guess. Still,
  gate it on the struct test, not on the id.

### 1.2 Projection math (`survey_design.cpp:2420-2464`)

- `View` holds the eye `e`, basis `f` (forward), `r` (right) and `u` (up), `t = tan(fov/2)` (fov is **vertical**),
  `aspect = w/h`, and `w, h = io.DisplaySize`.
- Camera space: `c = (d·r, d·u, d·f)` with `d = P - e`. A point is in front when `c.z > 0.3` (a fixed near plane).
- Screen: `x = (c.x/c.z/t/aspect + 1)·w/2`, `y = (1 - c.y/c.z/t)·h/2`.
- Basis (`MakeView` 2436-2453): `r0 = normalize(-f.z, 0, f.x)`, `u0 = r0 × f`, then roll:
  `r = cos·r0 + sin·u0`, `u = cos·u0 - sin·r0`. Looking straight down (`rl < 1e-6`) returns false.
- `Point()` (2430-2434) also drops points more than 200 px off screen. It suits labels, **not** polygon corners.
- `Line3` (2455-2464) clips a segment at the near plane by interpolating in camera space. There is no side or far
  clipping; ImGui's clip rectangle crops the result.
- Check against the game: projecting `sticks.toml` with the dump's `state.txt [camera]` lands on `shot.jpg`
  pixel-for-pixel, and the misplaced labels in `shot_ui.jpg` were reproduced to 1 px (`overlay_vehicle` §1).

### 1.3 The ImGui draw list

- `DrawWorld` (2616-2712) draws on `ImGui::GetBackgroundDrawList()` (2629). That puts it over the 3D scene (the HUD
  hook runs after `RenderScene`) and under every ImGui window.
- It first opens a 1×1 click-through window "so fonts have one to push on" (2890-2896).
- Two channels: lines on channel 0, labels on channel 1, with no overlap between labels (2477-2494, 2638, 2711).
- Halo technique: a dark wide line, then the coloured line (2656-2657).
- **Translucent fills already exist:** `DrawBank` uses `AddQuadFilled` with alpha 40 (2567). There is no depth,
  and quads with a corner more than 200 px off screen are skipped because they go through `Point()`.
- Vertex budget: SD checks `io.BackendFlags & ImGuiBackendFlags_RendererHasVtxOffset`; without it a list holds at
  most 64k vertices (`mapview.h:1451-1453`). `imconfig_game.h` keeps the 16-bit `ImDrawIdx`. SD's overlay and ours
  share the same background list.

### 1.4 Clipping and occlusion

- Behind the camera: near-plane clip only (0.3 m).
- **No occlusion by terrain or machines.** Lines show through hills ("through the terrain (no depth test)",
  2418).
- Ground is used only for posts: the ground under each stick, sampled 4 times a second (2623-2627). Sampling is
  cheap: SD's original-ground capture runs up to 6000 `DtGround` calls per frame on a 3 ms budget
  (`survey_design.cpp:1967`, `eg.h:324-326`).

### 1.5 Reuse: copy vs change (all MIT; each copied file gets a header line like the one in `dt_game.h:1-2`)

| piece | action |
|---|---|
| `dt_game.h` whole (builds table, `DtGameInit`, `DtGround`, `GameCam`, `DtCamera`, `DtHeading`, `DtMapRect`) | **copy as is**. Its loader note already credits veilednet. Add: "copied from dirttown-survey-design 444cd55 mod/src/dt_game.h". |
| `View`, `MakeView`, `Line3` (`survey_design.cpp:2420-2464`) | **copy** into `view.h`. Changes: (a) keep camera-space points (`V3`) so faces can be clipped; (b) add a polygon near-plane clip; (c) use the camera's `z_near` instead of a fixed 0.3 (optional). |
| Halo line, `Label` (2480-2494), the font window trick | copy |
| F8 camera log (2869-2881) | copy and extend with ghost vertices (§4) |
| `DrawWorld` / `DrawPosts` / `DrawBank` | **do not copy.** They are specific to sticks. Write `ghost_draw.h` for solids. |

What changes for 3D boxes and prisms compared with ground lines:

- Points are no longer a ground line plus a post. They are a solid: vertices, edges and faces.
- Faces need near-plane **polygon** clipping (Sutherland-Hodgman against `c.z >= near`) before
  `AddConvexPolyFilled`. A clipped convex quad stays convex.
- Hidden edges: for a convex solid, an edge whose two faces both face away is drawn dim or dashed. A face faces the
  camera when `dot(normal, centroid - eye) < 0`.
- Faces are drawn back to front (painter's sort by camera-space depth of the centroid). This only orders our own
  faces; there is still no terrain depth.

---

## 2. Depth: what is possible

| route | depth test | translucent faces | effort / risk |
|---|---|---|---|
| **A. ImGui overlay** (SD's way) | none | yes (`AddConvexPolyFilled` with alpha) | low, proven on 5c25 |
| **B. Luau format-2 `render`** | none | no | Not a drawing API. `render(dt)` may call only `world`, `terrain.height`, `loader.show` and `loader.marker` (LUAU.md:159-169). `loader.marker` is a 2D pin and tag (LUAU.md:50, drawn by `luau_bridge.cpp:1466-1495`, max 32). |
| **C. `draw_item` hijack** | **yes** (game renderer, lit) | probably no (vertex colours, MODELS.md §1) | A format-2 "formwork" item whose mesh has N unit-cube parts. In `ML_DRAW_ITEM`, rewrite each part's axes (3×`float4` at +0: rotation and scale) and position (3 doubles at +0x40) (CODE_MODS.md:109-111). It needs the item spawned on site (`loader.spawn`), and its body has physics. Whether scaled axes light correctly is unknown. **[GAME PC]** probe. |
| **D. Game's grade-grid line renderer** | yes | no | SD found the game builds a 3D line mesh for the grade grid (`stick_functions.md:220-224`, `0x110A8C0 → 0x4CB530` on 5c25). Feeding it our own segments through `HookCall` is per-build reverse engineering. **[GAME PC]** + disassembly. |
| **E. Graphics API hook** (Present / after the opaque pass with the depth buffer bound) | yes | yes | High. The API is not known from source (nothing in the loader names d3d/vulkan/gl). **[GAME PC]**: list the loaded modules. |

**Recommendation:** ship v1 on A with the mitigations below. Probe C on the game PC as the route to "solid" ghosts,
and later to the auto build.

Consequences of A:

- A ghost pier behind a hill, or the far abutment seen across a valley, is drawn on top of the hill.
- The ghost also draws over the player's machine and figure.
- Faces with alpha make this less confusing than solid lines do.

Mitigations, all in plain C++ with `DtGround`:

1. **Below-ground split.** Cut each edge into pieces of about 1 m. Where `y < ground - 0.05` the piece is below
   ground: draw it dashed and dim (a footing or pile under ground is useful to see). Above ground, draw it solid.
   Cache the ground per vertex and sample at 4 Hz, as SD does.
2. **Line-of-sight test against terrain.** For each sample point P, step from the eye to P
   (`K = clamp(|P-e|/2, 8, 48)` steps). If `ground(q) > q.y + 0.2` at any step, a hill is in between: draw that
   piece at about 25 % alpha, or not at all. Cost is roughly vertices × K. A 300 m bridge at 1 m sampling × 4 edges ×
   32 steps ≈ 40k calls, so spread it over frames (round-robin, 4 Hz, like `eg.Step`'s budget). **[GAME PC]** measure
   `DtGround` µs/call.
3. **Distance fade.** `alpha *= clamp(1 - (d - 120)/(250 - 120), 0.15, 1)`. Labels only within 60 m (SD uses 40 to
   150 m: 2523, 2593).
4. **Hidden edges of the ghost itself** (§1.5), so a box reads as a box.
5. **A toggle key and a "near only" mode** (draw within R of the player), for when the overlay gets in the way while
   driving.

---

## 3. Geometry from an SD alignment

### 3.1 Which file to read

- Use the **`.dtdesign`** (v1-v3). It is self-contained: sticks in game coordinates, and each bend's chosen radius
  and bank in the stick row (`stakeout.h:392-438`).
- Format (`stakeout.h:395-401, 428`):
  ```
  # Survey and Design design v3
  site <name> / exported <date> / mod <ver> / map <w> <h> <ox> <oz> <cell> / source <hash|-> <file>
  # colour,mode,x,z,y[,ground[,radius[,bank]]]
  red,road,40.0000,-20.0000,6.1000,5.812,25,6
  ```
  The columns are colour (red…cyan, 8), `road`|`pad`, game x (east), z (south), y (design height), the ground at
  export, the bend radius in m (empty = default), and the bend bank in % (empty = auto/default, 0 = level).
- Where it is: the newest file in `<game>\mod_configs\survey_design\share\` (export, `survey_design.cpp:1246-1249,
  1273-1275`) or in `import\`. SD's "output folder" setting can move it (`survey_design.cpp:128-136`). Read it with
  `ml->Setting("survey_design", "output folder", …)`. `ApiSetting` passes the mod name straight to `cfg::Get`
  (`ml_api.cpp:135`), so another mod's ini should be readable. **[GAME PC]** confirm.
- Not: `.sticks.csv` (the same data for `dt_sticks.py`; `ReadShare` reads it too), LandXML (curves already as
  arcs, but in N/E with E0/N0), or the per-save files (keyed by live stick ids).
- Map check: `stake::TerrainFit(share, here, ground)` (`stakeout.h:553-573`) compares the `map` row and the ground
  under the sticks. `DtMapRect` works on 5c25 and 25c7 only.
- Drawback: the file is a snapshot, so re-export after editing sticks. A later version could read the live sticks as
  SD does, which needs SD's live-stick code.

### 3.2 Rebuilding the alignment exactly as SD does

- Pipeline: `ReadShare → ShareDesign` (puts roads in the game's link order, `GameRoadOrder`, `stakeout.h:318, 517-529`)
  → for each road `align::Build(ft, i, radiusFor, spacing)` (`align.h:47-168`)
  → `bank::Make(al, bankPctFor, runoff, onTan, runoffFor)` (`bank.h:101-141`).
- Use SD's rules for the defaults the file leaves empty (`survey_design.cpp:440-454, 506-541`):
  - radius = the file's `r`, else the setting "curve radius" (15);
  - bank = the file's `b`, else, if "design speed" > 0, `bank::AutoPct(speed, R, emax)`, else "bank percent" (0);
  - runoff = "bank runoff m" (20; 0 means `AutoRunoff(road width, e, speed)`);
  - onTan = "bank runoff on tangent" (1);
  - road width = "road width m" (6).

  Read these settings from SD's ini (`survey_design.cpp:2030-2041` for the names and clamps).
- **Tie-ins** (a road starting on another road) are built by `FindTie` in `survey_design.cpp:461-505`, not in
  `align.h`. Leave them out at first. Note that tied road ends then differ from SD's overlay.

Files to copy into `mod/src/sd/` verbatim, each with a source-note header:

- `stakeout.h` (P, Feature, `ReadShare`, `ShareDesign`, `GameRoadOrder`, `ShapePad`, `TerrainFit`; pure),
- `align.h`, `bank.h` (pure),
- their tests `align_test.cpp`, `bank_test.cpp`.

`proj.h` is optional: only `Centreline` (`proj.h:30-48`) is needed, a 20-line sampler (every `step` on lines,
`max(step/4, 0.5)` on arcs, element ends always included). Re-implement it or copy it.

### 3.3 Station frame and generators (game coordinates: x east, z south, y up)

```cpp
// from bank::At (bank.h:263-276) and bank::Cross (bank.h:212): q = rise per metre to the LEFT of travel
struct Frame { V3 o; V3 t, n; double q; };              // o: centreline at design height; t: travel; n: left = (-tz,0,tx)
Frame FrameAt(const bank::Surface& s, double st) {
    double x, z, y, tx, tz; bank::At(s, st, &x, &z, &y, &tx, &tz);
    return {{x, y, z}, {tx, 0, tz}, {-tz, 0, tx}, bank::Cross(s, st)};
}
V3 Off(const Frame& f, double o, double dy) {            // o: + left, dy: down from the deck top is negative
    return {f.o.x + f.n.x * o, f.o.y + f.q * o + dy, f.o.z + f.n.z * o};   // = bank::Edges for dy = 0 (bank.h:303-311)
}
```

`bank::At` carries on along the end tangents past the ends, so approach slabs and abutments behind the end stick work.

- **Deck** over `[s0, s1]`: sample stations with Centreline's rule, clipped to `[s0, s1]`. Cross-section
  `{(+W/2, 0), (-W/2, 0), (-W/2, -D), (+W/2, -D)}` with `W` = road width (+ parapets) and `D` = deck depth (slab 0.3 +
  girder). The solid has 4 longitudinal edge polylines, a cross-section ring at both ends and every 5 m, and faces
  (top, two sides, soffit) between the samples. Bank is automatic through `f.q`.
- **Pier at station s:** `f = FrameAt(s)`.
  - Cap: a level box (no bank) centred `Off(f, 0, -D - capH/2)`, long axis `n`, size `(W + 1) × capW × capH`.
  - Columns: 1 to 3 boxes or 12-sided prisms from under the cap down to `ground(x, z)`. Each column samples its
    own ground.
  - Footing: a box below ground (drawn dashed).

  Stations: `s0 + k·spacing` for `k = 1..`, while under `s1 - spacing/2`. Or split equally:
  `n = round((s1-s0)/spacing)`, `s_k = s0 + k(s1-s0)/n`. Skew: rotate the cap axis by a skew angle in plan.
- **Abutment at s0** (mirrored at s1):
  - Seat and wall: box from `s0 - seatLen` to `s0` along `t`, `W + 2·0.5` across, from deck top `+0.0` (backwall)
    down to `ground(s0) - footing`.
  - Wingwalls: from the two back corners along `-t` (or splayed 30°) for `wingLen`. The top drops from deck level to
    ground level plus 0.3.
- **Retaining wall** along a polyline `p_i` (an SD colour from the file, or a road edge `Off(f, ±(W/2 + gap), 0)`):
  - Top `y_top_i` = design y + h, or a fixed level. Bottom = `ground(p_i) - footing`.
  - One quad per segment (front face) plus the top line. Batter: offset the top by `batter·height` toward the back.
- **Culvert:** inlet A `(x, z, invert)` and outlet B. Frame along `B - A` (`t` = horizontal unit, slope `(yB - yA)/L`).
  - Box: rectangle ring `w × h` (outer adds the wall thickness) at both ends and every 2 m, plus 4 longitudinal edges.
  - Pipe: a 16-gon ring and 8 longitudinal lines.
  - Headwalls: boxes perpendicular to `t` at A and B. Under-road check: the deck or road design y at the crossing
    must be above the top of the barrel + cover (use `bank::Height`, `bank.h:242`).
- **Clearance helper** (roadmap 3): along `[s0, s1]`, `soffit(s) - ground(s)` from `FrameAt` and `DtGround`. The span
  is where it exceeds the clearance.

All of the above is pure maths (`ghost.h`) and can be unit tested offline, as SD tests `bank.h`.

---

## 4. Simplified test steps

Each step adds one thing. For each, three checks: **on foot**, **in a machine (chase, then cab with `C`, on a side
slope)**, and **free cam**. Each one needs the game PC **[GAME PC]**.

**F8 check (copy SD's and extend it).** On the F8 rising edge (`survey_design.cpp:2869-2881`), log:

- the camera (source, eye, forward, fov, roll),
- every ghost vertex: world xyz and the projected screen xy.

Then the plan is a small `dev/tools/ghost_check.py`:

- read the dump zip's `state.txt [camera]` (the game writes it from the same `site+0x35BA0`, `chase_eye` row 10)
  and `shot.jpg`;
- reproject the logged vertices with the same formulas;
- draw them on `shot.jpg`.

Results:

- The logged screen xy and the reprojected ones agree to ≤ 1 px: projection and camera are right.
- The ghost in `shot_ui.jpg` sits where the overlay drew it.

The camera block's field names (`yaw_deg` …) are to be read from a real dump **[GAME PC]**.

### (a) One hardcoded box, 10 × 2 × 4 m (length × width × height) at a fixed world point

- Code:
  - copy `dt_game.h`, `view.h`, the context fix (§0);
  - add a setting `test box = x z yaw` (default empty) so no rebuild is needed;
  - the status window shows `PlayerPos` (`ml->PlayerPos`, `ml_api.cpp:213-225`; y can be 0 in a fallback, so use
    `DtGround`) to pick x and z;
  - `Box(centre = (x, ground(x,z) + 2, z), yaw, 10, 2, 4)` gives 8 vertices and 12 edges, drawn with `Line3` plus a
    halo.
- Checks:
  - The box stays put against terrain and trees while you turn and walk (no "swimming").
  - Bottom corners touch the ground on flat ground.
  - Stand at a corner: the status window distance to that corner is about 0.
  - In a machine it must stay put. If it slides, the camera fell back to the search (the log line from
    `DtGameInit`, `dt_game.h:213-214`).
  - In cab view on a slope it must not tilt (roll).
  - Mirrored or tilted views point to an up-vector sign error (§1.1).
  - F8 compare.

### (b) A box placed at the player on a key press

- Code: key `place test box` takes `PlayerPos` and `DtHeading` (`dt_game.h:235-259`) and sets the box centre and yaw
  (long axis along the heading). Keep it in memory and in the ini via `ml->SetSetting`.
- Checks:
  - It appears around you, long side along your view.
  - Walk 10 m along it: the status distance matches.
  - It survives camera mode changes.
  - Add faces now (alpha 0.2) with the near-plane polygon clip, and stand **inside** the box. Faces must not flicker
    or vanish as corners pass behind you; that tests the clip.
  - Hidden-edge dimming is correct from all sides.

### (c) A straight deck between two points

- Code:
  - keys `mark A` / `mark B` at the player position (simplest);
  - a deck prism from A to B: `t` = horizontal unit of `B - A`, y linear, cross-section `W × D`, rings every 5 m;
  - labels: length, grade %, and clearance at mid span (`soffit - ground`).
- Option: pick by mouse. Use `FreeMouse` (CODE_MODS.md:144, 287), unproject the mouse ray from the `View` basis
  (`dir = f + ((mx/w·2-1)·t·aspect)·r + ((1-my/h·2)·t)·u`), and march it against `DtGround`.
- Checks:
  - The ends are at your marks.
  - The label length equals the distance between the marks.
  - The grade matches `(yB - yA)/L`.
  - The below-ground split shows where the deck dives into a bank.
  - Add the line-of-sight dimming here: walk behind a hill and the far end must dim.

### (d) A deck along a loaded `.dtdesign` alignment, with grade and bank

- Code:
  - `design_in.h` loads the newest share file, then `ShareDesign → align::Build → bank::Make` with SD's settings
    (§3.2);
  - keys choose the road colour and set `s0` / `s1` (the current station = `bank::Locate` of the player,
    `bank.h:164`);
  - draw the deck by `FrameAt` and `Off`.
- Checks (the strongest one):
  - Turn on SD's overlay (Ctrl+O, detail "everything") on a banked curve with the same road width. SD's orange edge
    lines (`DrawBank`, `survey_design.cpp:2547-2615`) must sit exactly on our deck's top edges. It is the same maths
    and the same camera, so any gap means a settings mismatch (radius, bank, runoff, onTan, width).
  - The labels "level" and "full bank" sit where our deck's top crossbars go level or reach full tilt.
  - Unit test offline: `Off(FrameAt(s, st), ±W/2, 0)` equals `bank::Edges`.

### (e) Piers at a spacing

- Code: the stations as in §3.3; each pier is a cap box, columns to the ground and a dashed footing. Show the number
  of piers and the spans on the status window. Add abutments at `s0` and `s1`.
- Checks:
  - Set SD's "curve spacing" to the pier spacing. On an arc that starts at `s0`, the SD rings fall on the pier centres.
  - The F8 log lists pier stations and xyz. Check that the spacing is even.
  - Columns end on the ground on a slope (each samples its own ground).
  - Caps stay level on a banked deck.

---

## 5. Module layout sketch

```
mod/src/
  structures.cpp      DllMain (Subscribe frame, DtGameInit), OnFrame: keys, status window, ghost draw, F8 log
  dt_game.h           COPY of SD dt_game.h (camera, ground, heading, map rect)
  view.h              COPY+EDIT of SD View/MakeView/Line3; + V3, ToCam, ClipNear(poly), ScreenOf, MouseRay
  sd/stakeout.h       COPY (share file read, design, road order, terrain fit)
  sd/align.h          COPY
  sd/bank.h           COPY
  design_in.h         newest .dtdesign in SD's share/import; SD settings via ml->Setting("survey_design", ...);
                      Build(): vector<Road{ name, colour, align::Alignment al; bank::Surface s; }>
  ghost.h             pure: struct V3; struct Solid { vector<V3> v; vector<Edge{a,b,f0,f1}> e;
                      vector<Face{int i[4]; int n; V3 nrm;}> f; uint8_t kind; }
                      Box(c, yaw, L, W, H); Prism(section, frames); Frame FrameAt(); V3 Off();
                      Deck(s, s0, s1, W, D); Pier(s, st, P); Abutment(s, st, dir, A); Wall(poly, top, P); Culvert(A, B, C)
  ghost_draw.h        DrawSolid(dl, View, Solid, Style, GroundCache&): face sort + alpha, hidden edges,
                      below-ground split, line-of-sight dim, distance fade, vertex budget (RendererHasVtxOffset)
  groundcache.h       per-vertex ground and LOS results, round-robin refresh at 4 Hz within a us budget
  f8log.h             camera + vertices to modloader.log / a CSV
mod/tests/            ghost_test.cpp (box dims, deck edges == bank::Edges, pier count/spacing, near-clip), align/bank tests
dev/tools/ghost_check.py   reproject F8 log on the dump's shot.jpg
```

State: `struct Bridge { int road; double s0, s1, W, D, spacing; PierStyle p; AbutStyle a; }`. Keep it in
`<game>\mod_configs\structures\` (not beside the DLL, for the reasons in SD's `datadir.h:3-9`). It is local to each
player for now (the overlay is local; multiplayer is an open question in PLAN.md).

---

## 6. Game-PC checklist

1. Fix §0.1, then `mod\build.bat install`. `modloader.log` should show `structures 0.0.1 on game build <id>: frame 1`.
   Note the build id.
2. Copy `dt_game.h`. The log line `dt_game: game … camera the game's render camera` must appear, not "by search".
   If it says "by search", the build is not 5c25 or 25c7: test the `ML_CAMERA` `cam - site` offset and the
   `HookCall` r8 idea (§1.1).
3. `ml->Setting("survey_design", "curve radius")` returns SD's value (reading another mod's ini).
4. Log `io.BackendFlags & RendererHasVtxOffset` (the vertex budget).
5. Time 10k `DtGround` calls (`QueryPerformanceCounter`) to size the line-of-sight budget.
6. Steps (a) to (e) on foot, in chase, in cab on a side slope, and in free cam. F8 at each, and run
   `ghost_check.py` on the dump.
7. Step (d) against SD's Ctrl+O overlay on a banked curve: the edges match.
8. Probe C: subscribe `draw_item` and log the item count per frame, plus one item's axes and position (cheap,
   read-only). Then decide on the solid-ghost item.
9. Probe E: the loaded graphics DLLs (d3d11/dxgi/d3d12/vulkan-1/opengl32), from Process Explorer or a one-time
   `EnumProcessModules` log.
10. Multiplayer guest: the overlay is local only. Check that nothing breaks when the host has no Structures.
