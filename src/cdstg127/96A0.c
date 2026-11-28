// 96A0.c -- BIN\CDSTG.BIN entry 127, the program of map 127; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg127/96A0.h"

INCLUDE_ASM("asm/cdstg127/nonmatchings/96A0", func_801586A0);

INCLUDE_ASM("asm/cdstg127/nonmatchings/96A0", func_801587B0);

INCLUDE_ASM("asm/cdstg127/nonmatchings/96A0", func_80158904);

INCLUDE_ASM("asm/cdstg127/nonmatchings/96A0", func_801589EC);

INCLUDE_ASM("asm/cdstg127/nonmatchings/96A0", func_80158A74);

INCLUDE_ASM("asm/cdstg127/nonmatchings/96A0", func_80158C14);

// the handlers main runs, by script argument
unkStageHandler_t D_801591C8[3] = {
    { func_801586A0, func_801587B0 },
    { func_80158904, func_801589EC },
    { func_80158A74, func_80158C14 },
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
        D_801591C8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801591C8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F040);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F088);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0D4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F200);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F204);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F4B0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F4B4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_8014F500);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151EE4);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151EE8);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151EEC);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151EF0);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151F44);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151F48);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151F4C);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151F64);

INCLUDE_RODATA("asm/cdstg127/nonmatchings/96A0", D_80151F68);
