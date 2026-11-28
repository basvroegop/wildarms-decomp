// 4C58.c -- BIN\CDSTG.BIN entry 76, the program of map 76; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg076/4C58.h"

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80153C58);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80153D38);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80153DDC);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_801540C0);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154358);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_8015439C);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_8015448C);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_801545F0);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154958);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154A5C);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154C08);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154CE4);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154DDC);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154F04);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_801550F4);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_801551A0);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155270);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155420);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155698);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155778);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_801558B4);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_8015596C);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155AA4);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155B8C);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155C70);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155D5C);

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80155EDC);

// the handlers main runs, by script argument
unkStageHandler_t D_80156668[12] = {
    { func_80153C58, func_80153D38 },
    { func_80153DDC, func_801540C0 },
    { func_8015448C, func_801545F0 },
    { func_80154958, func_80154A5C },
    { func_80154C08, func_80154CE4 },
    { func_80154DDC, func_80154F04 },
    { func_80154DDC, func_80154F04 },
    { func_801550F4, func_801551A0 },
    { func_80155270, func_80155420 },
    { func_80155778, func_801558B4 },
    { func_80155AA4, func_80155B8C },
    { func_80155D5C, func_80155EDC },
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
        D_80156668[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156668[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F040);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F088);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F08C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F128);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F12C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F130);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F1D4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F1D8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F304);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F308);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F658);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F65C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151EC0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151EC4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151EC8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151ECC);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FD0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FD4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FD8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FE4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FE8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80153C20);
