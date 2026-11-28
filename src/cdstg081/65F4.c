// 65F4.c -- BIN\CDSTG.BIN entry 81, the program of map 81; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg081/65F4.h"

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_801555F4);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_801556B0);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_80155798);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_8015586C);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_801558C0);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_80155AEC);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_80155B48);

INCLUDE_ASM("asm/cdstg081/nonmatchings/65F4", func_80155D30);

// the handlers main runs, by script argument
unkStageHandler_t D_801560C0[4] = {
    { func_801555F4, func_801556B0 },
    { func_8015586C, func_801558C0 },
    { func_80155AEC, func_80155B48 },
    { NULL, func_80155D30 },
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
        D_801560C0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801560C0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F040);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F088);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F32C);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_8014F330);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B18);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B1C);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B20);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B24);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B70);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B74);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B78);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B8C);

INCLUDE_RODATA("asm/cdstg081/nonmatchings/65F4", D_80150B90);
