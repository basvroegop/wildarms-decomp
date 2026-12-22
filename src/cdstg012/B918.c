// B918.c -- BIN\CDSTG.BIN entry 12, the program of map 12; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg012/B918.h"

/*
================
func_8015A918
================
*/
void func_8015A918( void )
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
func_8015A950

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015A950( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}

/*
================
func_8015A9BC
================
*/
void func_8015A9BC( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x2;
}

/*
================
func_8015A9D4
================
*/
void func_8015A9D4( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND;
}

/*
================
func_8015A9E8
================
*/
void func_8015A9E8( void )
{
    mainIface->gameState->forces[1].known |= 4;
}

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F040);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F090);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F094);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F0A8);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F0AC);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F144);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F148);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F25C);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F260);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F384);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F388);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F850);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F854);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8014F8DC);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_801535D8);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_801535DC);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_801535E0);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_801535E4);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_80153628);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8015362C);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_80153630);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_80153648);

INCLUDE_RODATA("asm/cdstg012/nonmatchings/B918", D_8015364C);
