// A89C.c -- BIN\CDSTG.BIN entry 47, the program of map 47; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg047/A89C.h"

/*
================
func_8015989C

Makes the party leader touch the first actor of kind 0x5C (unk_28 and unk_2A: 1 + its index)
================
*/
void func_8015989C( void )
{
    UnkActor_8003ADE8   *actor;
    s32                 n;
    s32                 i;

    n = D_8015F634->unk_28;
    actor = D_8015F634->unk_2C;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->unk_4->unk_A == 0x5C ) {
            break;
        }
    }
    D_8015F634->unk_18->unk_408->unk_28 = D_8015F634->unk_18->unk_408->unk_2A = i + 1;
}

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159918);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159A7C);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159BD8);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159D00);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_80159F5C);

INCLUDE_ASM("asm/cdstg047/nonmatchings/A89C", func_8015A268);

// the handlers main runs, by script argument
unkStageHandler_t D_8015AACC[3] = {
    { func_80159918, func_80159A7C },
    { func_80159BD8, func_80159D00 },
    { func_80159F5C, func_8015A268 },
};

/*
================
main

The program's entry, run by main's Exec with argc n: n > 0 runs the init handler of entry n - 1;
n = 0 the update handler of the entry the record WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc != 0 ) {
        D_8015AACC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015AACC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015A7F4

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015A7F4( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F040);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F088);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F260);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F264);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F268);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F44C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F450);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F57C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014F580);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014FCAC);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014FCB0);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8014FD7C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151778);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8015177C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151780);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151784);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_801517B8);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_801517BC);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151800);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151810);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151820);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151830);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8015187C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151898);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_801518F4);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151904);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151908);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151920);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_80151924);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/A89C", D_8015988C);
