// map_004_adlehyde.c -- the program of map 4, Adlehyde; BIN\CDSTG.BIN entry 4. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xF450 of the program, formerly F450.c; the file name is invented (R7).

#include "common.h"
#include "cdstg004/map_004_adlehyde.h"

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
Map_ReleaseActors

Every actor of kind 0x30: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x30 ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
Map_KeepLeaderPlace

For a script: keeps the party leader's place, for Map_RestoreLeaderPlace; 1 once it is past z
1200, else 0
================
*/
s32 Map_KeepLeaderPlace( void )
{
    keptLeaderX = mainIface->gameState->leader->body.x;
    keptLeaderZ = mainIface->gameState->leader->body.z;
    return keptLeaderZ > 1200;
}

/*
================
Map_RestoreLeaderPlace

For a script: puts the party leader back at the place Map_KeepLeaderPlace kept
================
*/
void Map_RestoreLeaderPlace( void )
{
    mainIface->gameState->leader->body.x = keptLeaderX;
    mainIface->gameState->leader->body.z = keptLeaderZ;
}

/*
================
Map_TeachAllForces

Gives the three characters all four Force commands; no caller
================
*/
void Map_TeachAllForces( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        mainIface->gameState->forces[i].known = 15;
    }
}

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F040);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F088);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F08C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8015005C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80150060);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_801501A4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_801501AC);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_801501B0);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8015701C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157020);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157024);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157028);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157074);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157078);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_8015707C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157094);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/map_004_adlehyde", D_80157098);
