// AAD0.c -- BIN\CDSTG.BIN entry 66, the program of map 66; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg066/AAD0.h"

/*
================
func_80159AD0
================
*/
s32 func_80159AD0( void )
{
    return D_8015F634->unk_18->unk_410->unk_E0;
}

/*
================
func_80159AF8
================
*/
void func_80159AF8( void )
{
    D_8015F634->unk_18->unk_414[1].unk_0 |= 8;
}

/*
================
func_80159B20

Init handler: unless a record already runs handler 1, takes the first free record for handler
n and sets up both buffers' two semi-transparent shaded triangles (one corner 0xA0 0x88 0xB8,
the others 0x20 0 0x20) and their draw mode
================
*/
void func_80159B20( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G3         *poly;
    s32             i;
    s32             buf;

    rec = D_8015A480;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015A480;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setPolyG3 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 6 and no link,
            // and code 0x32 once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, retail counts the triangles in the record loop's
                // register (i is dead here: the loop returns after it)
                for ( i = 0; i < 2; i++ ) {
                    poly = &D_8015AEA0[buf][i];
                    poly->tag = 6 << 24;
                    setcode( poly, 0x32 );
                    setRGB0( poly, 0xA0, 0x88, 0xB8 );
                    setRGB1( poly, 0x20, 0, 0x20 );
                    setRGB2( poly, 0x20, 0, 0x20 );
                }
                setStgDrawMode( &D_8015AE88[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80159C44

Update handler of func_80159B20's record: unless main's flags 0x60000000, the buffer's two
triangles over the screen (the bright corners top left and bottom right) and their draw mode,
into entry 1 of the fourth ordering table
================
*/
void func_80159C44( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G3 *poly;
    s32     x;
    s32     y;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    poly = &D_8015AEA0[buf][0];
    setXY3( poly, x, y, x + 320, y, x, y + 240 );
    addPrim( ot, poly );
    poly = &D_8015AEA0[buf][1];
    setXY3( poly, x + 320, y + 240, x, y + 240, x + 320, y );
    addPrim( ot, poly );
    addPrim( ot, &D_8015AE88[buf] );
}

/*
================
func_80159D78

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_80159D78( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_80159DC0

Clears flag n of the game's flag words (D_80104570)
================
*/
void func_80159DC0( s32 n )
{
    D_8015F634->unk_40[n / 32] &= ~( 1 << ( n % 32 ) );
}

/*
================
func_80159E0C

Flag n of the game's flag words (D_80104570): -1 if set, else 0
================
*/
s32 func_80159E0C( s32 n )
{
    u32 flag;

    flag = D_8015F634->unk_40[n / 32] & ( 1 << ( n % 32 ) );
    return flag ? -1 : 0;
}

/*
================
func_80159E58

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_80159E58( s32 kind )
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
func_80159EB4

Puts id into the first free record of the map's 32 (unk_4 0), without an animation
================
*/
void func_80159EB4( s32 id )
{
    unk800D2D38_t *rec;
    s32 i;

    rec = D_8015A480;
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
func_80159EFC

Unless flag 0x271 is set: the first actor of kind 0x73, once its body has flag 0x80, to state 8,
and flag 0x271 on
================
*/
void func_80159EFC( void )
{
    s32 id;

    id = func_80159E58( 0x73 );
    if ( func_80159E0C( 0x271 ) == 0 && ( D_8015F634->unk_2C[id].unk_3C.unk_0 & 0x80 ) ) {
        D_8015F634->unk_2C[id].unk_8C = 8;
        func_80159D78( 0x271 );
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015A43C[2] = {
    { func_80159B20, func_80159C44 },
    { func_80159EB4, func_80159EFC },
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
        D_8015A43C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015A43C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015A020

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and
animation flag 2
================
*/
void func_8015A020( void )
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
        id = func_80159E58( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 |= 2;
    }
}

/*
================
func_8015A0D8

Script variables 0..3: for the n actors from kind 1 on, sets the flags (3 << 16 | 2) and clears
animation flag 2
================
*/
void func_8015A0D8( void )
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
        id = func_80159E58( kind + i );
        D_8015F634->unk_2C[id].unk_90 = hi << 16 | lo;
        D_8015F634->unk_2C[id].unk_C.unk_16 &= ~2;
    }
}

/*
================
func_8015A190

1 while the party leader is inside x 664..696, z 2557..2587, else 0
================
*/
s32 func_8015A190( void )
{
    s32 x;
    s32 z;

    x = D_8015F634->unk_18->unk_408->unk_0.unk_4;
    z = D_8015F634->unk_18->unk_408->unk_0.unk_8;
    return x >= 664 && x <= 696 && z >= 2557 && z <= 2587;
}

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F040);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F088);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F08C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F44C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F450);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F454);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F4D8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F4DC);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F620);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8014F624);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80150274);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80150278);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8015320C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153210);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153214);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153218);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153264);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153268);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801532F8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153310);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153328);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153338);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153348);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153358);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153368);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153378);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153388);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153398);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801533A8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801533B8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801533C8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801533D8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801533F0);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153400);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153410);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153420);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153438);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153448);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153458);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153470);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153480);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153490);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801534A0);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801534B8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801534C8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801534D8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801534FC);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153514);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8015352C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153544);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8015355C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153574);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_8015358C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_80153590);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801535A8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/AAD0", D_801535AC);
