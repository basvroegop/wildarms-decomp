// map_010_timney_harbor.c -- the program of map 10, Timney Harbor; BIN\CDSTG.BIN entry 10.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5AB4 of the program, formerly 5AB4.c; the file name is invented (R7).

#include "common.h"
#include "cdstg010/map_010_timney_harbor.h"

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

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F040);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F088);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F08C);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F1E4);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F1E8);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F30C);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F310);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F454);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F458);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8014F47C);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_80150314);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_80150318);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8015031C);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_80150320);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8015033C);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_80150340);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_80150344);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_8015035C);

INCLUDE_RODATA("asm/cdstg010/nonmatchings/map_010_timney_harbor", D_80150360);
