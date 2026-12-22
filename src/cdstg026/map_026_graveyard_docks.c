// map_026_graveyard_docks.c -- the program of map 26, Graveyard Docks; BIN\CDSTG.BIN entry 26.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x8F34 of the program, formerly 8F34.c; the file name is invented (R7).

#include "common.h"
#include "cdstg026/map_026_graveyard_docks.h"

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 2
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0x2;
}

/*
================
main

The program's entry: this program has no handlers, so it returns at once
================
*/
int main( int argc, char **argv )
{
}

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F040);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F088);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F08C);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F1E4);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F1E8);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F30C);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F310);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C1C);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C20);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C24);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C28);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C44);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C48);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C4C);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C64);

INCLUDE_RODATA("asm/cdstg026/nonmatchings/map_026_graveyard_docks", D_80150C68);
