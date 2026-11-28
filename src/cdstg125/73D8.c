// 73D8.c -- BIN\CDSTG.BIN entry 125, the program of map 125; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg125/73D8.h"

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801563D8);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801564C4);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80156610);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801566B8);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801566D4);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_801567C0);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80156860);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80156C2C);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_8015724C);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_80157298);

INCLUDE_ASM("asm/cdstg125/nonmatchings/73D8", func_8015750C);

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
        D_801578A0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801578A0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F040);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F088);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F214);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F218);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F34C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8014F350);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151888);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8015188C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151890);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151894);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151920);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151924);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151928);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_8015193C);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_80151940);

INCLUDE_RODATA("asm/cdstg125/nonmatchings/73D8", D_801563C0);
