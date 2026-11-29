// F450.c -- BIN\CDSTG.BIN entry 4, the program of map 4; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg004/F450.h"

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
func_8015E470

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015E470( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015E4DC

Every actor of kind 0x30: its unk_64 to 0
================
*/
void func_8015E4DC( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x30 ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

/*
================
func_8015E554

Keeps the party leader's place in D_8015F2B4 / D_8015F2B8: 1 once it is past z 1200, else 0
================
*/
s32 func_8015E554( void )
{
    D_8015F2B4 = D_8015F634->unk_18->unk_408->unk_0.unk_4;
    D_8015F2B8 = D_8015F634->unk_18->unk_408->unk_0.unk_8;
    return D_8015F2B8 > 1200;
}

/*
================
func_8015E598
================
*/
void func_8015E598( void )
{
    D_8015F634->unk_18->unk_408->unk_0.unk_4 = D_8015F2B4;
    D_8015F634->unk_18->unk_408->unk_0.unk_8 = D_8015F2B8;
}

/*
================
func_8015E5DC
================
*/
void func_8015E5DC( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        D_8015F634->unk_18->unk_414[i].unk_0 = 15;
    }
}

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F040);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F088);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F08C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8015005C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80150060);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_801501A4);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_801501AC);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_801501B0);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8015701C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157020);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157024);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157028);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157074);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157078);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_8015707C);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157094);

INCLUDE_RODATA("asm/cdstg004/nonmatchings/F450", D_80157098);
