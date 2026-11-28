// C9DC.c -- BIN\CDSTG.BIN entry 11, the program of map 11; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include "cdstg011/C9DC.h"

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
func_8015B9FC
================
*/
void func_8015B9FC( void )
{
    unk8012D134_t *tile;
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        tile = &D_8015F634->unk_48->unk_2C[i];
        tile->unk_19 = 0;
    }
}

/*
================
func_8015BA3C

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015BA3C( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F040);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F088);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F164);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F168);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F18C);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F190);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F8FC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8014F900);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_80154594);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_80154598);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_8015459C);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_801545A0);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_801545DC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_801545E0);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_801545EC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_801545F4);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_801545FC);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_80154604);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_80154608);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_80154620);

INCLUDE_RODATA("asm/cdstg011/nonmatchings/C9DC", D_80154624);
