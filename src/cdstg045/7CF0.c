// 7CF0.c -- BIN\CDSTG.BIN entry 45, the program of map 45; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg045/7CF0.h"

/*
================
func_80156CF0
================
*/
s32 func_80156CF0( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

INCLUDE_ASM("asm/cdstg045/nonmatchings/7CF0", func_80156D18);

INCLUDE_ASM("asm/cdstg045/nonmatchings/7CF0", func_80156DF8);

INCLUDE_ASM("asm/cdstg045/nonmatchings/7CF0", func_80156EA8);

INCLUDE_ASM("asm/cdstg045/nonmatchings/7CF0", func_80157140);

// the handlers main runs, by script argument
unkStageHandler_t D_80157644[2] = {
    { func_80156D18, func_80156DF8 },
    { func_80156EA8, func_80157140 },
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
        D_80157644[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80157644[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_801573B0
================
*/
void func_801573B0( void )
{
    D_8015F634->unk_60 = 0x20040002;
}

/*
================
func_801573C8
================
*/
void func_801573C8( void )
{
    D_8015F634->unk_60 = 0x20000000;
}

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F040);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F088);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1B4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F1B8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F2EC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F2F0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F6E0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F6E4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_8014F754);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_801509F8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_801509FC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A00);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A04);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A38);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A3C);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150A64);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150AE8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150AF4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150AF8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150B10);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80150B14);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/7CF0", D_80156CE0);
