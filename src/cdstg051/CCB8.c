// CCB8.c -- BIN\CDSTG.BIN entry 51, the program of map 51; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg051/CCB8.h"

/*
================
func_8015BCB8

1 when the string of script variable 0 is the one D_8015C904 points at ("Metal Bird"), else 0
================
*/
s32 func_8015BCB8( void )
{
    char    *a;
    char    *b;
    s32     len;
    s32     i;

    // RULE-EXCEPTION: R30, i is the first string's length as well: retail keeps both in one
    // register, and a length of its own moves it
    a = D_8015F634->unk_44->unk_0[0].str;
    i = 0;
    while ( *a++ != '\0' ) {
        i++;
    }
    b = D_8015C904;
    len = 0;
    while ( *b++ != '\0' ) {
        len++;
    }
    if ( i != len ) {
        return 0;
    }
    a = D_8015F634->unk_44->unk_0[0].str;
    b = D_8015C904;
    for ( i = 0; i < len; i++ ) {
        if ( *b++ != *a++ ) {
            break;
        }
    }
    return i >= len;
}

/*
================
func_8015BD78

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015BD78( s32 kind )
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
func_8015BDD4

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_8015BDD4( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015BE1C

Sets flag 0x1E0 if the party leader touches an actor, then the animation entry of the first
actor of kind script variable 1 to -1
================
*/
void func_8015BE1C( void )
{
    UnkActor_8003ADE8 *actor;

    if ( D_8015F634->unk_18->unk_408->unk_28 != 0 ) {
        func_8015BDD4( 0x1E0 );
    }
    actor = &D_8015F634->unk_2C[func_8015BD78( D_8015F634->unk_44->unk_0[1].n )];
    actor->unk_4->unk_C = -1;
}

/*
================
func_8015BEA8

Every actor of kind 0x32: its unk_64 to 0
================
*/
void func_8015BEA8( void )
{
    s32 i;

    for ( i = 0; i < D_8015F634->unk_28; i++ ) {
        if ( D_8015F634->unk_2C[i].unk_4->unk_A == 0x32 ) {
            D_8015F634->unk_2C[i].unk_64 = 0;
        }
    }
}

INCLUDE_ASM("asm/cdstg051/nonmatchings/CCB8", func_8015BF20);

INCLUDE_ASM("asm/cdstg051/nonmatchings/CCB8", func_8015C084);

/*
================
func_8015C218

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_8015C218( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015CA20;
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
func_8015C260
================
*/
void func_8015C260( unk800D2D38_t *rec )
{
    D_8015F634->unk_60 = 0x02000000;
    rec->unk_4 = 0;
}

INCLUDE_ASM("asm/cdstg051/nonmatchings/CCB8", func_8015C278);

INCLUDE_ASM("asm/cdstg051/nonmatchings/CCB8", func_8015C334);

INCLUDE_ASM("asm/cdstg051/nonmatchings/CCB8", func_8015C540);

// the handlers main runs, by script argument
unkStageHandler_t D_8015C908[4] = {
    { func_8015BF20, func_8015C084 },
    { func_8015C218, func_8015C260 },
    { func_8015C278, func_8015C334 },
    { NULL, func_8015C540 },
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
        D_8015C908[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C908[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015C670
================
*/
void func_8015C670( void )
{
    D_8015F634->unk_60 = 0x20040001;
}

/*
================
func_8015C688
================
*/
void func_8015C688( void )
{
    D_8015F634->unk_60 = 0x20000000;
}

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F040);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F088);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F444);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F448);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F574);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014F578);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014FB3C);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014FB40);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8014FBE4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801514F4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801524B0);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801524B4);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801524B8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801524BC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801524F8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801524FC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_80152524);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_80152534);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_80152560);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_8015259C);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801525B8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801525BC);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801525D8);

INCLUDE_RODATA("asm/cdstg051/nonmatchings/CCB8", D_801525DC);
