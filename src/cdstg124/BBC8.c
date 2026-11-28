// BBC8.c -- BIN\CDSTG.BIN entry 124, the program of map 124; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg124/BBC8.h"

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015ABC8);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015AC94);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015AD04);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015AE44);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015AF2C);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015AF9C);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B0DC);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B264);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B378);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B44C);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B688);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B70C);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B958);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015B9A4);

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
        D_8015BDF8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BDF8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015BACC);

INCLUDE_ASM("asm/cdstg124/nonmatchings/BBC8", func_8015BB58);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F040);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F088);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F450);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F454);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F588);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014F58C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014FC28);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014FC2C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8014FCE8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526F0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526F4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526F8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801526FC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_80152778);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015277C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801527CC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015281C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015282C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015283C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_8015284C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528B8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528D4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528F0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_801528F4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_80152910);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/BBC8", D_80152914);
