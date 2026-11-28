// D6A0.c -- BIN\CDSTG.BIN entry 70, the program of map 70; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg070/D6A0.h"

INCLUDE_ASM("asm/cdstg070/nonmatchings/D6A0", func_8015C6A0);

INCLUDE_ASM("asm/cdstg070/nonmatchings/D6A0", func_8015C7FC);

// the handlers main runs, by script argument
unkStageHandler_t D_8015CC74[1] = {
    { func_8015C6A0, func_8015C7FC },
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
        D_8015CC74[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015CC74[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F040);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F088);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F210);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F214);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F218);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F26C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F270);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F39C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014F3A0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FA2C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FA30);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FBBC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8014FBC0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151354);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151358);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015135C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151360);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151384);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151388);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513C0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513CC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513D8);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513E4);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513F0);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_801513FC);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151408);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151414);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151420);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015142C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151438);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151444);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151450);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015145C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151468);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015146C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_8015148C);

INCLUDE_RODATA("asm/cdstg070/nonmatchings/D6A0", D_80151490);
