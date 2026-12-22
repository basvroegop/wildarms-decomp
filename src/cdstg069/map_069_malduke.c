// map_069_malduke.c -- the program of map 69, Malduke; BIN\CDSTG.BIN entry 69. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xE790 of the program, formerly E790.c; the file name is invented (R7).

#include "common.h"
#include "cdstg069/map_069_malduke.h"

/*
================
Map_SetRect7Encounters2

For a script: rectangle 7 of the map gets encounter set 2
================
*/
void Map_SetRect7Encounters2( void )
{
    mainIface->map->rects[7].encounters = 2;
}

/*
================
Map_SetRect7Encounters1

For a script: rectangle 7 of the map gets encounter set 1
================
*/
void Map_SetRect7Encounters1( void )
{
    mainIface->map->rects[7].encounters = 1;
}

/*
================
Map_SetHurtSound

For a script: a hurting floor sounds with the map's sound 14
================
*/
void Map_SetHurtSound( void )
{
    mainIface->requests = MAPREQ_HURT_SOUND | SND_MAP | 0xE;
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

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F040);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F088);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F08C);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F210);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F214);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F218);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F49C);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F4A0);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F5D4);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014F5D8);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014FA10);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014FA14);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014FA8C);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014FAB4);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8014FAB8);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150E08);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150E0C);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150E10);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150E14);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150EA0);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150EA4);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150EDC);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150F00);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150F24);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150F48);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150F6C);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150F90);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150FB4);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150FD8);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80150FEC);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151000);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151014);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151028);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8015103C);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151050);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151064);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151068);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_80151088);

INCLUDE_RODATA("asm/cdstg069/nonmatchings/map_069_malduke", D_8015108C);
