// 4C34.c -- BIN\CDSTG.BIN entry 18, the program of map 18; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg018/4C34.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F040);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F088);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F08C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F314);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F318);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F31C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F370);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F374);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F9D0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8014F9D4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015100C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151010);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151014);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151018);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015107C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151080);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151084);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_80151098);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/4C34", D_8015109C);

/*
================
func_80153C34
================
*/
void func_80153C34( void )
{
    D_8015F634->unk_60 = 0x4004000A;
}

/*
================
func_80153C4C

Init handler: a record of handler -n (turned off) is turned on again as n; else the first free
record takes handler n, and the first time also sets up both buffers' six semi-transparent
quads (three pairs, each lit at a different corner) and their draw mode (as cdstg037's
func_8015DCFC)
================
*/
void func_80153C4C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             quad;

    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == ABS( n ) ) {
            rec->unk_4 = n;
            return;
        }
    }
    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            if ( D_80155808 == 0 ) {
                // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length
                // alone (sb) and the code twice; retail writes the whole tag word, length 8 and
                // no link, and code 0x3A once
                for ( buf = 0; buf < 2; buf++ ) {
                    for ( k = 0; k < 3; k++ ) {
                        quad = k * 2;
                        poly = &D_80156B68[buf][quad];
                        poly->tag = 8 << 24;
                        setcode( poly, 0x3A );
                        setRGB0( poly, 1, 1, 1 );
                        setRGB1( poly, 0xB0, 0xB0, 0xB0 );
                        setRGB2( poly, 1, 1, 1 );
                        setRGB3( poly, 1, 1, 1 );
                        quad++;
                        poly = &D_80156B68[buf][quad];
                        poly->tag = 8 << 24;
                        setcode( poly, 0x3A );
                        setRGB0( poly, 0xB0, 0xB0, 0xB0 );
                        setRGB1( poly, 1, 1, 1 );
                        setRGB2( poly, 1, 1, 1 );
                        setRGB3( poly, 1, 1, 1 );
                    }
                    setStgDrawMode( &D_80156B50[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
                D_80155808 = 1;
            }
            return;
        }
    }
}

/*
================
func_80153DF0

Update handler of func_80153C4C's record: unless main's flags 0x60000000 (a record turned off is
freed), places the six quads at their corners of D_80155868 about the spot D_8015580C of the
interface's unk_30, in map coordinates, and adds them and their draw mode to entry 1 of the
fourth ordering table (as cdstg037's func_8015DE5C). The corners are locals of their own:
retail reads all eight before it stores any
================
*/
void func_80153DF0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    s32     spot;
    s16     x;
    s16     y;
    s16     ox;
    s16     oy;
    s16     x0;
    s16     y0;
    s16     x1;
    s16     y1;
    s16     x2;
    s16     y2;
    s16     x3;
    s16     y3;
    s32     k;

    ot = &arg->unk_0[3][1];
    spot = D_8015F634->unk_30;
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    ox = D_8015F634->unk_1C[0]->scrollX;
    oy = D_8015F634->unk_1C[0]->scrollY;
    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    for ( k = 0; k < 6; k++ ) {
        x0 = x + ( D_8015580C[spot][0] + D_80155868[k][0] - ox );
        y0 = y + ( D_8015580C[spot][1] + D_80155868[k][1] - oy );
        x1 = x + ( D_8015580C[spot][0] + D_80155868[k][2] - ox );
        y1 = y + ( D_8015580C[spot][1] + D_80155868[k][3] - oy );
        x2 = x + ( D_8015580C[spot][0] + D_80155868[k][4] - ox );
        y2 = y + ( D_8015580C[spot][1] + D_80155868[k][5] - oy );
        x3 = x + ( D_8015580C[spot][0] + D_80155868[k][6] - ox );
        y3 = y + ( D_8015580C[spot][1] + D_80155868[k][7] - oy );
        setXY4( &D_80156B68[buf][k], x0, y0, x1, y1, x2, y2, x3, y3 );
        addPrim( ot, &D_80156B68[buf][k] );
    }
    addPrim( ot, &D_80156B50[buf] );
}

/*
================
func_8015407C

Init handler: takes the first free record for handler n with unk_C and unk_1C at -0x800, and
sets up both buffers' two sprites (320 x 384, each with a texture window of its 128 x 128
tile), their draw mode, and a texture window of the whole page after them
================
*/
void func_8015407C( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 128, 128, 128 }, { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             row;

    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_C = -0x800;
            rec->unk_1C = -0x800;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    sprt = &D_801579B8[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 484 );
                    // BUG: row is never set (retail reads a saved register that nothing writes);
                    // the texture windows say j was meant
                    setUV0( sprt, 0, row * 128 );
                    setWH( sprt, 320, 384 );
                    setStgTexWindow( &D_80157A08[buf][j], &tw[j] );
                }
                setStgDrawMode( &D_801579A0[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
                setStgTexWindow( &D_80157A80[buf], &tw[2] );
            }
            return;
        }
    }
}

/*
================
func_801542FC

Update handler of func_8015407C's record: adds the buffer's page window, both sprites with
their texture windows and the draw mode to ordering table 0 (entry 511), the sprites at
unk_C / 16 and unk_1C / 16 below the screen offset. While script variable 4 is 0, variable 3
(their brightness) goes up by 1 a frame to 0x80. Both offsets scroll against the player's z
step, the second at half the speed, and wrap in -0x800..0
================
*/
void func_801542FC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         step;
    s32         dy;
    s32         bright;
    s32         j;

    ot = arg->unk_0[0] + 511;
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    step = D_8015F634->unk_18->unk_410->unk_8;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    addPrim( ot, &D_80157A80[buf] );
    for ( j = 0; j < 2; j++ ) {
        sprt = &D_801579B8[buf][j];
        if ( j == 0 ) {
            dy = rec->unk_C / 16;
        } else {
            dy = rec->unk_1C / 16;
        }
        setXY0( sprt, x, dy + y );
        if ( D_8015F634->unk_44->unk_0[4].n == 0 && D_8015F634->unk_44->unk_0[3].n != 0x80 ) {
            D_8015F634->unk_44->unk_0[3].n++;
        }
        bright = D_8015F634->unk_44->unk_0[3].n;
        setRGB0( sprt, bright, bright, bright );
        addPrim( ot, sprt );
        addPrim( ot, &D_80157A08[buf][j] );
    }
    addPrim( ot, &D_801579A0[buf] );
    rec->unk_C -= ( step << 4 ) >> 1;
    rec->unk_1C -= ( step << 4 ) >> 2;
    if ( rec->unk_C < -0x800 ) {
        rec->unk_C += 0x800;
    }
    if ( rec->unk_1C < -0x800 ) {
        rec->unk_1C += 0x800;
    }
    if ( rec->unk_C > 0 ) {
        rec->unk_C -= 0x800;
    }
    if ( rec->unk_1C > 0 ) {
        rec->unk_1C -= 0x800;
    }
}

/*
================
func_801545D0

Starts streak i again: at a random point of the screen (x -160..159, y -120..119, z 512..1023)
for both ends, with a random speed 8..15 and z / speed steps
================
*/
void func_801545D0( s32 i )
{
    D_80156D18[i].unk_0.vx = D_80156D18[i].unk_8.vx = D_8015F634->rand() % 320 - 160;
    D_80156D18[i].unk_0.vy = D_80156D18[i].unk_8.vy = D_8015F634->rand() % 240 - 120;
    D_80156D18[i].unk_0.vz = D_80156D18[i].unk_8.vz = D_8015F634->rand() % 512 + 512;
    D_80156D18[i].unk_20 = D_80156D18[i].unk_22 = D_8015F634->rand() % 8 + 8;
    D_80156D18[i].unk_24 = 0;
    D_80156D18[i].unk_26 = 0;
    D_80156D18[i].unk_18 = 0;
    D_80156D18[i].unk_1A = 0;
    D_80156D18[i].unk_1C = D_80156D18[i].unk_0.vz / D_80156D18[i].unk_20;
}

/*
================
func_801547D8

Starts streak i's tile again at a random point of the screen (x -160..159, y -120..119): while
script variable 1 is 0 at z 256..511 with a speed of 12..19, else at z 128..255 with 24..31; z /
speed steps, and the speed then 5 (15) more
================
*/
void func_801547D8( s32 i )
{
    D_80156D18[i].unk_10.vx = D_8015F634->rand() % 320 - 160;
    D_80156D18[i].unk_10.vy = D_8015F634->rand() % 240 - 120;
    if ( D_8015F634->unk_44->unk_0[1].n == 0 ) {
        D_80156D18[i].unk_10.vz = D_8015F634->rand() % 256 + 256;
        D_80157718[i].unk_8 = D_8015F634->rand() % 8 + 12;
    } else {
        D_80157718[i].unk_8 = D_8015F634->rand() % 8 + 24;
        D_80156D18[i].unk_10.vz = D_8015F634->rand() % 128 + 128;
    }
    D_80157718[i].unk_0 = 0;
    D_80157718[i].unk_2 = 0;
    D_80157718[i].unk_4 = D_80156D18[i].unk_10.vz / D_80157718[i].unk_8;
    if ( D_8015F634->unk_44->unk_0[1].n == 0 ) {
        D_80157718[i].unk_8 += 5;
    } else {
        D_80157718[i].unk_8 += 15;
    }
}

/*
================
func_80154AB8

Init handler: the turn, move (0, 0, 0x200) and scale (1.0) of func_80154FD4 and the colour pick
D_80157A98 start again; the first free record takes handler n, and both buffers' 64 lines
(semi-transparent, grey 128; func_801545D0) and 64 tiles (2 x 2, semi-transparent, grey 128;
func_801547D8) are set up
================
*/
void func_80154AB8( s32 n )
{
    unk800D2D38_t   *rec;
    LINE_F2         *line;
    TILE            *tile;
    s32             i;
    s32             buf;
    s32             k;

    D_80157A38.vx = 0;
    D_80157A38.vy = 0;
    D_80157A38.vz = 0;
    D_80157A50.vx = 0;
    D_80157A50.vy = 0;
    D_80157A50.vz = 0x200;
    D_80157A40.vx = 0x1000;
    D_80157A40.vy = 0x1000;
    D_80157A40.vz = 0x1000;
    D_80157A98 = 0;
    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setLineF2 / setTile and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 3 and no link,
            // and code 0x42 / 0x62 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 64; k++ ) {
                    func_801545D0( k );
                    line = &D_80157AA0[buf][k];
                    line->tag = 3 << 24;
                    setcode( line, 0x42 );
                    setRGB0( line, 128, 128, 128 );
                    func_801547D8( k );
                    tile = &D_80155948[buf][k];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x62 );
                    setWH( tile, 2, 2 );
                    setRGB0( tile, 128, 128, 128 );
                }
            }
            return;
        }
    }
}

/*
================
func_80154C40

Moves the 64 streaks: the line's first point by the step (unk_18, unk_1A, unk_1C; z towards the
eye), and once its count unk_22 has run out (unk_24 set; it starts again at unk_20) the second;
when both have arrived the streak starts again (func_801545D0), and is hidden (unk_26) while
script variable 2 is 1. The tiles move by their own steps and start again (func_801547D8) when
their count runs out
================
*/
void func_80154C40( void )
{
    s32 i;

    for ( i = 0; i < 64; i++ ) {
        if ( D_80156D18[i].unk_24 == 0 ) {
            D_80156D18[i].unk_0.vx += D_80156D18[i].unk_18;
            D_80156D18[i].unk_0.vy += D_80156D18[i].unk_1A;
            D_80156D18[i].unk_0.vz -= D_80156D18[i].unk_1C;
        } else {
            D_80156D18[i].unk_8.vx += D_80156D18[i].unk_18;
            D_80156D18[i].unk_8.vy += D_80156D18[i].unk_1A;
            D_80156D18[i].unk_8.vz -= D_80156D18[i].unk_1C;
        }
        if ( D_80156D18[i].unk_22 != 0 ) {
            D_80156D18[i].unk_22--;
        } else {
            D_80156D18[i].unk_24 = 1;
            D_80156D18[i].unk_22 = D_80156D18[i].unk_20;
        }
        if ( D_80156D18[i].unk_22 == 0 && D_80156D18[i].unk_24 == 1 ) {
            func_801545D0( i );
            if ( D_8015F634->unk_44->unk_0[2].n == 1 ) {
                D_80156D18[i].unk_26 = 1;
            }
        }
        D_80156D18[i].unk_10.vx += D_80157718[i].unk_0;
        D_80156D18[i].unk_10.vy += D_80157718[i].unk_2;
        D_80156D18[i].unk_10.vz -= D_80157718[i].unk_4;
        if ( --D_80157718[i].unk_8 == 0 ) {
            func_801547D8( i );
        }
    }
}

/*
================
func_80154F1C

Gives the line and the tile colour D_80157A98 mod 7 of D_801558C8. i (their index) is not read
================
*/
void func_80154F1C( LINE_F2 *line, TILE *tile, s32 i )
{
    s32 k;

    k = D_80157A98 % 7;
    setRGB0( line, D_801558C8[k][0], D_801558C8[k][2], D_801558C8[k][1] );
    setRGB0( tile, D_801558C8[k][0], D_801558C8[k][2], D_801558C8[k][1] );
}

/*
================
func_80154FD4

Update handler: unless main's flag 0x40000000 is set, turns the streaks (by -8 a frame down to
-0x400 about x while script variable 0 is 1), scales and moves them (D_80157A38, D_80157A40,
D_80157A50 through D_80157A60), and adds every streak's line (unless hidden) and tile, in its
colour, to entry 509 of the first ordering table; then moves them (func_80154C40) and the
colour pick D_80157A98 on
================
*/
void func_80154FD4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    LINE_F2 *line;
    TILE    *tile;
    s32     i;

    ot = &arg->unk_0[0][509];
    if ( D_8015F634->unk_10 & 0x40000000 ) {
        return;
    }
    if ( D_8015F634->unk_44->unk_0[0].n == 1 && D_80157A38.vx != -0x400 ) {
        D_80157A38.vx -= 8;
    }
    D_8015F634->RotMatrix( &D_80157A38, &D_80157A60 );
    D_8015F634->ScaleMatrix( &D_80157A60, &D_80157A40 );
    D_8015F634->TransMatrix( &D_80157A60, &D_80157A50 );
    gte_SetRotMatrix( &D_80157A60 );
    gte_SetTransMatrix( &D_80157A60 );
    for ( i = 0; i < 64; i++ ) {
        line = &D_80157AA0[buf][i];
        tile = &D_80155948[buf][i];
        func_80154F1C( line, tile, i );
        if ( D_80156D18[i].unk_26 == 0 ) {
            gte_ldv0( &D_80156D18[i].unk_0 );
            gte_rtps();
            gte_stsxy( &line->x0 );
            gte_ldv0( &D_80156D18[i].unk_8 );
            gte_rtps();
            gte_stsxy( &line->x1 );
            addPrim( ot, line );
        }
        gte_ldv0( &D_80156D18[i].unk_10 );
        gte_rtps();
        gte_stsxy( &tile->x0 );
        addPrim( ot, tile );
    }
    func_80154C40();
    D_80157A98++;
}

/*
================
func_801552A0

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 func_801552A0( s32 kind )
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
func_801552FC

Init handler: takes the first free record for handler n, without an animation, at the place of
the actor of kind 58, 32 on in z (in 16ths), with a step of 4 per unit in the direction of
script variable 5 (unk_14 its sine, unk_16 its cosine part; as cdstg087's func_801567C4)
================
*/
void func_801552FC( s32 n )
{
    unk800D2D38_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = D_80156148;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            actor = func_801552A0( 58 );
            rec->unk_8 = D_8015F634->unk_2C[actor].unk_3C.unk_4 << 4;
            rec->unk_C = ( D_8015F634->unk_2C[actor].unk_3C.unk_8 + 32 ) << 4;
            dir = D_8015F634->unk_44->unk_0[5].n;
            rec->unk_14 = D_8015F634->rsin( dir ) / 1024 * 16;
            rec->unk_16 = D_8015F634->rcos( dir ) / 1024 * 16;
            return;
        }
    }
}

/*
================
func_80155420

Update handler of func_801552FC's record: unless main's flags 0x60000000, puts the actor of kind
59 at the record's place, then moves the place by its step. A record with a negative id ends
(as cdstg088's func_801530AC)
================
*/
void func_80155420( unk800D2D38_t *rec )
{
    s32 actor;

    if ( D_8015F634->unk_10 & 0x60000000 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    actor = func_801552A0( 59 );
    D_8015F634->unk_2C[actor].unk_3C.unk_4 = rec->unk_8 / 16;
    D_8015F634->unk_2C[actor].unk_3C.unk_8 = rec->unk_C / 16;
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
}

// the handlers main runs, by script argument
unkStageHandler_t D_801558F4[4] = {
    { func_80153C4C, func_80153DF0 },
    { func_8015407C, func_801542FC },
    { func_80154AB8, func_80154FD4 },
    { func_801552FC, func_80155420 },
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
        D_801558F4[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_801558F4[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
