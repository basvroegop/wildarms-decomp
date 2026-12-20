// C988.c -- BIN\CDSTG.BIN entry 50, unit 2 of 2 of the program of map 50; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg050/B988.h"
#include "cdstg050/C988.h"

/*
================
func_8015B988

Init handler: takes the first free record for handler n with its brightness unk_10 at 0, and
sets up both buffers' three semi-transparent sprites (one 256 x 240, two 32 x 240, all from
v 8), their draw mode and two texture windows (a 16-wide strip and the whole page)
================
*/
void func_8015B988( s32 n )
{
    RECT            tw[2] = { { 0, 0, 16, 256 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_8015C368;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_8015C2F0[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 256, 240 );
                setUV0( sprt, 0, 8 );
                setRGB0( sprt, 0xC0, 0xC0, 0xC0 );
                sprt = &D_8015C318[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                setRGB0( sprt, 0xC0, 0xC0, 0xC0 );
                sprt = &D_8015C340[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                setRGB0( sprt, 0xC0, 0xC0, 0xC0 );
                setStgDrawMode( &D_8015CD70[buf], 0, 1, getTPage( 0, 2, 896, 0 ) );
                setStgTexWindow( &D_8015CD88[buf][0], &tw[0] );
                setStgTexWindow( &D_8015CD88[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
func_8015BC28

Update handler of func_8015B988's record: unless main's flags 0x40000000, the brightness goes
up by 2 to 0xC0 while script variable 0 is 0, else down by 2 (the record is freed once it is
below 0); then adds to entry 1 of ordering table 3 the wide sprite at the screen offset + 32
inside the strip window, the two narrow ones at 0 and 288 inside the page window, and the draw
mode, all at the brightness of the frame before
================
*/
void func_8015BC28( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         x;
    s32         y;
    s32         bright;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( D_8015F634->unk_44->unk_0[0].n == 0 ) {
        bright = rec->unk_10;
        if ( bright < 0xC0 ) {
            rec->unk_10 = bright + 2;
        }
    } else {
        if ( rec->unk_10 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        bright = rec->unk_10;
        rec->unk_10 -= 2;
    }
    sprt = &D_8015C2F0[buf];
    setXY0( sprt, x + 32, y );
    setRGB0( sprt, bright, bright, bright );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015CD88[buf][1] );
    sprt = &D_8015C318[buf];
    setXY0( sprt, x, y );
    setRGB0( sprt, bright, bright, bright );
    addPrim( ot, sprt );
    sprt = &D_8015C340[buf];
    setXY0( sprt, x + 288, y );
    setRGB0( sprt, bright, bright, bright );
    addPrim( ot, sprt );
    addPrim( ot, &D_8015CD88[buf][0] );
    addPrim( ot, &D_8015CD70[buf] );
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015C298[5] = {
    { NULL, func_8015ABA0 },
    { NULL, func_8015B0C4 },
    { NULL, func_8015B3A8 },
    { NULL, func_8015B698 },
    { func_8015B988, func_8015BC28 },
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
        D_8015C298[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_8015C298[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C298[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

/*
================
func_8015BF44

The actor the party leader touched: its timer to -1, flag 0x40000000 on, and the player's
direction
================
*/
void func_8015BF44( void )
{
    UnkActor_8003ADE8 *actor;

    actor = &D_8015F634->unk_2C[D_8015F634->unk_18->unk_408->unk_28 - 1];
    actor->unk_8E = -1;
    actor->unk_90 |= 0x40000000;
    actor->unk_3C.unk_20 = D_8015F634->unk_18->unk_410->unk_0;
}

/*
================
func_8015BFB0

Per party character: unk_4 from unk_6 (unless flag 0x40 is set) and unk_8 from unk_A
================
*/
void func_8015BFB0( void )
{
    unkGame_t *game;
    s32 i;
    s32 id;

    game = D_8015F634->unk_18;
    for ( i = 0; i < 3; i++ ) {
        id = game->unk_8.unk_0[i];
        if ( id >= 0 ) {
            if ( !( game->unk_14[id].unk_1 & 0x40 ) ) {
                game->unk_14[id].unk_4 = game->unk_14[id].unk_6;
            }
            game->unk_14[id].unk_8 = game->unk_14[id].unk_A;
        }
    }
}

