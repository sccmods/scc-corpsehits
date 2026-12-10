# SHOOTABLE BODIES

Bullets hit bodies on the floor. Offline only: in a networked co-op game bodies stay as in the
unmodded game, since hits there would depend on both PCs' body physics matching exactly.

Co-op: both players need it (it is part of the CO-OP CODE).

## Install

In [SCC Mod Manager](https://github.com/sccmods/modmanager), press **+** and pick **SHOOTABLE BODIES**.

## Notes

- [corpse-ragdoll-collision](https://github.com/sccmods/notes/blob/main/corpse-ragdoll-collision.md)

## Build

Clone [sccmods/modmanager](https://github.com/sccmods/modmanager), run `clone.bat` (puts this repo in
`mods\CorpseHits\`), then `build.bat CorpseHits`. Needs Visual Studio 2022+ with the x86 C++ tools.
