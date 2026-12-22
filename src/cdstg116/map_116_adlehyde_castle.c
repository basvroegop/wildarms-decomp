// map_116_adlehyde_castle.c -- the program of map 116, Adlehyde Castle; BIN\CDSTG.BIN entry 116.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC4E8 of the program, formerly C4E8.c; the file name is invented (R7).

#include "common.h"
#include "cdstg116/map_116_adlehyde_castle.h"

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
Map_ResetActorsFacing

Every actor of kind 0x71, 0x72, 0x73, 0x35, 0x36, 0x67: body.facing to -1
================
*/
void Map_ResetActorsFacing( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind == 0x71 || kind == 0x72 || kind == 0x73 || kind == 0x35 || kind == 0x36
             || kind == 0x67 ) {
            mainIface->actors[i].body.facing = -1;
        }
    }
}

/*
================
Map_ResetActorsFacing5E

For a script: every actor of kind 0x5E is set to show its facing afresh (facing -1)
================
*/
void Map_ResetActorsFacing5E( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x5E ) {
            mainIface->actors[i].body.facing = -1;
        }
    }
}

/*
================
Map_SetActorsOnTouch

For a script: the actors of 18 kinds start their scripts on touch, from any side (flags 0x10008)
================
*/
void Map_SetActorsOnTouch( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind == 0x62 || kind == 0x63 || kind == 0x61 || kind == 0x38 || kind == 0x3F ||
             kind == 0x4F || kind == 0x3D || kind == 0x3B || kind == 0x4D || kind == 0x4E ||
             kind == 0x37 || kind == 0x41 || kind == 0x42 || kind == 0x43 || kind == 0x44 ||
             kind == 0x45 || kind == 0x46 || kind == 0x3E ) {
            mainIface->actors[i].flags |= ACTF_ANY_SIDE | ACTF_ON_TOUCH;
        }
    }
}

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F040);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F088);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F08C);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F244);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F248);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F24C);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F360);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F364);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F498);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014F49C);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014FE50);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014FE54);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014FF68);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014FF8C);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8014FF90);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_801588FC);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_80158900);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_80158904);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_80158914);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_80158918);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8015B4A8);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8015B4AC);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8015B4B0);

INCLUDE_RODATA("asm/cdstg116/nonmatchings/map_116_adlehyde_castle", D_8015B4B4);
