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

/*
================
func_8015BF20

Init handler: unless a record already runs handler 1, takes the first free record for handler
n, without an animation and with unk_C cleared, and sets up both buffers' sprite (320 x 176,
semi-transparent), its draw mode and two semi-transparent quads on the texture's band below it
(160 x 64 texels)
================
*/
void func_8015BF20( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_8015CA20;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_8015CA20;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = 0;
            // RULE-EXCEPTION: R31, setSprt / setPolyFT4 and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 or 9 and no
            // link, and code 0x65 or 0x2D once
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015C958[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 16, 488 );
                setUV0( sprt, 0, 0 );
                setWH( sprt, 320, 176 );
                setStgDrawMode( &D_8015D428[buf], 0, 1, getTPage( 0, 1, 832, 0 ) );
                for ( k = 0; k < 2; k++ ) {
                    poly = &D_8015C980[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 832, 0 );
                    poly->clut = getClut( 16, 488 );
                    setUV4( poly, 0, 176, 160, 176, 0, 240, 160, 240 );
                }
            }
            return;
        }
    }
}

/*
================
func_8015C084

Update handler of func_8015BF20's record: unless main's flags 0x40000000, the buffer's sprite
at the view's origin, its draw mode and the two quads on the band below it (176..240; the
second one mirrored, on the right half) into entry 511 of the first ordering table
================
*/
void func_8015C084( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    POLY_FT4    *poly;
    s32         x;
    s32         y;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    sprt = &D_8015C958[buf];
    setXY0( sprt, x, y );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015D428[buf] );
    poly = &D_8015C980[buf][0];
    setXY4( poly, x, y + 176, x + 160, y + 176, x, y + 240, x + 160, y + 240 );
    addPrim( ot, poly );
    poly = &D_8015C980[buf][1];
    setXY4( poly, x + 320, y + 176, x + 159, y + 176, x + 320, y + 240, x + 159, y + 240 );
    addPrim( ot, poly );
}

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

/*
================
func_8015C278

Init handler: takes the first free record for handler n, without an animation and with unk_10
cleared, at the place of the actor of the kind in script variable 0, 32 up in z
================
*/
void func_8015C278( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             i;

    rec = D_8015CA20;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_8015BD78( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8 - 32;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015C334

Update handler of func_8015C278's record: every 12 frames (unk_10) takes the first free record
for handler 4 as a spark at a random spot within 32 of the record's place, with its own
animation record (resource 400, entry 36 or 37) there on the screen. A record with a negative
id ends
================
*/
void func_8015C334( unk800D2D38_t *rec )
{
    unk800D2D38_t   *spark;
    s32             i;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_10 % 12 == 0 ) {
        spark = D_8015CA20;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->unk_4 == 0 ) {
                spark->unk_4 = 4;
                spark->unk_8 = rec->unk_8 - ( 32 - D_8015F634->rand() % 64 );
                spark->unk_C = rec->unk_C - ( 32 - D_8015F634->rand() % 64 );
                spark->unk_10 = 0;
                spark->unk_0 = &D_8015CE20[i];
                spark->unk_0->unk_16 = 0x1000;
                spark->unk_0->unk_1D = 0;
                spark->unk_0->unk_10 = 400;
                spark->unk_0->unk_14 = ( D_8015F634->rand() & 1 ) + 36;
                spark->unk_0->unk_26.vx = spark->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
                spark->unk_0->unk_26.vy = spark->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
                spark->unk_0->unk_26.vz = 0;
                break;
            }
        }
    }
    rec->unk_10++;
}

/*
================
func_8015C540

Update handler: unk_C down by one per frame; the animation's offsets are (unk_8, unk_C) less layer
record 0's unk_C / unk_10 and the half screen (160, 120); the record goes off after 40 frames
================
*/
void func_8015C540( unk800D2D38_t *rec )
{
    rec->unk_C--;
    rec->unk_0->unk_26.vx = rec->unk_8 - D_8015F634->unk_1C[0]->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_C - D_8015F634->unk_1C[0]->scrollY - 120;
    if ( ++rec->unk_10 >= 40 ) {
        rec->unk_4 = 0;
    }
}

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
