// 49C0.c -- BIN\CDSTG.BIN entry 68, the program of map 68; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg068/49C0.h"

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_801539C0);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_801539D8);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153A90);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153B90);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153C4C);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153D4C);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153D98);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153F64);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80153FDC);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_80154028);

INCLUDE_ASM("asm/cdstg068/nonmatchings/49C0", func_801541C0);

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
        D_80154500[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80154500[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F040);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F088);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F200);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F38C);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F390);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_8014F3BC);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D70);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D74);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D78);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150D7C);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E00);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E04);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E08);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E18);

INCLUDE_RODATA("asm/cdstg068/nonmatchings/49C0", D_80150E1C);
