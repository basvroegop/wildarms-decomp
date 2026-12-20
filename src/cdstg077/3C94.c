// 3C94.c -- BIN\CDSTG.BIN entry 77, the program of map 77; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg077/3C94.h"

/*
================
func_80152C94

Init handler: takes the first twelve free records for handler n, with the frame count unk_10
cleared, each drifting right and down by a random multiple (1..4) of 4 sin 0x600 (in 16ths),
with its own animation record (resource 400, entry 2 or 3, mode 1) at a random place left of
and above the screen (cdstg038's func_8015846C, the other way)
================
*/
void func_80152C94( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80153BD8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 12 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_10 = 0;
            rec->unk_14 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 = ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = &D_80153FD8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 400;
            count++;
            rec->unk_0->unk_14 = D_8015F634->rand() % 2 + 2;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = -120 - ( D_8015F634->rand() & 0x3F );
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80152F1C

Update handler of func_80152C94's records: unless main's flag 0x80000000, the record's animation
drifts right by unk_14 in 32nds and down by unk_16 in 64ths (the fractions kept in unk_1A,
unk_1C); once it is past the bottom or the right edge, it starts again at a random x left of the
screen, or ends after frame 420 (unk_10)
================
*/
void func_80152F1C( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0x80000000 ) {
        return;
    }
    rec->unk_1A += rec->unk_14;
    rec->unk_1C += rec->unk_16;
    rec->unk_0->unk_26.vx += rec->unk_1A >> 5;
    rec->unk_0->unk_26.vy += rec->unk_1C >> 6;
    rec->unk_1A &= 0x1F;
    rec->unk_1C &= 0x3F;
    if ( rec->unk_0->unk_26.vy > 120 || rec->unk_0->unk_26.vx > 160 ) {
        if ( rec->unk_10 > 420 ) {
            rec->unk_4 = 0;
        } else {
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = -136;
        }
    }
    rec->unk_10++;
}

/*
================
func_80153074

Init handler: records already running handler 2 take n. If there are none, the first free
record takes n, without an animation and with unk_14 and its width unk_1A cleared, and both
buffers' band (a black tile, 0 x 240) is set up
================
*/
void func_80153074( s32 n )
{
    unk800D2D38_t   *rec;
    TILE            *tile;
    s32             found;
    s32             i;
    s32             buf;

    found = 0;
    rec = D_80153BD8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 2 ) {
            rec->unk_4 = n;
            found++;
        }
    }
    if ( found != 0 ) {
        return;
    }
    rec = D_80153BD8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_14 = 0;
            rec->unk_1A = 0;
            // RULE-EXCEPTION: R31, setTile stores the length alone (sb); retail writes the
            // whole tag word, length 3 and no link, then code 0x61
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, retail counts the tiles in the register of the
                // re-entry count (found is dead here)
                for ( found = 0; found < 1; found++ ) {
                    tile = &D_801545E0[buf][found];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x61 );
                    setRGB0( tile, 0, 0, 0 );
                    setXY0( tile, 0, 0 );
                    setWH( tile, 0, 240 );
                }
            }
            return;
        }
    }
}

/*
================
func_80153170

Update handler of func_80153074's record: the buffer's band into entry 4 of the fifth ordering
table, its width unk_1A growing (unless main's flag 0x80000000) by the script's |unk_14| in 16ths
(the fraction kept in unk_14). A record with a negative id ends
================
*/
void func_80153170( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    TILE    *tile;
    s32     k;

    ot = &arg->unk_0[4][4];
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    for ( k = 0; k < 1; k++ ) {
        tile = &D_801545E0[buf][k];
        if ( !( D_8015F634->unk_10 & 0x80000000 ) ) {
            rec->unk_14 += ABS( D_8015F634->unk_48->unk_14 );
            rec->unk_1A += rec->unk_14 >> 4;
            rec->unk_14 &= 0xF;
        }
        tile->w = rec->unk_1A;
        addPrim( ot, tile );
    }
}

/*
================
func_80153258

Init handler: takes the first four free records for handler n, with a fall speed of 8 (unk_16)
and the fraction unk_1C cleared, each with its own animation record (resource 402, entry 18) at
x 160, 76 apart from 152 above the screen
================
*/
void func_80153258( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80153BD8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 4 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_16 = 8;
            rec->unk_1C = 0;
            rec->unk_0 = &D_80153FD8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 0;
            rec->unk_0->unk_10 = 402;
            rec->unk_0->unk_14 = 18;
            rec->unk_0->unk_26.vx = 160;
            rec->unk_0->unk_26.vy = -152 - count * 76;
            rec->unk_0->unk_26.vz = 0;
            count++;
        }
    }
}

/*
================
func_80153328

Update handler of func_80153258's records: unless main's flag 0x80000000, the animation falls by
the record's speed unk_16 less the script's unk_18, in 16ths (the fraction kept in unk_1C); below
y 176 it starts again from 128 above the screen, or ends if the record is turned off
================
*/
void func_80153328( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0x80000000 ) {
        return;
    }
    rec->unk_1C += rec->unk_16 - D_8015F634->unk_48->unk_18;
    rec->unk_0->unk_26.vy += rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    if ( rec->unk_0->unk_26.vy > 176 ) {
        if ( rec->unk_4 < 0 ) {
            rec->unk_4 = 0;
        } else {
            rec->unk_0->unk_26.vy = -128;
        }
    }
}

/*
================
func_801533C0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801533C0( s32 kind )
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
func_8015341C

Init handler: takes the first free record for handler n, without an animation and with its frame
count unk_10 cleared, at the place of the actor of the kind in script variable 0 (in 16ths), with
a step in the direction of script variable 1 and of the speed in variable 2 (unk_14 its sine,
unk_16 its cosine part; as cdstg088's func_80152F74)
================
*/
void func_8015341C( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = D_80153BD8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            actor = func_801533C0( D_8015F634->unk_44->unk_0[0].n );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4 << 4;
            rec->unk_C = D_8015F634->unk_2C[actor].unk_3C.unk_8 << 4;
            dir = D_8015F634->unk_44->unk_0[1].n;
            // RULE-EXCEPTION: R30, retail keeps the speed in the register of the actor index
            // (dead here), the program's generic local
            actor = D_8015F634->unk_44->unk_0[2].n;
            rec->unk_14 = actor * D_8015F634->rsin( dir ) / 4096;
            rec->unk_16 = actor * D_8015F634->rcos( dir ) / 4096;
            return;
        }
    }
}

/*
================
func_80153558

Update handler of func_8015341C's record: unless main's flags 0x60000000, puts the actor of the
kind in script variable 0 at the record's place, then moves the place by its step; the record
ends after 166 frames (unk_10)
================
*/
void func_80153558( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( ++rec->unk_10 >= 166 ) {
        rec->unk_4 = 0;
        return;
    }
    actor = func_801533C0( D_8015F634->unk_44->unk_0[0].n );
    D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C / 16;
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
}

/*
================
func_80153644

Init handler: takes the first free record for handler n, without an animation, with its
brightness unk_10 and frame count unk_8 cleared, and sets up both buffers' sprite (120 x 24,
black) and its draw mode (dithered, drawing to the display area allowed)
================
*/
void func_80153644( s32 n )
{
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = D_80153BD8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = 0;
            rec->unk_8 = 0;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &D_80154618[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 128, 497 );
                setUV0( sprt, 0, 40 );
                setWH( sprt, 120, 24 );
                setRGB0( sprt, 0, 0, 0 );
                setStgDrawMode( &D_80154600[buf], 1, 1, getTPage( 0, 1, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
func_80153718

Update handler of func_80153644's record: unless main's flags 0x40000000, the buffer's sprite at
(100, 98) from the view's origin, at grey unk_10, and its draw mode into entry 1 of the fifth
ordering table; the grey goes up by one a frame for the first 128 frames (unk_8) and down to 0
after frame 248
================
*/
void func_80153718( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    ot = &arg->unk_0[4][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    sprt = &D_80154618[buf];
    setXY0( sprt, x + 100, y + 98 );
    setRGB0( sprt, rec->unk_10, rec->unk_10, rec->unk_10 );
    addPrim( ot, sprt );
    addPrim( ot, &D_80154600[buf] );
    if ( rec->unk_8 < 128 ) {
        rec->unk_10++;
    }
    if ( rec->unk_8 > 248 && rec->unk_10 > 0 ) {
        rec->unk_10--;
    }
    rec->unk_8++;
}

// the handlers main runs, by script argument
unkStageHandler_t D_80153B7C[5] = {
    { func_80152C94, func_80152F1C },
    { func_80153074, func_80153170 },
    { func_80153258, func_80153328 },
    { func_8015341C, func_80153558 },
    { func_80153644, func_80153718 },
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
        D_80153B7C[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80153B7C[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F040);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F088);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F08C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F0FC);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F150);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F154);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F278);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F27C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F7F8);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F7FC);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8014F898);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151040);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151044);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151048);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8015104C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_80151058);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/3C94", D_8015105C);
