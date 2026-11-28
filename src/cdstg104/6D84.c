// 6D84.c -- BIN\CDSTG.BIN entry 104, the program of map 104; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg104/6D84.h"

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80155D84);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80155DD0);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156118);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_801561C8);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156434);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_801565B8);

INCLUDE_ASM("asm/cdstg104/nonmatchings/6D84", func_80156688);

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
        D_80156AA8[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156AA8[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F040);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F088);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F08C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F20C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F210);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F26C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_8014F270);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A44);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A48);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A4C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A50);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A54);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A58);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A5C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A6C);

INCLUDE_RODATA("asm/cdstg104/nonmatchings/6D84", D_80150A70);
