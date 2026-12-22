// AF4C.c -- BIN\CDSTG.BIN entry 54, the program of map 54; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg054/AF4C.h"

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

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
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

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F040);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F088);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F200);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F36C);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F370);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F4B4);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014F4B8);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014FA00);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_8014FA04);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151AA4);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151AA8);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151AAC);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151AB0);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151B04);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151B08);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151B3C);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151B48);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151BE0);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151BE4);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151C00);

INCLUDE_RODATA("asm/cdstg054/nonmatchings/AF4C", D_80151C04);
