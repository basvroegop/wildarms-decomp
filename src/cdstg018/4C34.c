// 4C34.c -- BIN\CDSTG.BIN entry 18, the program of map 18; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg018/4C34.h"

/*
================
func_80153C34
================
*/
void func_80153C34( void )
{
    D_8015F634->unk_60 = 0x4004000A;
}

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80153C4C);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80153DF0);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_8015407C);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_801542FC);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_801545D0);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_801547D8);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154AB8);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154C40);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154F1C);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80154FD4);

/*
================
func_801552A0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801552A0( s32 kind )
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

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_801552FC);

INCLUDE_ASM("asm/cdstg018/nonmatchings/4C34", func_80155420);

// the handlers main runs, by script argument
unkStageHandler_t D_801558F4[4] = {
    { func_80153C4C, func_80153DF0 },
    { func_8015407C, func_801542FC },
    { func_80154AB8, func_80154FD4 },
    { func_801552FC, func_80155420 },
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
        D_801558F4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801558F4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F040);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F088);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F08C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F314);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F318);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F31C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F370);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F374);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F9D0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F9D4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015100C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151010);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151014);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151018);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015107C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151080);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151084);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151098);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015109C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80153C1C);
