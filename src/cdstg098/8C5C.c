// 8C5C.c -- BIN\CDSTG.BIN entry 98, the program of map 98; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg098/8C5C.h"

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80157C5C);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80157D4C);

/*
================
func_80157E68

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80157E68( s32 kind )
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

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80157EC4);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80157F7C);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80158028);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80158244);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80158398);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_8015846C);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_8015861C);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80158738);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_801588EC);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80158F0C);

INCLUDE_ASM("asm/cdstg098/nonmatchings/8C5C", func_80158FC8);

// the handlers main runs, by script argument
unkStageHandler_t D_80159678[6] = {
    { func_80157C5C, func_80157D4C },
    { func_80157EC4, func_80157F7C },
    { func_80158028, func_80158244 },
    { func_80158398, func_8015846C },
    { func_80158738, func_801588EC },
    { func_80158F0C, func_80158FC8 },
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
        D_80159678[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80159678[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F040);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F088);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F128);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F12C);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F130);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F154);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F158);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F284);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F288);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F480);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F484);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_8014F4BC);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151AC8);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151ACC);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151AD0);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151AD4);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151B10);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151B14);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151B18);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151B2C);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80151B30);

INCLUDE_RODATA("asm/cdstg098/nonmatchings/8C5C", D_80157C4C);
