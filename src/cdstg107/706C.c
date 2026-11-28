// 706C.c -- BIN\CDSTG.BIN entry 107, the program of map 107; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg107/706C.h"

INCLUDE_ASM("asm/cdstg107/nonmatchings/706C", func_8015606C);

INCLUDE_ASM("asm/cdstg107/nonmatchings/706C", func_801561B0);

INCLUDE_ASM("asm/cdstg107/nonmatchings/706C", func_801562EC);

INCLUDE_ASM("asm/cdstg107/nonmatchings/706C", func_801565C4);

INCLUDE_ASM("asm/cdstg107/nonmatchings/706C", func_801567B8);

// the handlers main runs, by script argument
unkStageHandler_t D_80156C48[2] = {
    { func_801561B0, func_801562EC },
    { func_801565C4, func_801567B8 },
};

/*
================
main

The program's entry, run with argc n: n < 0 runs the update handler of entry -n - 1 with -n;
n > 0 the init handler of entry n - 1; n = 0 the update handler of the entry the record
WILDARMS.EXE runs the program for names
================
*/
int main( int argc, char **argv )
{
    unk800D2D38_t *rec;

    if ( argc < 0 ) {
        D_80156C48[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_80156C48[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156C48[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F040);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F088);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F230);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F234);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_801500F8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_801500FC);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150100);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150104);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150118);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8015011C);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150120);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150134);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150138);
