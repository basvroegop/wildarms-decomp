// map_009_port_timney.c -- the program of map 9, Port Timney; BIN\CDSTG.BIN entry 9. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0x9CF8 of the program, formerly 9CF8.c; the file name is invented (R7).

#include "common.h"
#include "cdstg009/map_009_port_timney.h"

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
Map_ReleaseActors35

Every actor of kind 0x35: is let go (held 0)
================
*/
void Map_ReleaseActors35( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x35 ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
Map_ReleaseActors40

Every actor of kind 0x40: is let go (held 0)
================
*/
void Map_ReleaseActors40( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x40 ) {
            mainIface->actors[i].held = 0;
        }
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

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F040);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F088);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F08C);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F118);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F11C);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F190);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F194);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F7A8);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F7AC);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8014F838);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_80154530);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_80154534);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_80154538);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_8015453C);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_80154580);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_80154584);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_80154588);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_801545A0);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/map_009_port_timney", D_801545A4);
