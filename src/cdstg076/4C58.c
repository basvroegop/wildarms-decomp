// 4C58.c -- BIN\CDSTG.BIN entry 76, the program of map 76; placeholder unit name (R7)
// Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg076/4C58.h"

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F040);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F088);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F08C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F128);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F12C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F130);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F1D4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F1D8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F304);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F308);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F658);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_8014F65C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151EC0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151EC4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151EC8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151ECC);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FD0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FD4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FD8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FE4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/4C58", D_80151FE8);

/*
================
func_80153C58

Init handler: points D_8015DE50 at the work area D_80159A00; unless a record of handler 1
runs already, takes the first free record for handler n and sets up both buffers' two black
tiles
================
*/
void func_80153C58( s32 n )
{
    unk800D2D38_t   *rec;
    TILE            *tile;
    s32             i;
    s32             buf;
    s32             j;

    D_8015DE50 = &D_80159A00;
    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 1 ) {
            return;
        }
    }
    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setTile stores the length alone (sb); retail writes the
            // whole tag word, length 3 and no link, then code 0x61
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    tile = &D_8015DE50->unk_0[buf][j];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x61 );
                    setRGB0( tile, 0, 0, 0 );
                }
            }
            return;
        }
    }
}

/*
================
func_80153D38

Update handler of func_80153C58's record: adds the buffer's two tiles to ordering table 3
(entry 1), 320 x 64 at the top and the bottom of the screen
================
*/
void func_80153D38( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    TILE    *tile;
    u_long  *ot;
    s32     x;
    s32     y;
    s32     j;

    ot = &arg->unk_0[3][1];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY - 32;
    for ( j = 0; j < 2; j++ ) {
        tile = &D_8015DE50->unk_0[buf][j];
        tile->y0 = y;
        y += 208;
        tile->x0 = x;
        setWH( tile, 320, 64 );
        addPrim( ot, tile );
    }
}

/*
================
func_80153DDC

Init handler: takes the first free record for handler n (unk_8 32, unk_C 0x200, unk_10 and
unk_1A cleared) and sets up both buffers' ten semi-transparent sprites (32 x 176, each with the
texture area of its kind D_80156604 and that area's texture window), their draw mode, and the
whole page's texture window (as cdstg064's func_80159EB8)
================
*/
void func_80153DDC( s32 n )
{
    RECT            tw[7] = { { 0, 0, 256, 32 }, { 0, 0, 256, 32 }, { 0, 32, 256, 32 },
                              { 0, 32, 256, 32 }, { 0, 0, 256, 32 }, { 0, 0, 256, 32 },
                              { 0, 0, 256, 256 } };
    unk800D2D38_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             kind;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 32;
            rec->unk_C = 0x200;
            rec->unk_10 = 0;
            rec->unk_1A = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans( sprt, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 10; j++ ) {
                    sprt = &D_8015DE50->unk_40[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 486 );
                    kind = D_80156604[j];
                    setUV0( sprt, D_80156618[kind].x, D_80156618[kind].y );
                    setWH( sprt, 32, 176 );
                    setStgTexWindow( &D_8015DE50->unk_1E8[buf][j], &tw[kind] );
                }
                setStgDrawMode( &D_8015DE50->unk_1D0[buf], 0, 1, getTPage( 1, 1, 704, 0 ) );
                setStgTexWindow( &D_8015DE50->unk_2D8[buf], &tw[6] );
            }
            return;
        }
    }
}

/*
================
func_801540C0

Update handler of func_80153DDC's record (a record turned off is freed): adds the ten sprites, a
row 32 apart scrolled down by unk_C / 16 and shaken with the view, with their texture windows
inside the whole page's and the draw mode, to entry 511 of the first ordering table; the scroll
runs up by unk_8 and wraps at 0x200, and while unk_1A is 1 the speed drops by 1 every 8 frames
down to 0 (as cdstg064's func_8015A25C)
================
*/
void func_801540C0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     shakex;
    s32     shakey;
    s32     top;
    s32     j;

    ot = &arg->unk_0[0][511];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    shakex = D_8015F634->unk_5C->offsets[D_8015F634->unk_5C->shakeX.half.step];
    shakey = D_8015F634->unk_5C->offsets[D_8015F634->unk_5C->shakeY.half.step];
    top = rec->unk_C / 16;
    addPrim( ot, &D_8015DE50->unk_2D8[buf] );
    for ( j = 0; j < 10; j++ ) {
        sprt = &D_8015DE50->unk_40[buf][j];
        setXY0( sprt, j * 32 + x + shakex, top + y + shakey );
        addPrim( ot, sprt );
        addPrim( ot, &D_8015DE50->unk_1E8[buf][j] );
    }
    addPrim( ot, &D_8015DE50->unk_1D0[buf] );
    rec->unk_C -= rec->unk_8;
    if ( rec->unk_C / 16 <= 0 ) {
        rec->unk_C += 0x200;
    }
    if ( rec->unk_1A == 1 && rec->unk_8 != 0 && !( ++rec->unk_10 & 7 ) ) {
        rec->unk_8--;
    }
}

/*
================
func_80154358

Sets unk_1A of the first record of handler 2
================
*/
void func_80154358( void )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 2 ) {
            rec->unk_1A = 1;
            return;
        }
    }
}

/*
================
func_8015439C

Starts point i of the work area again: at 0, -256, with a random z and unk_6 in -120..119
================
*/
void func_8015439C( s32 i )
{
    D_8015DE50->unk_3B20[i].unk_0 = 0;
    D_8015DE50->unk_3B20[i].unk_2 = -256;
    D_8015DE50->unk_3B20[i].unk_4 = D_8015F634->rand() % 240 - 120;
    D_8015DE50->unk_3B20[i].unk_6 = D_8015F634->rand() % 240 - 120;
}

/*
================
func_8015448C

Init handler: takes the first free record for handler n, clears the work area's unk_3AF0, and
starts the 128 points (func_8015439C) with their counters 4 apart, moves and scales, and both
buffers' quads (semi-transparent, an 8 x 8 texel)
================
*/
void func_8015448C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            D_8015DE50->unk_3AF0.vx = D_8015DE50->unk_3AF0.vy = D_8015DE50->unk_3AF0.vz = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 128; k++ ) {
                    func_8015439C( k );
                    D_8015DE50->unk_3F20[k] = k * 4;
                    D_8015DE50->unk_2AF0[k].vx = 0;
                    D_8015DE50->unk_2AF0[k].vy = 0;
                    D_8015DE50->unk_2AF0[k].vz = 0x200;
                    D_8015DE50->unk_32F0[k].vx = 0x800;
                    D_8015DE50->unk_32F0[k].vy = 0x800;
                    D_8015DE50->unk_32F0[k].vz = 0x1000;
                    poly = &D_8015DE50->unk_2F0[buf][k];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->clut = getClut( 0, 497 );
                    setUV4( poly, 0, 0, 8, 0, 0, 8, 8, 8 );
                }
            }
            return;
        }
    }
}

/*
================
func_801545F0

Update handler of func_8015448C's record (a record turned off is freed): every point's counter
runs down; below 5 the point moves by its step (its quad's move from the point, in 16ths, and its
scale grows by 0x80), and once negative its quad is turned, scaled and moved through the GTE and
added to entry 1 of the fourth ordering table. Below -20, or 168 / 80 off the middle, the point
starts again (func_8015439C) from 16 up, at half size, after 10 frames
================
*/
void func_801545F0( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         k;

    ot = &arg->unk_0[3][1];
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    for ( k = 0; k < 128; k++ ) {
        if ( --D_8015DE50->unk_3F20[k] >= 5 ) {
            continue;
        }
        if ( D_8015DE50->unk_3F20[k] < -20 || ABS( D_8015DE50->unk_2AF0[k].vx ) >= 168 ||
             ABS( D_8015DE50->unk_2AF0[k].vy ) >= 80 ) {
            func_8015439C( k );
            D_8015DE50->unk_2AF0[k].vy = -16;
            D_8015DE50->unk_32F0[k].vy = D_8015DE50->unk_32F0[k].vx = 0x400;
            D_8015DE50->unk_2AF0[k].vx = 0;
            D_8015DE50->unk_3F20[k] = 10;
            continue;
        }
        D_8015DE50->unk_2AF0[k].vx = D_8015DE50->unk_3B20[k].unk_0 / 16;
        D_8015DE50->unk_2AF0[k].vy = D_8015DE50->unk_3B20[k].unk_2 / 16;
        D_8015DE50->unk_3B20[k].unk_0 += D_8015DE50->unk_3B20[k].unk_4;
        D_8015DE50->unk_3B20[k].unk_2 += D_8015DE50->unk_3B20[k].unk_6;
        D_8015DE50->unk_32F0[k].vx += 0x80;
        D_8015DE50->unk_32F0[k].vy += 0x80;
        if ( D_8015DE50->unk_3F20[k] < 0 ) {
            // the turn is a VECTOR (func_8015448C clears it as three words), handed over as is
            D_8015F634->RotMatrix( &D_8015DE50->unk_3AF0, &D_8015DE50->unk_3B00 );
            D_8015F634->ScaleMatrix( &D_8015DE50->unk_3B00, &D_8015DE50->unk_32F0[k] );
            D_8015F634->TransMatrix( &D_8015DE50->unk_3B00, &D_8015DE50->unk_2AF0[k] );
            gte_SetRotMatrix( &D_8015DE50->unk_3B00 );
            gte_SetTransMatrix( &D_8015DE50->unk_3B00 );
            poly = &D_8015DE50->unk_2F0[buf][k];
            gte_ldv0( &D_80156648[0] );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            gte_ldv0( &D_80156648[1] );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            gte_ldv0( &D_80156648[2] );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            gte_ldv0( &D_80156648[3] );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            addPrim( ot, poly );
        }
    }
}

/*
================
func_80154958

Init handler: takes the first free record for handler n, without an animation and with unk_8
cleared, sets up both buffers' four semi-transparent textured quads of the work area, and keeps
layer record 0's place (D_8015DE8C, D_8015E290; as cdstg096's func_80156C9C)
================
*/
void func_80154958( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            rec->unk_8 = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, then code
            // 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 4; j++ ) {
                    poly = &D_8015DE50->unk_4020[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 3, 384, 0 );
                    poly->clut = getClut( 0, 481 );
                    setUV4( poly, 0, 200, 127, 200, 0, 240, 127, 240 );
                }
            }
            D_8015DE8C = D_8015F634->unk_1C[0]->scrollX;
            D_8015E290 = D_8015F634->unk_1C[0]->scrollY;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg076/nonmatchings/4C58", func_80154A5C);

#ifdef NON_MATCHING
/*
================
func_80154A5C

Update handler of func_80154958's record: adds the four quads (the second and fourth mirrored)
at the scroll unk_8 and script variable 0 below the screen offset, with layer record 0's move
since the init (D_8015E290), to entry 1 of ordering table 2; the scroll goes 32 to the left per
frame and wraps at -512

Parked, 50 words (LCS) off, the same length as retail (2026-12-17): addPrim through the loop
pointer poly (one giv, as retail's t0; addPrim on &unk_4020[buf][j] reloaded D_8015DE50 and gave
two givs, 93 off). Left are registers, all one off from retail's: the layer's unk_10 (loaded early,
used after the x stores) takes t0 where retail has a1, because local-alloc gives block 2's
D_8015DE50 a1 and D_8015F634 a0 (retail a0 and a3). The place of poly's assignment (before the
stores, before dx, in the for) and stores through poly[k] (worse) were compiled
================
*/
void func_80154A5C( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    s32         x;
    s32         y;
    s32         dy;
    s32         dx;
    s32         left;
    s32         top;
    s32         j;
    POLY_FT4    *poly;

    ot = &arg->unk_0[2][1];
    y = D_8015F634->unk_3C->screenY;
    x = D_8015F634->unk_3C->screenX;
    dy = D_8015F634->unk_44->unk_0[0].n;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    dx = rec->unk_8;
    y += D_8015E290 - D_8015F634->unk_1C[0]->scrollY;
    top = dy + 36 + y;
    left = dx + x;
    setXYWH( &D_8015DE50->unk_4020[buf][0], left, top, 256, 140 );
    setXY4( &D_8015DE50->unk_4020[buf][1], dx + 512 + x, top, dx + 256 + x, top,
            dx + 512 + x, dy + 176 + y, dx + 256 + x, dy + 176 + y );
    left = dx + 512 + x;
    setXYWH( &D_8015DE50->unk_4020[buf][2], left, top, 256, 140 );
    setXY4( &D_8015DE50->unk_4020[buf][3], dx + 1024 + x, top, dx + 768 + x, top,
            dx + 1024 + x, dy + 176 + y, dx + 768 + x, dy + 176 + y );
    poly = D_8015DE50->unk_4020[buf];
    for ( j = 0; j < 4; j++, poly++ ) {
        addPrim( ot, poly );
    }
    rec->unk_8 -= 32;
    if ( rec->unk_8 < -511 ) {
        rec->unk_8 += 512;
    }
}
#endif

/*
================
func_80154C08

Init handler: takes the first free record for handler n and sets up both buffers' shaded band
(black at the top, 0x2D grey at the bottom, subtractive) and its draw mode
================
*/
void func_80154C08( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x3A
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &D_8015DE50->unk_4160[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0, 0, 0 );
                setRGB1( poly, 0, 0, 0 );
                setRGB2( poly, 0x2D, 0x2D, 0x2D );
                setRGB3( poly, 0x2D, 0x2D, 0x2D );
                setStgDrawMode( &D_8015DE50->unk_41A8[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
func_80154CE4

Update handler of func_80154C08's record: adds the buffer's band (320 x 144, 32 below the top of
the screen) and its draw mode to ordering table 3 (entry 1)
================
*/
void func_80154CE4( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    s32     x;
    s32     y;

    ot = arg->unk_0[3];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    setXY4( &D_8015DE50->unk_4160[buf], x, y + 32, x + 320, y + 32, x, y + 176, x + 320, y + 176 );
    addPrim( &ot[1], &D_8015DE50->unk_4160[buf] );
    addPrim( &ot[1], &D_8015DE50->unk_41A8[buf] );
}

/*
================
func_80154DDC

Init handler: takes the first free record for handler n; for handler 6 (unk_8 0) both buffers'
black tile and its draw mode, else (unk_8 255) the white tile and its own
================
*/
void func_80154DDC( s32 n )
{
    unk800D2D38_t   *rec;
    TILE            *tile;
    s32             i;
    s32             buf;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            // RULE-EXCEPTION: R31, setTile and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 3 and no link, and code 0x63 once
            if ( n == 6 ) {
                rec->unk_8 = 0;
                for ( buf = 0; buf < 2; buf++ ) {
                    tile = &D_8015DE50->unk_41C0[buf];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x63 );
                    setRGB0( tile, 0, 0, 0 );
                    setStgDrawMode( &D_8015DE50->unk_41E0[buf], 0, 0, getTPage( 0, 1, 0, 0 ) );
                }
            } else {
                rec->unk_8 = 255;
                for ( buf = 0; buf < 2; buf++ ) {
                    tile = &D_8015DE50->unk_41F8[buf];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x63 );
                    setRGB0( tile, 255, 255, 255 );
                    setStgDrawMode( &D_8015DE50->unk_4218[buf], 0, 0, getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
func_80154F04

Update handler of func_80154DDC's record (a record turned off is freed): adds its tile (320 x 144,
32 below the view's origin, grey unk_8) and draw mode to entry 1 of the fourth ordering table;
handler 6's (black) brightens by 4 a frame up to 255, the other (white) darkens by 2 down to 0
================
*/
void func_80154F04( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long  *ot;
    TILE    *tile;
    s32     x;
    s32     y;
    s32     bright;

    ot = arg->unk_0[3];
    x = D_8015F634->unk_3C->screenX;
    y = D_8015F634->unk_3C->screenY;
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    bright = rec->unk_8;
    if ( rec->unk_4 == 6 ) {
        tile = &D_8015DE50->unk_41C0[buf];
        setXY0( tile, x, y + 32 );
        setRGB0( tile, bright, bright, bright );
        setWH( tile, 320, 144 );
        addPrim( &ot[1], tile );
        addPrim( &ot[1], &D_8015DE50->unk_41E0[buf] );
        rec->unk_8 += 4;
        if ( rec->unk_8 >= 256 ) {
            rec->unk_8 = 255;
        }
    } else {
        tile = &D_8015DE50->unk_41F8[buf];
        setXY0( tile, x, y + 32 );
        setRGB0( tile, bright, bright, bright );
        setWH( tile, 320, 144 );
        addPrim( &ot[1], tile );
        addPrim( &ot[1], &D_8015DE50->unk_4218[buf] );
        rec->unk_8 -= 2;
        if ( rec->unk_8 < 0 ) {
            rec->unk_8 = 0;
        }
    }
}

/*
================
func_801550F4

Init handler: takes the first free record for handler n with unk_1A cleared, and starts main's
colour fade: on, 0x7FFF, colours 160, 160 and 128 x 4
================
*/
void func_801550F4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             i;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_1A = 0;
            D_8015F634->unk_34->unk_0 = 1;
            D_8015F634->unk_34->unk_2 = 0x7FFF;
            D_8015F634->unk_34->unk_6 = D_8015F634->unk_34->unk_8 = 160;
            D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = 128;
            D_8015F634->unk_34->unk_E = D_8015F634->unk_34->unk_10 = 128;
            rec->unk_0 = NULL;
            return;
        }
    }
}

/*
================
func_801551A0

Update handler of func_801550F4's record: the fade's last four colours swing by 24 around 96
with the cosine of the record's angle unk_1A (up by 64 a frame), and the first layer record
gets flags 3
================
*/
void func_801551A0( unk800D2D38_t *rec )
{
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    rec->unk_14 = D_8015F634->rcos( rec->unk_1A ) * 24 / 4096 + 96;
    rec->unk_1A += 64;
    D_8015F634->unk_34->unk_2 = 0x7FFF;
    D_8015F634->unk_34->unk_A = D_8015F634->unk_34->unk_C = D_8015F634->unk_34->unk_E =
        D_8015F634->unk_34->unk_10 = rec->unk_14;
    D_8015F634->unk_1C[0]->flags |= 3;
}

/*
================
func_80155270

Starts up to 16 free records with handler n: random unk_14 and unk_16 (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in unk_18 and a random delay of 1..64 frames in unk_1E (as
cdstg005's func_8015D904)
================
*/
void func_80155270( s32 n )
{
    unk800D2D38_t *rec;
    s32 count;
    s32 i;

    rec = D_80158FF8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 16 ) {
            return;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_14 =
                ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_16 =
                ( D_8015F634->rsin( 0x600 ) << 2 ) * ( D_8015F634->rand() % 4 + 1 ) / 4096 * 16;
            rec->unk_18 = i;
            count++;
            rec->unk_1E = ( D_8015F634->rand() & 0x3F ) + 1;
            rec->unk_1A = 0;
            rec->unk_1C = 0;
            rec->unk_0 = NULL;
        }
    }
}

/*
================
func_80155420

A drifting particle (cdstg027's func_8015EECC without main's flags test): a record turned off
is freed at once; after its delay unk_1E it takes animation record unk_18 (resource 403, entry
1) at a random place; then it moves by unk_14 / unk_16 (in 1/64) against the player's step, and
starts again at the top once it leaves the screen
================
*/
void func_80155420( unk800D2D38_t *rec )
{
    unkActorAnim_t *anim;

    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    if ( rec->unk_1E != 0 ) {
        if ( --rec->unk_1E == 0 ) {
            anim = &D_801593F8[rec->unk_18];
            rec->unk_0 = anim;
            anim->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 1;
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = ( D_8015F634->rand() & 0x7F ) + 88;
            rec->unk_0->unk_26.vz = 0;
        }
    } else {
        rec->unk_1A += rec->unk_14;
        rec->unk_1C += rec->unk_16;
        rec->unk_0->unk_26.vx += rec->unk_1A >> 6;
        rec->unk_0->unk_26.vy -= rec->unk_1C >> 6;
        rec->unk_0->unk_26.vx -= D_8015F634->unk_18->unk_410->unk_4;
        rec->unk_0->unk_26.vy -= D_8015F634->unk_18->unk_410->unk_8;
        rec->unk_1A &= 0x3F;
        rec->unk_1C &= 0x3F;
        if ( rec->unk_0->unk_26.vy < -104 || rec->unk_0->unk_26.vx > 160 ) {
            rec->unk_0->unk_26.vx = D_8015F634->rand() % 320 - 320;
            rec->unk_0->unk_26.vy = 88;
        }
    }
}

/*
================
func_80155698

Gives the record a random speed (8..23) in the direction angle: its step unk_1A, unk_1C
================
*/
void func_80155698( unk800D2D38_t *rec, s16 angle )
{
    s32 s;
    s32 c;
    s32 speed;

    s = D_8015F634->rsin( angle );
    c = D_8015F634->rcos( angle );
    speed = D_8015F634->rand() % 16 + 8;
    rec->unk_1A = speed * c / 4096;
    rec->unk_1C = speed * s / 4096;
}

/*
================
func_80155778

Init handler: takes the first 24 free records for handler n, at script variables 0, 1 (in
tiles), each going out in its own direction (170 apart) for 64 frames, with its own animation
record (resource 403, entry 6)
================
*/
void func_80155778( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80158FF8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            func_80155698( rec, count * 170 );
            rec->unk_14 = D_8015F634->unk_44->unk_0[0].n * 16;
            rec->unk_16 = D_8015F634->unk_44->unk_0[1].n * 16;
            rec->unk_18 = 64;
            rec->unk_0 = &D_801593F8[i];
            rec->unk_0->unk_16 = 0x1000;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 6;
            count++;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_801558B4

Update handler of func_80155778's records: unless main's flags 0xE0000004, keeps the animation
at the record's place (in 16ths) on the screen, moves the record by its step, and ends it once
its frames unk_18 have run out
================
*/
void func_801558B4( unk800D2D38_t *rec )
{
    fldLayer_t *layer;

    layer = D_8015F634->unk_1C[0];
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    rec->unk_0->unk_26.vx = rec->unk_14 / 16 - layer->scrollX - 160;
    rec->unk_0->unk_26.vy = rec->unk_16 / 16 - layer->scrollY - 120;
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C;
    if ( --rec->unk_18 == 0 ) {
        rec->unk_4 = 0;
    }
}

/*
================
func_8015596C

Starts the record over at a random place (x -64..63, y -104..-199, in 16ths) with a random
step (x -24..23, y 64..127)
================
*/
void func_8015596C( unk800D2D38_t *rec )
{
    rec->unk_14 = ( D_8015F634->rand() % 128 - 64 ) * 16;
    rec->unk_16 = ( -104 - D_8015F634->rand() % 96 ) * 16;
    rec->unk_1A = D_8015F634->rand() % 48 - 24;
    rec->unk_1C = D_8015F634->rand() % 64 + 64;
}

/*
================
func_80155AA4

Init handler: takes the first 28 free records for handler n, each started over by
func_8015596C, with its own animation record (resource 403, entry 10)
================
*/
void func_80155AA4( s32 n )
{
    unk800D2D38_t   *rec;
    s32             count;
    s32             i;

    rec = D_80158FF8;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 28 ) {
            break;
        }
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            func_8015596C( rec );
            rec->unk_0 = &D_801593F8[i];
            rec->unk_0->unk_16 = 0x1002;
            rec->unk_0->unk_1D = 1;
            rec->unk_0->unk_10 = 403;
            rec->unk_0->unk_14 = 10;
            count++;
            rec->unk_0->unk_26.vz = 0;
        }
    }
}

/*
================
func_80155B8C

Update handler of func_80155AA4's records: unless main's flags 0xE0000004, keeps the animation
at the record's place (in 16ths) and moves the record by its step; below y 0x580 it starts
over at the top (y -0x680) with its animation restarted
================
*/
void func_80155B8C( unk800D2D38_t *rec )
{
    if ( D_8015F634->unk_10 & 0xE0000004 ) {
        return;
    }
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
    }
    rec->unk_0->unk_26.vx = rec->unk_14 / 16;
    rec->unk_0->unk_26.vy = rec->unk_16 / 16;
    rec->unk_14 += rec->unk_1A;
    rec->unk_16 += rec->unk_1C;
    if ( rec->unk_16 >= 0x580 ) {
        func_8015596C( rec );
        rec->unk_16 = -0x680;
        rec->unk_0->unk_1A = -1;
        rec->unk_0->unk_18 = 0;
    }
}

/*
================
func_80155C70

Starts point i of D_8015DE90 again: x -250..249, y -200..199, z 0x1000
================
*/
void func_80155C70( s32 i )
{
    D_8015DE90[i].vx = D_8015F634->rand() % 500 - 250;
    D_8015DE90[i].vy = D_8015F634->rand() % 400 - 200;
    D_8015DE90[i].vz = 0x1000;
}

/*
================
func_80155D5C

Init handler: takes the first free record for handler n, clears the turn D_8015DE38, sets the
translation (0, -64, 512) and the scale (1.5, 1.5, 1), and starts the 128 points of
D_8015DE90 with their quads (8 x 8) in both buffers and their order D_80158EF8 (4 i)
================
*/
void func_80155D5C( s32 n )
{
    unk800D2D38_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = D_80158FF8;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->unk_4 == 0 ) {
            rec->unk_4 = n;
            rec->unk_0 = NULL;
            D_8015DE38.vx = 0;
            D_8015DE38.vy = 0;
            D_8015DE38.vz = 0;
            D_8015DE58.vx = 0;
            D_8015DE58.vy = -64;
            D_8015DE58.vz = 512;
            D_8015DE40.vx = 0x1800;
            D_8015DE40.vy = 0x1800;
            D_8015DE40.vz = 0x1000;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 128; j++ ) {
                    func_80155C70( j );
                    D_80158EF8[j] = j * 4;
                    poly = &D_801566F8[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->clut = getClut( 0, 497 );
                    setUV4( poly, 0, 0, 8, 0, 0, 8, 8, 8 );
                }
            }
            return;
        }
    }
}

/*
================
func_80155EDC

Update handler of func_80155D5C's record: turns, scales and moves the points' matrix D_8015DE68
(D_8015DE38, D_8015DE40, D_8015DE58) into the GTE; a point still waiting (D_80158EF8) counts
down and is not drawn, the others come 160 nearer (started again by func_80155C70 at 0x200 or
less) and get their 12 x 12 quad projected around them; then the quads drawn this frame
(D_8015DD38) go into entry 1 of the fourth ordering table
================
*/
void func_80155EDC( unk800D2D38_t *rec, unkStageArg_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    SVECTOR     v;
    s32         i;

    ot = &arg->unk_0[3][1];
    if ( rec->unk_4 < 0 ) {
        rec->unk_4 = 0;
        return;
    }
    D_8015F634->RotMatrix( &D_8015DE38, &D_8015DE68 );
    D_8015F634->ScaleMatrix( &D_8015DE68, &D_8015DE40 );
    D_8015F634->TransMatrix( &D_8015DE68, &D_8015DE58 );
    gte_SetRotMatrix( &D_8015DE68 );
    gte_SetTransMatrix( &D_8015DE68 );
    for ( i = 0; i < 128; i++ ) {
        if ( D_80158EF8[i] != 0 ) {
            D_80158EF8[i]--;
            D_8015DC30[i] = D_8015DE90[i].vz;
            D_8015DD38[i] = -1;
        } else {
            D_8015DE90[i].vz -= 160;
            if ( D_8015DE90[i].vz <= 0x200 ) {
                func_80155C70( i );
            }
            v.vx = D_8015DE90[i].vx - 6;
            v.vy = D_8015DE90[i].vy - 6;
            v.vz = D_8015DE90[i].vz;
            poly = &D_801566F8[buf][i];
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            v.vx = D_8015DE90[i].vx + 6;
            v.vy = D_8015DE90[i].vy - 6;
            v.vz = D_8015DE90[i].vz;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            v.vx = D_8015DE90[i].vx - 6;
            v.vy = D_8015DE90[i].vy + 6;
            v.vz = D_8015DE90[i].vz;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            v.vx = D_8015DE90[i].vx + 6;
            v.vy = D_8015DE90[i].vy + 6;
            v.vz = D_8015DE90[i].vz;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            D_8015DC30[i] = D_8015DE90[i].vz;
            D_8015DD38[i] = i;
        }
    }
    for ( i = 0; i < 128; i++ ) {
        if ( D_8015DD38[i] != -1 ) {
            poly = &D_801566F8[buf][D_8015DD38[i]];
            addPrim( ot, poly );
        }
    }
}

// the handlers main runs, by script argument
unkStageHandler_t D_80156668[12] = {
    { func_80153C58, func_80153D38 },
    { func_80153DDC, func_801540C0 },
    { func_8015448C, func_801545F0 },
    { func_80154958, func_80154A5C },
    { func_80154C08, func_80154CE4 },
    { func_80154DDC, func_80154F04 },
    { func_80154DDC, func_80154F04 },
    { func_801550F4, func_801551A0 },
    { func_80155270, func_80155420 },
    { func_80155778, func_801558B4 },
    { func_80155AA4, func_80155B8C },
    { func_80155D5C, func_80155EDC },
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
        D_80156668[argc - 1].unk_0( argc );
    } else {
        rec = D_8015F634->unk_24;
        if ( rec->unk_4 != 0 ) {
            D_80156668[ABS( rec->unk_4 ) - 1].unk_4( rec, argv, D_8015F634->unk_14 );
        }
    }
}
