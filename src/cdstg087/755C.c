// 755C.c -- BIN\CDSTG.BIN entry 87, the program of map 87; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg087/755C.h"

INCLUDE_ASM("asm/cdstg087/nonmatchings/755C", func_8015655C);

INCLUDE_ASM("asm/cdstg087/nonmatchings/755C", func_8015664C);

/*
================
func_80156768

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156768( s32 kind )
{
    s32 n;
    s32 i;

    n = D_8015F634->unk_28;
    for ( i = 0; i < n; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == kind ) {
            break;
        }
    }
    return i;
}

INCLUDE_ASM("asm/cdstg087/nonmatchings/755C", func_801567C4);

INCLUDE_ASM("asm/cdstg087/nonmatchings/755C", func_80156900);

// the handlers main runs, by script argument
unkStageHandler_t D_80156D00[2] = {
    { func_8015655C, func_8015664C },
    { func_801567C4, func_80156900 },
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
        D_80156D00[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156D00[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F040);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F088);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F10C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F110);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F114);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F138);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F13C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F260);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F264);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F308);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8014F30C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503F0);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503F4);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503F8);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_801503FC);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150420);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150424);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150428);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_8015043C);

INCLUDE_RODATA("asm/cdstg087/nonmatchings/755C", D_80150440);
