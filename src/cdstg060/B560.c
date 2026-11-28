// B560.c -- BIN\CDSTG.BIN entry 60, the program of map 60; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg060/B560.h"

INCLUDE_ASM("asm/cdstg060/nonmatchings/B560", func_8015A560);

INCLUDE_ASM("asm/cdstg060/nonmatchings/B560", func_8015A68C);

// the handlers main runs, by script argument
unkStageHandler_t D_8015AC88[1] = {
    { func_8015A560, func_8015A68C },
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
        D_8015AC88[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015AC88[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015A9F8
================
*/
s16 func_8015A9F8( void )
{
    return D_8015F634->unk_18->unk_410->unk_0;
}

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F040);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F088);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F08C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F278);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F27C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F280);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F284);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F288);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F3B4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014F3B8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014FA54);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014FA58);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8014FB14);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152460);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152464);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152468);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015246C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801524B0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801524B4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801524FC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152508);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152514);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152520);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015252C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152538);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152544);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152550);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015255C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152568);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152574);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152580);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_8015258C);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_80152598);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525A4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525B0);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525BC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525C8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525D8);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525DC);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525F4);

INCLUDE_RODATA("asm/cdstg060/nonmatchings/B560", D_801525F8);
