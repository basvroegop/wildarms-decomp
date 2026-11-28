// 3C94.c -- BIN\CDSTG.BIN entry 77, the program of map 77; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg077/3C94.h"

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80152C94);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80152F1C);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153074);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153170);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153258);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153328);

/*
================
func_801533C0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801533C0( s32 kind )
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

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_8015341C);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153558);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153644);

INCLUDE_ASM("asm/cdstg077/nonmatchings/3C94", func_80153718);

// the handlers main runs, by script argument
unkStageHandler_t D_80153B7C[5] = {
    { func_80152C94, func_80152F1C },
    { func_80153074, func_80153170 },
    { func_80153258, func_80153328 },
    { func_8015341C, func_80153558 },
    { func_80153644, func_80153718 },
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
        D_80153B7C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80153B7C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F040);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F088);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F08C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0FC);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F150);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F154);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F278);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F27C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F7F8);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F7FC);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F898);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151040);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151044);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151048);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8015104C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151058);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8015105C);
