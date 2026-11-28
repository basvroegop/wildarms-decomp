// 77F8.c -- BIN\CDSTG.BIN entry 102, the program of map 102; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg102/77F8.h"

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_801567F8);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156A80);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156BD0);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156C98);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156D88);

INCLUDE_ASM("asm/cdstg102/nonmatchings/77F8", func_80156FE8);

// the handlers main runs, by script argument
unkStageHandler_t D_80157A20[2] = {
    { func_801567F8, func_80156A80 },
    { func_80156D88, func_80156FE8 },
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
        D_80157A20[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157A20[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F040);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F088);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F2D8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F3FC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F400);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F838);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F83C);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8B4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514B8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514BC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C4);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514C8);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514CC);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514D0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E0);

INCLUDE_RODATA("asm/cdstg102/nonmatchings/77F8", D_801514E4);
