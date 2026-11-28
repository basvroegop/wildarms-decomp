// 9B60.c -- BIN\CDSTG.BIN entry 46, the program of map 46; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg046/9B60.h"

/*
================
func_80158B60

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80158B60( s32 kind )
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
func_80158BBC

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_80158BBC( void )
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
        id = func_80158B60( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_80158C74
================
*/
void func_80158C74( void )
{
    D_8015F634->unk_60 = 0x10040001;
}

/*
================
func_80158C8C
================
*/
void func_80158C8C( void )
{
    D_8015F634->unk_60 = 0x10000000;
}

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80158CA0);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80158EAC);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_8015926C);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80159334);

/*
================
func_801594B4

1 once the actor's animation has played its entry to the end, or is stopped; else 0
================
*/
s32 func_801594B4( UnkActor_8003ADE8 *actor )
{
    unkActorAnimEntry_t *entry;
    s32 done;

    done = 0;
    entry = &actor->unk_C.unk_0[actor->unk_C.unk_14];
    if ( ( actor->unk_C.unk_18 == 0 && actor->unk_C.unk_1A + 1 >= entry->unk_0 )
         || actor->unk_C.unk_18 == 0x8000 ) {
        done = 1;
    }
    return done;
}

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80159500);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80159CC4);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_80159DE0);

// the handlers main runs, by script argument
unkStageHandler_t D_8015A5CC[4] = {
    { func_80158CA0, func_80158EAC },
    { func_8015926C, func_80159334 },
    { NULL, func_80159500 },
    { func_80159CC4, func_80159DE0 },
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
        D_8015A5CC[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015A5CC[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A5CC[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_8015A070);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_8015A104);

INCLUDE_ASM("asm/cdstg046/nonmatchings/9B60", func_8015A198);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F040);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F088);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F08C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F348);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F34C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F358);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F35C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F520);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F524);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F658);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014F65C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FE60);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FE64);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FF48);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FFD8);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8014FFDC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_8015166C);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151670);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151674);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151678);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_801516AC);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_801516B0);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151718);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151724);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151738);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151864);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151868);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151880);

INCLUDE_RODATA("asm/cdstg046/nonmatchings/9B60", D_80151884);
