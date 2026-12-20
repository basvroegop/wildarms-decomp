// 706C.c -- BIN\CDSTG.BIN entry 107, the program of map 107; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg107/706C.h"

/*
================
func_8015606C

Starts particle i of D_80157690 again at (0xA00, 0xB20) with a random step of 32..71 along a
random angle (/ 4096)
================
*/
void func_8015606C( s32 i )
{
    s32 angle;
    s32 speed;

    D_80157690[i].unk_0 = 0xA00;
    D_80157690[i].unk_2 = 0xB20;
    angle = D_8015F634->rand() & 0xFFF;
    speed = D_8015F634->rand() % 40 + 32;
    D_80157690[i].unk_4 = speed * D_8015F634->rsin( angle ) / 4096;
    D_80157690[i].unk_6 = speed * D_8015F634->rcos( angle ) / 4096;
    D_80157690[i].unk_A = 0;
}

/*
================
func_801561B0

Init handler: takes the first free record for handler n, without an animation, and for both
buffers starts the 64 particles (func_8015606C), each 4 frames after the one before (unk_8),
with their sprites (16 x 16) and the sprites' draw mode
================
*/
void func_801561B0( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;

    rec = D_80156C88;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's func_80155974
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 64; j++ ) {
                    func_8015606C( j );
                    D_80157690[j].unk_8 = j * 4;
                    sprt = &D_801579B0[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 497 );
                    setWH( sprt, 16, 16 );
                }
                setStgDrawMode( &D_80157998[buf], 0, 1, getTPage( 0, 1, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
func_801562EC

Update handler of func_801561B0's record: unless main's flags 0x40000000 (a record turned off is
freed), each of the 64 particles waits out its delay, then is drawn into entry 1 of the second
ordering table at its place (in 16ths, centred 8 left and up of the view's origin) with frame
unk_A / 8 of its texture strip, moves on by its step and starts again (func_8015606C) once it
is outside -256..0x1400 x -256..0xF00; then the particles' draw mode
================
*/
void func_801562EC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     i;

    ot = &arg->unk_0[1][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    for ( i = 0; i < 64; i++ ) {
        sprt = &D_801579B0[buf][i];
        if ( D_80157690[i].unk_8 != 0 ) {
            D_80157690[i].unk_8--;
            continue;
        }
        setXY0( sprt, D_80157690[i].unk_0 / 16 - 8 + x, D_80157690[i].unk_2 / 16 - 8 + y );
        setUV0( sprt, D_80157690[i].unk_A / 8 * 16, 0 );
        addPrim( ot, sprt );
        D_80157690[i].unk_0 += D_80157690[i].unk_4;
        D_80157690[i].unk_2 += D_80157690[i].unk_6;
        D_80157690[i].unk_A = ( D_80157690[i].unk_A + 1 ) % 32;
        if ( D_80157690[i].unk_0 < -256 || D_80157690[i].unk_0 > 0x1400
             || D_80157690[i].unk_2 < -256 || D_80157690[i].unk_2 > 0xF00 ) {
            func_8015606C( i );
        }
    }
    addPrim( ot, &D_80157998[buf] );
}

/*
================
func_801565C4

Init handler: starts up to 16 free records with handler n, each with a random rise speed of
16..47 in unk_16 and a random depth below the screen (unk_C, in 16ths), and its own animation
record (resource 400, entry 28 or 29, grey 192) at a random x of -32..31 and that depth (as
cdstg092's func_80153220)
================
*/
void func_801565C4( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_80156C88;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 16 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_16 = D_8015F634->rand() % 32 + 16;
            rec->unk_C = ( -120 - ( D_8015F634->rand() & 0x7F ) ) * 16;
            rec->unk_0 = &D_80157088[i];
            rec->unk_0->unk_16 = 0x100A;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 28;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 64 - 32;
            rec->unk_0->unk_26.vy = rec->unk_C / 16;
            rec->unk_0->unk_26.vz = 0;
            count++;
            rec->unk_0->unk_1E = rec->unk_0->unk_1F = rec->unk_0->unk_20 = 0xC0;
        }
    }
}

/*
================
func_801567B8

Update handler of func_801565C4's records: unless main's flags 0xE0000004, the animation rises
by unk_16 a frame (in 16ths); once it is past the top it starts again at the bottom (y -136)
with a random entry and x, or the record ends if it is turned off (as cdstg092's func_80153410)
================
*/
void func_801567B8( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_C += rec->unk_16;
    rec->unk_0->unk_26.vy = rec->unk_C / 16;
    if ( rec->unk_0->unk_26.vy > 120 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
            return;
        }
        rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 28;
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
        rec->unk_0->unk_16 = 0x100A;
        rec->unk_0->unk_26.vx = D_8015F634->rand() % 64 - 32;
        rec->unk_C = -0x880;
        rec->unk_0->unk_26.vy = -136;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80156C48[2] = {
    { func_801561B0, func_801562EC },
    { func_801565C4, func_801567B8 },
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
        D_80156C48[-argc - 1].unk_4( -argc, argv );
    } else if ( argc != 0 ) {
        D_80156C48[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156C48[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F040);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F088);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F08C);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0C8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0CC);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F0D0);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F1F4);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F1F8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F230);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8014F234);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_801500F8);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_801500FC);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150100);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150104);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150118);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_8015011C);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150120);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150134);

INCLUDE_RODATA("asm/cdstg107/nonmatchings/706C", D_80150138);
