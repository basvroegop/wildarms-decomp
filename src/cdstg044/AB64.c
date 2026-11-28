// AB64.c -- BIN\CDSTG.BIN entry 44, the program of map 44; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg044/AB64.h"

/*
================
func_80159B64

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80159B64( s32 kind )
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
func_80159BC0

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_80159BC0( void )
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
        id = func_80159B64( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_80159C78);

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_80159EB0);

/*
================
func_8015A074
================
*/
s32 func_8015A074( void )
{
    return ( D_8015F634->unk_18->unk_408->unk_0.unk_0 & 0x81 ) == 1;
}

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_8015A0A8);

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_8015A34C);

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_8015A450);

INCLUDE_ASM("asm/cdstg044/nonmatchings/AB64", func_8015A570);

// the handlers main runs, by script argument
unkStageHandler_t D_8015A9F0[3] = {
    { func_80159C78, func_80159EB0 },
    { NULL, func_8015A0A8 },
    { func_8015A450, func_8015A570 },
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
        D_8015A9F0[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A9F0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A9F0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F040);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F088);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F08C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F260);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F264);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F268);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F35C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F360);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F494);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014F498);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014FC68);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8014FC6C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152358);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015235C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152360);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152364);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801523D8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801523DC);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152420);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152430);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152440);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152450);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152460);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152470);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152480);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015248C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152498);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524A8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524B4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524C0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524CC);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524D8);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524E4);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_801524F0);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152500);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152510);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152514);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_8015252C);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80152530);

INCLUDE_RODATA("asm/cdstg044/nonmatchings/AB64", D_80159B54);
