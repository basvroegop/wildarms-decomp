// 9354.c -- BIN\CDSTG.BIN entry 100, the program of map 100; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg100/9354.h"

INCLUDE_ASM("asm/cdstg100/nonmatchings/9354", func_80158354);

INCLUDE_ASM("asm/cdstg100/nonmatchings/9354", func_801584F4);

INCLUDE_ASM("asm/cdstg100/nonmatchings/9354", func_80158760);

INCLUDE_ASM("asm/cdstg100/nonmatchings/9354", func_80158848);

// the handlers main runs, by script argument
unkStageHandler_t D_80158C18[2] = {
    { func_80158354, func_801584F4 },
    { func_80158760, func_80158848 },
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
        D_80158C18[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158C18[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F040);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F088);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F08C);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F200);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F204);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F410);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_8014F414);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AF0);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AF4);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AF8);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150AFC);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B50);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B54);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B58);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B70);

INCLUDE_RODATA("asm/cdstg100/nonmatchings/9354", D_80150B74);
