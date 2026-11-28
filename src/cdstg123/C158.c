// C158.c -- BIN\CDSTG.BIN entry 123, the program of map 123; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg123/C158.h"

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B158);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B1D0);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B52C);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B574);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B8FC);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015B9CC);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015BABC);

INCLUDE_ASM("asm/cdstg123/nonmatchings/C158", func_8015BB08);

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
        D_8015C0FC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C0FC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F040);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F088);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F08C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F314);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F318);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F31C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F3C0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F500);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014F504);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014FC0C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014FC10);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8014FCD8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527B8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527BC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527C0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801527C4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152820);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152824);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152884);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_80152894);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528B0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528CC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528DC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801528EC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529D8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529DC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529F8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_801529FC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/C158", D_8015B120);
