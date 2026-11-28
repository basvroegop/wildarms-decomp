// 79A4.c -- BIN\CDSTG.BIN entry 96, the program of map 96; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg096/79A4.h"

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_801569A4);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156A00);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156C24);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156C9C);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156D70);

/*
================
func_80156EF4

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80156EF4( s32 kind )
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

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156F50);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156F94);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80156FFC);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_8015724C);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_80157384);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_801573E0);

INCLUDE_ASM("asm/cdstg096/nonmatchings/79A4", func_801575C8);

// the handlers main runs, by script argument
unkStageHandler_t D_80157958[7] = {
    { func_801569A4, func_80156A00 },
    { NULL, func_80156C24 },
    { func_80156C9C, func_80156D70 },
    { func_80156F94, func_80156FFC },
    { NULL, func_8015724C },
    { func_80157384, func_801573E0 },
    { NULL, func_801575C8 },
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
        D_80157958[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157958[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F040);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F088);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F08C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F500);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_8014F504);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F0);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F4);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509F8);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_801509FC);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A50);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A54);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A58);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A6C);

INCLUDE_RODATA("asm/cdstg096/nonmatchings/79A4", D_80150A70);
