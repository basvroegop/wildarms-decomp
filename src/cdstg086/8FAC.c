// 8FAC.c -- BIN\CDSTG.BIN entry 86, the program of map 86; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg086/8FAC.h"

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80157FAC);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80157FC4);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_8015807C);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_8015817C);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158238);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158338);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158384);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158550);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_801585C8);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_80158614);

INCLUDE_ASM("asm/cdstg086/nonmatchings/8FAC", func_801587AC);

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
        D_80158AEC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80158AEC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F040);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F088);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F08C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F1FC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F200);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F38C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F390);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_8014F3BC);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D70);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D74);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D78);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150D7C);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E00);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E04);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E08);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E20);

INCLUDE_RODATA("asm/cdstg086/nonmatchings/8FAC", D_80150E24);
