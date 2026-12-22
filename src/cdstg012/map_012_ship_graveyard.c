// map_012_ship_graveyard.c -- the program of map 12, Ship Graveyard; BIN\CDSTG.BIN entry 12.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xB918 of the program, formerly B918.c; the file name is invented (R7).

#include "common.h"
#include "cdstg012/map_012_ship_graveyard.h"

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 3
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0x3;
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

/*
================
Map_SetStepSound

For a script: the leader's steps sound with the map's sound 2
================
*/
void Map_SetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x2;
}

/*
================
Map_ResetStepSound

For a script: the leader's steps sound as usual again
================
*/
void Map_ResetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND;
}

/*
================
Map_TeachForce

For a script: teaches the party Jack's "Sonic Vision" (forceRecord_t.known)
================
*/
void Map_TeachForce( void )
{
    mainIface->gameState->forces[1].known |= 4;
}

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F040);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F090);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F094);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F0A8);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F0AC);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F144);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F148);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F25C);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F260);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F384);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F388);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F850);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F854);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8014F8DC);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_801535D8);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_801535DC);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_801535E0);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_801535E4);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_80153628);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8015362C);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_80153630);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_80153648);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/map_012_ship_graveyard", D_8015364C);
