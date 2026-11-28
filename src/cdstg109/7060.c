// 7060.c -- BIN\CDSTG.BIN entry 109, the program of map 109; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg109/7060.h"

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156060);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156150);

/*
================
func_8015626C

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015626C( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_801562C8);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156380);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_8015642C);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156648);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_8015679C);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156870);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156A20);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156B3C);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80156CF0);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_80157310);

INCLUDE_ASM("asm/cdstg109/nonmatchings/7060", func_801573CC);

// the handlers main runs, by script argument
unkStageHandler_t D_80157A7C[6] = {
    { func_80156060, func_80156150 },
    { func_801562C8, func_80156380 },
    { func_8015642C, func_80156648 },
    { func_8015679C, func_80156870 },
    { func_80156B3C, func_80156CF0 },
    { func_80157310, func_801573CC },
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
        D_80157A7C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157A7C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F040);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F088);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F08C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F128);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F12C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F130);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F154);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F158);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F284);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F288);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F480);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F484);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_8014F4BC);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151AC8);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151ACC);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151AD0);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151AD4);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B10);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B14);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B18);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B2C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80151B30);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/7060", D_80156050);
