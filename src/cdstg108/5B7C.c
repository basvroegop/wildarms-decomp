// 5B7C.c -- BIN\CDSTG.BIN entry 108, the program of map 108; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg108/5B7C.h"

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_80154B7C);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_80154C38);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_80154D20);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_80154DF4);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_80154E48);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_80155074);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_801550D0);

INCLUDE_ASM("asm/cdstg108/nonmatchings/5B7C", func_801552B8);

// the handlers main runs, by script argument
unkStageHandler_t D_80155648[4] = {
    { func_80154B7C, func_80154C38 },
    { func_80154DF4, func_80154E48 },
    { func_80155074, func_801550D0 },
    { NULL, func_801552B8 },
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
        D_80155648[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80155648[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F040);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F088);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F32C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_8014F330);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B18);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B1C);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B20);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B24);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B70);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B74);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B78);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B88);

INCLUDE_RODATA("asm/cdstg108/nonmatchings/5B7C", D_80150B8C);
