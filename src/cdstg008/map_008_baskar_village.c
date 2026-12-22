// map_008_baskar_village.c -- the program of map 8, Baskar Village; BIN\CDSTG.BIN entry 8.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x9570 of the program, formerly 9570.c; the file name is invented (R7).

#include "common.h"
#include "cdstg008/map_008_baskar_village.h"

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 0
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP;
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

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F040);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F088);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F08C);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F130);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F134);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F138);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F13C);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F270);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F274);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F6F4);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F6F8);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8014F778);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_80154124);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_80154128);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8015412C);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_80154130);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8015416C);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_80154170);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_80154174);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_80154188);

INCLUDE_RODATA("asm/cdstg008/nonmatchings/map_008_baskar_village", D_8015418C);
