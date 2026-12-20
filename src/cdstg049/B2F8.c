// B2F8.c -- BIN\CDSTG.BIN entry 49, the program of map 49; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg049/B2F8.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F040);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F088);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F08C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F37C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F380);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F384);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F568);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F56C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F6A0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014F6A4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014FFC8);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_8014FFCC);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_801500D0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CE0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CE4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CE8);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152CEC);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152D40);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152D44);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152DB4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152E80);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152E90);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152EA0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152EB0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152EF0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F00);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F10);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F20);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F3C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F4C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F50);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F68);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/B2F8", D_80152F6C);

/*
================
func_8015A2F8

The party gathers at the leader: character 0 on its place, 1 and 2 beside it
================
*/
void func_8015A2F8( void )
{
    unkGame_t *game;
    s32 x;
    s32 z;

    game = D_8015F634->unk_18;
    x = game->unk_408->unk_0.unk_4;
    z = game->unk_408->unk_0.unk_8;
    game->unk_434[2] = 49;
    game->unk_434[1] = 49;
    game->unk_434[0] = 49;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = x;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = z;
    D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 12;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = x + 19;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = z + 11;
    D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 18;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = x - 19;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = z + 11;
    D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 6;
}

/*
================
func_8015A39C

Sets flag n of the game's flag words (D_80104570)
================
*/
void func_8015A39C( s32 n )
{
    D_8015F634->unk_40[n / 32] |= 1 << ( n % 32 );
}

/*
================
func_8015A3E4

Clears flag n of the game's flag words (D_80104570)
================
*/
void func_8015A3E4( s32 n )
{
    D_8015F634->unk_40[n / 32] &= ~( 1 << ( n % 32 ) );
}

/*
================
func_8015A430

Flag n of the game's flag words (D_80104570): -1 if set, else 0
================
*/
s32 func_8015A430( s32 n )
{
    u32 flag;

    flag = D_8015F634->unk_40[n / 32] & ( 1 << ( n % 32 ) );
    return flag ? -1 : 0;
}

/*
================
func_8015A47C

Places each character whose flag 0x487 + id is clear.
R36: an implicit-int definition in the original: retail keeps $v0 (the last flag test) live at
the exit, so it falls off the end with no return, as retail
================
*/
s32 func_8015A47C( void )
{
    if ( func_8015A430( 0x487 ) == 0 ) {
        D_8015F634->unk_18->unk_E4[0].unk_0.unk_4 = 0x280;
        D_8015F634->unk_18->unk_E4[0].unk_0.unk_8 = 0x28C;
        D_8015F634->unk_18->unk_E4[0].unk_0.unk_20 = 12;
    }
    if ( func_8015A430( 0x488 ) == 0 ) {
        D_8015F634->unk_18->unk_E4[1].unk_0.unk_4 = 0x293;
        D_8015F634->unk_18->unk_E4[1].unk_0.unk_8 = 0x297;
        D_8015F634->unk_18->unk_E4[1].unk_0.unk_20 = 18;
    }
    if ( func_8015A430( 0x489 ) == 0 ) {
        D_8015F634->unk_18->unk_E4[2].unk_0.unk_4 = 0x26D;
        D_8015F634->unk_18->unk_E4[2].unk_0.unk_8 = 0x297;
        D_8015F634->unk_18->unk_E4[2].unk_0.unk_20 = 6;
    }
}

/*
================
func_8015A554

Init handler: takes the first free record for handler n, with its counters cleared and a random
start line (0..236, a multiple of 4), and sets up both buffers' 120 semi-transparent strips and
their texture windows (cdstg059's func_80154DC0 without its handler switch)
================
*/
void func_8015A554( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             strip;

    rec = D_8015E728;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_18 = 0;
            rec->unk_1E = ABS( D_8015F634->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2E once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( strip = 0; strip < 120; strip++ ) {
                    poly = &D_8015C178[buf][strip];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2E );
                    poly->tpage = getTPage( 0, 1, 576, 0 );
                    poly->clut = getClut( 0, 484 );
                }
                setStgTexWindow( &D_8015E6F8[buf][0], &tw[0] );
                setStgTexWindow( &D_8015E6F8[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg049/nonmatchings/B2F8", func_8015A824);

#ifdef NON_MATCHING
/*
================
func_8015A824

Update handler of func_8015A554's record: cdstg059's wave (func_801550CC) without the handler
switch, every other strip unless the record runs handler 1, its brightness unk_8 rising by 2 to
0xC0

Parked, 10 words off (2026-12-02): the strip's upper line as a local y = i * 2 set before the odd
test and the lower line as ( i + 1 ) * 2 give retail's induction variables (only i * 2 + 2 is
reduced; i * 2 is computed afresh before the test). Left: retail's v2 is rec->unk_1C / 2 + ( i + 1 )
with i + 1 computed afresh; spelled so, GCC combines that i + 1 with the two inside the lower lines
and reduces it (-dL: worth while with three, not with two); without the grouping it adds i, then 1
================
*/
void func_8015A824( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;

    ot = &arg->unk_0[4][4];
    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    addPrim( ot, &D_8015E6F8[buf][1] );
    if ( !( D_8015F634->unk_10 & 0x80000004 ) ) {
        if ( !( ++rec->unk_18 & 0xF ) ) {
            rec->unk_1E = ( rec->unk_1E + 4 ) % 240;
        }
        rec->unk_1A++;
        rec->unk_1A %= 256;
        rec->unk_1C++;
        rec->unk_1C %= 256;
    }
    if ( rec->unk_8 != 0xC0 ) {
        rec->unk_8 += 2;
    }
    step = 2;
    if ( rec->unk_4 == 1 ) {
        step = 1;
    }
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = D_8015F634->rsin( ( ( rec->unk_1A + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &D_8015C178[buf][i];
        if ( !( D_8015F634->unk_10 & 0x80000004 ) ) {
            y = i * 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = ( i + 1 ) * 2;
            } else if ( ( y + rec->unk_1E ) % 240 < ( ( i + 1 ) * 2 + rec->unk_1E ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->unk_1E ) % 240;
                poly->y2 = poly->y3 = ( ( i + 1 ) * 2 + rec->unk_1E ) % 240;
            }
            poly->u0 = poly->u2 = rec->unk_1A / 2;
            poly->u1 = poly->u3 = rec->unk_1A / 2 + 127;
            poly->v0 = poly->v1 = rec->unk_1C / 2 + i;
            poly->v2 = poly->v3 = rec->unk_1C / 2 + i + 1;
        }
        setRGB0( poly, rec->unk_8, rec->unk_8, rec->unk_8 );
        addPrim( ot, poly );
    }
    addPrim( ot, &D_8015E6F8[buf][0] );
}
#endif

/*
================
func_8015AD2C

Init handler: takes the first free record for handler n, with unk_8 and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode (as cdstg040's func_8015E06C)
================
*/
void func_8015AD2C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_8015E728;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            D_8015F12C = 0;
            D_8015F130 = 0;
            D_8015F134 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015F3B0[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &D_8015F398[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_8015ADE8

Update handler of func_8015AD2C's record: unless main's flags 0x40000000, adds the buffer's
screen quad and its draw mode to ordering table 0 (entry 511): its corners' red and blue swing
with the three colour phases, scaled by the record's fade-in unk_8 (up by 8 a frame to 0x400;
cdstg084's func_80155900 without its colour offsets)
================
*/
void func_8015ADE8( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    POLY_G4     *poly;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         fade;
    s32         blue;
    s32         red0;
    s32         red1;

    ot = arg->unk_0[0];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    poly = &D_8015F3B0[buf];
    fade = rec->unk_8;
    blue = D_8015F634->rsin( fade ) * 100 / 4096 * D_8015F634->rsin( D_8015F12C ) / 4096;
    red0 = D_8015F634->rsin( fade ) * 70 / 4096 * D_8015F634->rsin( D_8015F130 ) / 4096;
    red1 = D_8015F634->rsin( fade ) * 45 / 4096 * D_8015F634->rsin( D_8015F134 ) / 4096;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    D_8015F12C = ( D_8015F12C + 16 ) & 0x7FF;
    D_8015F130 = ( D_8015F130 + 24 ) & 0x7FF;
    D_8015F134 = ( D_8015F134 + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &D_8015F398[buf] );
    if ( rec->unk_8 != 0x400 ) {
        rec->unk_8 += 8;
    }
}

/*
================
func_8015B10C

Starts line i again: both ends at a random point of the screen (in 16ths), 6..11 steps, a step
per frame that reaches the target point (D_8015C120, D_8015C124) in that many, and 3 steps less
left (as cdstg018's func_801545D0)
================
*/
void func_8015B10C( s32 i )
{
    D_8015F138[i].unk_0.vx = D_8015F138[i].unk_4.vx = D_8015F634->rand() % 320 * 16;
    D_8015F138[i].unk_0.vy = D_8015F138[i].unk_4.vy = D_8015F634->rand() % 240 * 16;
    D_8015F138[i].unk_C = D_8015F138[i].unk_E = D_8015F634->rand() % 6 + 6;
    D_8015F138[i].unk_10 = 0;
    D_8015F138[i].unk_12 = 0;
    D_8015F138[i].unk_8.vx = ( D_8015C120 * 16 - D_8015F138[i].unk_0.vx ) / D_8015F138[i].unk_C;
    D_8015F138[i].unk_8.vy = ( D_8015C124 * 16 - D_8015F138[i].unk_0.vy ) / D_8015F138[i].unk_C;
    D_8015F138[i].unk_C -= 3;
    D_8015F138[i].unk_E = D_8015F138[i].unk_C;
}

/*
================
func_8015B354

Init handler: takes the first 30 free records for handler n, without an animation, each with its
number in unk_10 and 10 times it in unk_18, starts its line (func_8015B10C) and sets up both
buffers' semi-transparent line
================
*/
void func_8015B354( s32 n )
{
    unk800D2D38_t   *rec;
    LINE_F2         *line;
    s32             count;
    s32             i;
    s32             buf;

    rec = D_8015E728;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 30 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_10 = count;
            rec->unk_18 = count * 10;
            func_8015B10C( count );
            // RULE-EXCEPTION: R31, setLineF2 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 3 and no link, then code
            // 0x42
            for ( buf = 0; buf < 2; buf++ ) {
                line = &D_8015F3F8[buf][count];
                line->tag = 3 << 24;
                setcode( line, 0x42 );
            }
            count++;
        }
    }
}

/*
================
func_8015B454

Update handler of func_8015B354's records: unless main's flag 0x40000000 is set, once the
record's delay unk_18 has run out, adds its line (the record's number unk_10; both ends in 16ths
from the view's origin, colour unk_12 mod 7 of D_8015C0F4) to entry 510 of the first ordering
table; moves the head by the step until the steps have run out, then the tail, and starts the
line again (func_8015B10C) when the tail has run out as well
================
*/
void func_8015B454( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    LINE_F2 *line;
    s32     x;
    s32     y;
    s32     i;
    s32     c;

    ot = arg->unk_0[0];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( --rec->unk_18 > 0 ) {
        return;
    }
    i = rec->unk_10;
    rec->unk_18 = 0;
    c = D_8015F138[i].unk_12 % 7;
    line = &D_8015F3F8[buf][i];
    setXY2( line, D_8015F138[i].unk_0.vx / 16 + x, D_8015F138[i].unk_0.vy / 16 + y,
            D_8015F138[i].unk_4.vx / 16 + x, D_8015F138[i].unk_4.vy / 16 + y );
    setRGB0( line, D_8015C0F4[c][0], D_8015C0F4[c][2], D_8015C0F4[c][1] );
    addPrim( &ot[510], line );
    if ( D_8015F138[i].unk_10 == 0 ) {
        D_8015F138[i].unk_0.vx += D_8015F138[i].unk_8.vx;
        D_8015F138[i].unk_0.vy += D_8015F138[i].unk_8.vy;
    } else {
        D_8015F138[i].unk_4.vx += D_8015F138[i].unk_8.vx;
        D_8015F138[i].unk_4.vy += D_8015F138[i].unk_8.vy;
    }
    if ( D_8015F138[i].unk_E != 0 ) {
        D_8015F138[i].unk_E--;
    } else {
        D_8015F138[i].unk_10 = 1;
        D_8015F138[i].unk_E = D_8015F138[i].unk_C;
    }
    D_8015F138[i].unk_12++;
    if ( D_8015F138[i].unk_E == 0 && D_8015F138[i].unk_10 == 1 ) {
        func_8015B10C( i );
    }
}

/*
================
func_8015B7BC

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_8015B7BC( s32 kind )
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
func_8015B818

Init handler: takes the first free record for handler n, between the actors of kind 87 + script
variables 0 and 1 (their places unk_14, unk_16 and unk_1A, unk_1C, their indexes unk_18 and
unk_1E): its place (unk_8, unk_C) is half way, unk_10 cleared
================
*/
void func_8015B818( s32 n )
{
    unk800D2D38_t   *rec;
    s32             id;
    s32             i;

    rec = D_8015E728;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            id = func_8015B7BC( D_8015F634->unk_44->unk_0[0].n + 87 );
            rec->unk_14 = D_8015F634->unk_2C[id].unk_3C.unk_4;
            rec->unk_16 = D_8015F634->unk_2C[id].unk_3C.unk_8;
            rec->unk_18 = id;
            id = func_8015B7BC( D_8015F634->unk_44->unk_0[1].n + 87 );
            rec->unk_1A = D_8015F634->unk_2C[id].unk_3C.unk_4;
            rec->unk_1C = D_8015F634->unk_2C[id].unk_3C.unk_8;
            rec->unk_1E = id;
            rec->unk_8 = rec->unk_14 + ( rec->unk_1A - rec->unk_14 ) / 2;
            rec->unk_C = rec->unk_16 + ( rec->unk_1C - rec->unk_16 ) / 2;
            rec->unk_10 = 0;
            return;
        }
    }
}

/*
================
func_8015B96C

Update handler of func_8015B818's record: unless main's flags 0x60000004, turns both actors
about the record's place (unk_8, unk_C) by unk_10, and main's records unk_E4 of script variables 0
and 1 with them; at a half turn (0x800) each stands on the other's starting place; the turn goes
on by 0x20 per frame, and the record ends after the half turn
================
*/
void func_8015B96C( unk800D2D38_t *rec )
{
    s32 id;
    s32 angle;
    s32 x;
    s32 z;
    s32 dx0;
    s32 dz0;
    s32 dx1;
    s32 dz1;

    if ( D_8015F634->unk_10 & 0x60000004 ) {
        return;
    }
    id = rec->unk_18;
    angle = rec->unk_10;
    x = rec->unk_8;
    z = rec->unk_C;
    dx0 = x - rec->unk_14;
    dz0 = z - rec->unk_16;
    dx1 = x - rec->unk_1A;
    dz1 = z - rec->unk_1C;
    D_8015F634->unk_2C[id].unk_3C.unk_4 =
        x - ( dx0 * D_8015F634->rcos( angle ) - dz0 * D_8015F634->rsin( angle ) ) / 4096;
    D_8015F634->unk_2C[id].unk_3C.unk_8 =
        z - ( dx0 * D_8015F634->rsin( angle ) + dz0 * D_8015F634->rcos( angle ) ) / 4096;
    D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[0].n].unk_0.unk_4 =
        D_8015F634->unk_2C[id].unk_3C.unk_4;
    D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[0].n].unk_0.unk_8 =
        D_8015F634->unk_2C[id].unk_3C.unk_8;
    if ( rec->unk_10 == 0x800 ) {
        D_8015F634->unk_2C[id].unk_3C.unk_4 = rec->unk_1A;
        D_8015F634->unk_2C[id].unk_3C.unk_8 = rec->unk_1C;
        D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[0].n].unk_0.unk_4 = rec->unk_1A;
        D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[0].n].unk_0.unk_8 = rec->unk_1C;
    }
    id = rec->unk_1E;
    D_8015F634->unk_2C[id].unk_3C.unk_4 =
        x - ( dx1 * D_8015F634->rcos( angle ) - dz1 * D_8015F634->rsin( angle ) ) / 4096;
    D_8015F634->unk_2C[id].unk_3C.unk_8 =
        z - ( dx1 * D_8015F634->rsin( angle ) + dz1 * D_8015F634->rcos( angle ) ) / 4096;
    D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[1].n].unk_0.unk_4 =
        D_8015F634->unk_2C[id].unk_3C.unk_4;
    D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[1].n].unk_0.unk_8 =
        D_8015F634->unk_2C[id].unk_3C.unk_8;
    if ( rec->unk_10 == 0x800 ) {
        D_8015F634->unk_2C[id].unk_3C.unk_4 = rec->unk_14;
        D_8015F634->unk_2C[id].unk_3C.unk_8 = rec->unk_16;
        D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[1].n].unk_0.unk_4 = rec->unk_14;
        D_8015F634->unk_18->unk_E4[D_8015F634->unk_44->unk_0[1].n].unk_0.unk_8 = rec->unk_16;
    }
    rec->unk_10 += 0x20;
    if ( rec->unk_10 > 0x800 ) {
        rec->unk_4 = 0;
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_8015C128[4] = {
    { func_8015A554, func_8015A824 },
    { func_8015AD2C, func_8015ADE8 },
    { func_8015B354, func_8015B454 },
    { func_8015B818, func_8015B96C },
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
        D_8015C128[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_8015C128[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
