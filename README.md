# Structures (Dirt Town)

A planned mod for Dirt Town that adds civil structures: **bridges along road alignments**, **retaining walls** and
**culverts**. It uses the Dirt Town Mod Loader 4.0.1 and is a companion to
[Survey and Design](https://github.com/SRP1612/dirttown-survey-design).

**Status: idea stage.** Nothing here runs in the game yet. `mod/` has a skeleton (not yet built or tried in game) that should load, log and show a status window, and
`dev/PLAN.md` collects the design ideas. This started as
[dirttown-survey-design#8](https://github.com/SRP1612/dirttown-survey-design/issues/8).

## The idea

- **Bridges along alignments.** A road designed in Survey and Design (sticks, curves, banks) gets a bridge where it
  crosses a gap: abutments, piers and a deck that follow the alignment's line, grade and bank.
- **Cast in place first.** A ghost outline shows the forms. Early versions build the structure on their own; later
  ones might have you pour concrete that hardens.
- **Precast later.** Bridge beams, wall panels and culvert sections set by cranes or other machines.
- **Retaining walls and culverts** use the same pieces: forms or precast sections placed against a design line.

Open questions: cantilevers, staged construction, and which machines and attachments setting precast sections
needs. See `dev/PLAN.md`.

## Building

`mod\build.bat` builds `structures.dll` with Visual Studio 2022 and expects the Mod Loader source in
`..\DirtTownModLoader-4.0.1`, next to this folder (from the
[v4.0.1 release](https://github.com/veilednet/DirtTownModLoader/releases/tag/v4.0.1)). `mod\build.bat install` also
copies it into the game (game closed).

## Credits

Built on the [Dirt Town Mod Loader](https://github.com/veilednet/DirtTownModLoader) by veilednet (MIT licence).

## Licence

MIT, see `LICENSE`.
