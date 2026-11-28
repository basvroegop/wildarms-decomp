// CB3C.c -- BIN\CDSTG.BIN entry 17, the program of map 17; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg017/CB3C.h"

INCLUDE_ASM("asm/cdstg017/nonmatchings/CB3C", func_8015BB3C);

INCLUDE_ASM("asm/cdstg017/nonmatchings/CB3C", func_8015BC28);

// the handlers main runs, by script argument
unkStageHandler_t D_8015C0F0[1] = {
    { func_8015BB3C, func_8015BC28 },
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
        D_8015C0F0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C0F0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F040);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F088);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F210);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F214);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F218);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F3E4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014F3E8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014FBC8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014FBCC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_8014FCAC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C58);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C5C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C60);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C64);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152C80);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CBC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CC8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CD4);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CE0);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CEC);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152CF8);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D04);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D10);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D14);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D2C);

INCLUDE_RODATA("asm/cdstg017/nonmatchings/CB3C", D_80152D30);
