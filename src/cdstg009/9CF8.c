// 9CF8.c -- BIN\CDSTG.BIN entry 9, the program of map 9; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg009/9CF8.h"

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
func_80158D18

Every actor of kind 0x35: its unk_64 to 0
================
*/
void func_80158D18( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x35 ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

/*
================
func_80158D90

Every actor of kind 0x40: its unk_64 to 0
================
*/
void func_80158D90( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x40 ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

/*
================
func_80158E08

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_80158E08( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F040);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F088);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F118);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F11C);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F190);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F194);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F7A8);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F7AC);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8014F838);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_80154530);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_80154534);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_80154538);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_8015453C);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_80154580);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_80154584);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_80154588);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_801545A0);

INCLUDE_RODATA("asm/cdstg009/nonmatchings/9CF8", D_801545A4);
