// 9510.c -- BIN\CDSTG.BIN entry 62, the program of map 62; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg062/9510.h"

/*
================
func_80158510
================
*/
s32 func_80158510( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_80158538
================
*/
void func_80158538( void )
{
    D_8015F634->unk_18->unk_414[2].unk_0 |= 8;
}

/*
================
func_80158560

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80158560( s32 kind )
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

/*
================
func_801585BC

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_801585BC( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_80158560( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_80158674

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_80158674( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = D_8015F634->unk_44->unk_0[0].n;
    kind = D_8015F634->unk_44->unk_0[1].n;
    lo = D_8015F634->unk_44->unk_0[2].n;
    hi = D_8015F634->unk_44->unk_0[3].n;
    for ( i = 0; i < n; i++ ) {
        id = func_80158560( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

INCLUDE_ASM("asm/cdstg062/nonmatchings/9510", func_8015872C);

INCLUDE_ASM("asm/cdstg062/nonmatchings/9510", func_801589A0);

INCLUDE_ASM("asm/cdstg062/nonmatchings/9510", func_80158DFC);

INCLUDE_ASM("asm/cdstg062/nonmatchings/9510", func_80159008);

INCLUDE_ASM("asm/cdstg062/nonmatchings/9510", func_80159470);

// the handlers main runs, by script argument
unkStageHandler_t D_801598EC[2] = {
    { func_8015872C, func_801589A0 },
    { NULL, func_80159470 },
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
        D_801598EC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_801598EC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801598EC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F040);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F088);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F08C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F22C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F230);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F234);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F370);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F374);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014FB90);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014FB94);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_8014FC58);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A20);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A24);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A28);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A2C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A40);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A44);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A80);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A8C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151A98);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AA4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AB0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151ABC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AC8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AD4);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AE0);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AEC);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151AF8);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B04);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B10);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B1C);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B28);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B34);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B38);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B50);

INCLUDE_RODATA("asm/cdstg062/nonmatchings/9510", D_80151B54);
