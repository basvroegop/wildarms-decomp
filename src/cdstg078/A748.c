// A748.c -- BIN\CDSTG.BIN entry 78, the program of map 78; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg078/A748.h"

INCLUDE_ASM("asm/cdstg078/nonmatchings/A748", func_80159748);

INCLUDE_ASM("asm/cdstg078/nonmatchings/A748", func_80159858);

INCLUDE_ASM("asm/cdstg078/nonmatchings/A748", func_801599AC);

INCLUDE_ASM("asm/cdstg078/nonmatchings/A748", func_80159A94);

INCLUDE_ASM("asm/cdstg078/nonmatchings/A748", func_80159B1C);

INCLUDE_ASM("asm/cdstg078/nonmatchings/A748", func_80159CBC);

// the handlers main runs, by script argument
unkStageHandler_t D_8015A270[3] = {
    { func_80159748, func_80159858 },
    { func_801599AC, func_80159A94 },
    { func_80159B1C, func_80159CBC },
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
        D_8015A270[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A270[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F040);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F088);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F08C);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F200);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F204);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F4B0);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F4B4);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_8014F500);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151EE4);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151EE8);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151EEC);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151EF0);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151F44);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151F48);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151F4C);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151F64);

INCLUDE_RODATA("asm/cdstg078/nonmatchings/A748", D_80151F68);
