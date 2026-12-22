// map_052_sacred_shrine.c -- the program of map 52, Sacred Shrine; BIN\CDSTG.BIN entry 52.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xB658 of the program, formerly B658.c; the file name is invented (R7).

#include "common.h"
#include "cdstg052/map_052_sacred_shrine.h"

/*
================
main

The program's entry: this program has no handlers, so it returns at once
================
*/
int main( int argc, char **argv )
{
}

/*
================
Map_StopEncounters

For a script: no more random encounters in the map's first three rectangles
================
*/
void Map_StopEncounters( void )
{
    mapRect_t *tile;
    s32 i;

    for ( i = 0; i < 17; i++ ) {
        tile = &mainIface->map->rects[i];
        tile->encounters = 0;
    }
}

/*
================
Map_ReleaseActors

Every actor of kind 0x44, 0x4F, 0x5E: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind == 0x44 || kind == 0x4F || kind == 0x5E ) {
            mainIface->actors[i].held = 0;
        }
    }
}

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F040);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F088);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F08C);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F260);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F264);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F268);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F3F4);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014F3F8);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014FB48);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014FB4C);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8014FC1C);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801523C8);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801523CC);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801523D0);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801523D4);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152410);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152414);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152458);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152464);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152470);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152484);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152498);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524A4);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524B0);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524BC);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524C8);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524D4);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524E0);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_801524F4);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152508);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152514);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152520);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_8015252C);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152538);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152544);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152548);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152560);

INCLUDE_RODATA("asm/cdstg052/nonmatchings/map_052_sacred_shrine", D_80152564);
