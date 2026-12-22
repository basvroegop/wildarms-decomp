// map_011_saint_centour.c -- the program of map 11, Saint Centour; BIN\CDSTG.BIN entry 11.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC9DC of the program, formerly C9DC.c; the file name is invented (R7).

#include "common.h"
#include "cdstg011/map_011_saint_centour.h"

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

    for ( i = 0; i < 3; i++ ) {
        tile = &mainIface->map->rects[i];
        tile->encounters = 0;
    }
}

/*
================
Map_PushTouchedActor

For a script, when the P-Glove (TOOL_P_GLOVE) hits an actor: the actor the leader touches is
pushed off (ACTF_PUSHED) the way the player faces
================
*/
void Map_PushTouchedActor( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F040);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F088);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F08C);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F164);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F168);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F18C);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F190);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F8FC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8014F900);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_80154594);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_80154598);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_8015459C);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_801545A0);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_801545DC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_801545E0);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_801545EC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_801545F4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_801545FC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_80154604);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_80154608);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_80154620);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/map_011_saint_centour", D_80154624);
