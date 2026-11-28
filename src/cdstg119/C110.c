// C110.c -- BIN\CDSTG.BIN entry 119, the program of map 119; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg119/C110.h"

/*
================
func_8015B110
================
*/
s32 func_8015B110( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

INCLUDE_ASM("asm/cdstg119/nonmatchings/C110", func_8015B138);

/*
================
func_8015B194

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015B194( s32 kind )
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
func_8015B1F0

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015B1F0( void )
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
        id = func_8015B194( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_8015B2A8

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_8015B2A8( void )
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
        id = func_8015B194( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

/*
================
func_8015B360

Which of three areas the party leader stands in (1..3), 0 for none
================
*/
s32 func_8015B360( void )
{
    unk80133EBC_t *leader;
    s32 x;
    s32 z;
    s32 area;

    leader = D_8015F634->unk_18->unk_408;
    x = leader->unk_0.unk_4;
    z = leader->unk_0.unk_8;
    area = 0;
    if ( x >= 0x849 && x <= 0x867 && z >= 0x3F1 && z <= 0x41F ) {
        area = 1;
    } else if ( x >= 0x899 && x <= 0x8B7 && z >= 0x3F1 && z <= 0x41F ) {
        area = 2;
    } else if ( x >= 0x861 && x <= 0x89F && z >= 0x419 && z <= 0x437 ) {
        area = 3;
    }
    return area;
}

/*
================
func_8015B3FC

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_8015B3FC( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015B444

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_8015B444( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_8015B3FC( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_8015B194( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

INCLUDE_ASM("asm/cdstg119/nonmatchings/C110", func_8015B4D0);

INCLUDE_ASM("asm/cdstg119/nonmatchings/C110", func_8015B630);

INCLUDE_ASM("asm/cdstg119/nonmatchings/C110", func_8015B7F0);

/*
================
func_8015B900
================
*/
s32 func_8015B900( void )
{
    return D_8015F634->unk_18->unk_474 < 0x29D;
}

/*
================
func_8015B920

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_8015B920( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015BF00;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = id;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_8015B968
================
*/
void func_8015B968( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015BEC0[2] = {
    { func_8015B4D0, func_8015B630 },
    { func_8015B920, func_8015B968 },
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
        D_8015BEC0[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015BEC0[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015BA30
================
*/
s32 func_8015BA30( void )
{
    return 0;
}

/*
================
func_8015BA38

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015BA38( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015BAA4

Every actor of kind 0x47: its unk_64 to 0
================
*/
void func_8015BAA4( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x47 ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F040);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F088);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F08C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F78C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F790);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801506C0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801506C4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80150A70);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80150A74);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156410);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156414);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156418);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8015641C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156488);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8015648C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801564DC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801564E8);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801564F4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156518);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156528);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156534);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156540);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8015654C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156558);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156568);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156574);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_80156580);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_8015658C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801565A0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801565A4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801565B8);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/C110", D_801565BC);
