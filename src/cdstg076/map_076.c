// map_076.c -- the program of map 76 (nameless: an event with a cocoon); BIN\CDSTG.BIN entry 76.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x4C58 of the program, formerly 4C58.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg076/map_076.h"

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F040);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F088);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F08C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F128);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F12C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F130);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F1D4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F1D8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F304);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F308);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F658);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_8014F65C);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151EC0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151EC4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151EC8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151ECC);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151FD0);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151FD4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151FD8);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151FE4);

INCLUDE_RODATA("asm/cdstg076/nonmatchings/map_076", D_80151FE8);

/*
================
Map_StartLetterbox

Black bars at the top and the bottom of the screen. Start handler: points effectWork at the work
area effectWorkArea; unless a record of handler 1 runs already, takes the first free record for
handler n and sets up both buffers' two black tiles
================
*/
void Map_StartLetterbox( s32 n )
{
    progRec_t   *rec;
    TILE            *tile;
    s32             i;
    s32             buf;
    s32             j;

    effectWork = &effectWorkArea;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setTile stores the length alone (sb); retail writes the
            // whole tag word, length 3 and no link, then code 0x61
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    tile = &effectWork->bars[buf][j];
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
Map_StepLetterbox

Step handler of Map_StartLetterbox's record: adds the buffer's two tiles to ordering table 3
(entry 1), 320 x 64 at the top and the bottom of the screen
================
*/
void Map_StepLetterbox( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    TILE    *tile;
    u_long  *ot;
    s32     x;
    s32     y;
    s32     j;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY - 32;
    for ( j = 0; j < 2; j++ ) {
        tile = &effectWork->bars[buf][j];
        tile->y0 = y;
        y += 208;
        tile->x0 = x;
        setWH( tile, 320, 64 );
        addPrim( ot, tile );
    }
}

/*
================
Map_StartColumnScroll

Start handler: takes the first free record for handler n (workA 32, y 0x200, workB and workF
cleared) and sets up both buffers' ten semi-transparent sprites (32 x 176, each with the texture
area of its kind columnKinds and that area's texture window), their draw mode, and the whole page's
texture window (as cdstg064's Map_StartColumnScroll)
================
*/
void Map_StartColumnScroll( s32 n )
{
    RECT            tw[7] = { { 0, 0, 256, 32 }, { 0, 0, 256, 32 }, { 0, 32, 256, 32 },
                              { 0, 32, 256, 32 }, { 0, 0, 256, 32 }, { 0, 0, 256, 32 },
                              { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             kind;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 32;
            rec->y = 0x200;
            rec->workB = 0;
            rec->workF = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans( sprt, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 10; j++ ) {
                    sprt = &effectWork->columnSprites[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 486 );
                    kind = columnKinds[j];
                    setUV0( sprt, columnKindAreas[kind].x, columnKindAreas[kind].y );
                    setWH( sprt, 32, 176 );
                    setStgTexWindow( &effectWork->columnWindows[buf][j], &tw[kind] );
                }
                setStgDrawMode( &effectWork->columnModes[buf], 0, 1, getTPage( 1, 1, 704, 0 ) );
                setStgTexWindow( &effectWork->columnPages[buf], &tw[6] );
            }
            return;
        }
    }
}

/*
================
Map_StepColumnScroll

Step handler of Map_StartColumnScroll's record (a record turned off is freed): adds the ten
sprites, a row 32 apart scrolled down by y / 16 and shaken with the view, with their texture
windows inside the whole page's and the draw mode, to entry 511 of the first ordering table; the
scroll runs up by workA and wraps at 0x200, and while workF is 1 the speed drops by 1 every 8
frames down to 0 (as cdstg064's Map_StepColumnScroll)
================
*/
void Map_StepColumnScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     shakex;
    s32     shakey;
    s32     top;
    s32     j;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    shakex = mainIface->motion->offsets[mainIface->motion->shakeX.half.step];
    shakey = mainIface->motion->offsets[mainIface->motion->shakeY.half.step];
    top = rec->y / 16;
    addPrim( ot, &effectWork->columnPages[buf] );
    for ( j = 0; j < 10; j++ ) {
        sprt = &effectWork->columnSprites[buf][j];
        setXY0( sprt, j * 32 + x + shakex, top + y + shakey );
        addPrim( ot, sprt );
        addPrim( ot, &effectWork->columnWindows[buf][j] );
    }
    addPrim( ot, &effectWork->columnModes[buf] );
    rec->y -= rec->workA;
    if ( rec->y / 16 <= 0 ) {
        rec->y += 0x200;
    }
    if ( rec->workF == 1 && rec->workA != 0 && !( ++rec->workB & 7 ) ) {
        rec->workA--;
    }
}

/*
================
Map_StopColumnScroll

For a script: lets the running Map_StartColumnScroll effect slow down to a stop (workF 1)
================
*/
void Map_StopColumnScroll( void )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 2 ) {
            rec->workF = 1;
            return;
        }
    }
}

/*
================
Map_ResetSprayPoint

Starts point i of the work area again: at 0, -256, with a random step of -120..119
================
*/
void Map_ResetSprayPoint( s32 i )
{
    effectWork->sprayPoints[i].x = 0;
    effectWork->sprayPoints[i].y = -256;
    effectWork->sprayPoints[i].stepX = mainIface->rand() % 240 - 120;
    effectWork->sprayPoints[i].stepY = mainIface->rand() % 240 - 120;
}

/*
================
Map_StartSpray

128 points that spray out from the middle of the screen and grow. Start handler: takes the first
free record for handler n, clears the points' turn, and starts the 128 points
(Map_ResetSprayPoint) with their counters 4 apart, moves and scales, and both buffers' quads
(semi-transparent, an 8 x 8 texel)
================
*/
void Map_StartSpray( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            effectWork->sprayTurn.vx = effectWork->sprayTurn.vy = effectWork->sprayTurn.vz = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 128; k++ ) {
                    Map_ResetSprayPoint( k );
                    effectWork->sprayCounts[k] = k * 4;
                    effectWork->sprayMoves[k].vx = 0;
                    effectWork->sprayMoves[k].vy = 0;
                    effectWork->sprayMoves[k].vz = 0x200;
                    effectWork->sprayScales[k].vx = 0x800;
                    effectWork->sprayScales[k].vy = 0x800;
                    effectWork->sprayScales[k].vz = 0x1000;
                    poly = &effectWork->sprayQuads[buf][k];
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
Map_StepSpray

Step handler of Map_StartSpray's record (a record turned off is freed): every point's counter runs
down; below 5 the point moves by its step (its quad's move from the point, in 16ths, and its scale
grows by 0x80), and once negative its quad is turned, scaled and moved through the GTE and added
to entry 1 of the fourth ordering table. Below -20, or 168 / 80 off the middle, the point starts
again (Map_ResetSprayPoint) from 16 up, at half size, after 10 frames
================
*/
void Map_StepSpray( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         k;

    ot = &arg->ot[3][1];
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    for ( k = 0; k < 128; k++ ) {
        if ( --effectWork->sprayCounts[k] >= 5 ) {
            continue;
        }
        if ( effectWork->sprayCounts[k] < -20 || ABS( effectWork->sprayMoves[k].vx ) >= 168 ||
             ABS( effectWork->sprayMoves[k].vy ) >= 80 ) {
            Map_ResetSprayPoint( k );
            effectWork->sprayMoves[k].vy = -16;
            effectWork->sprayScales[k].vy = effectWork->sprayScales[k].vx = 0x400;
            effectWork->sprayMoves[k].vx = 0;
            effectWork->sprayCounts[k] = 10;
            continue;
        }
        effectWork->sprayMoves[k].vx = effectWork->sprayPoints[k].x / 16;
        effectWork->sprayMoves[k].vy = effectWork->sprayPoints[k].y / 16;
        effectWork->sprayPoints[k].x += effectWork->sprayPoints[k].stepX;
        effectWork->sprayPoints[k].y += effectWork->sprayPoints[k].stepY;
        effectWork->sprayScales[k].vx += 0x80;
        effectWork->sprayScales[k].vy += 0x80;
        if ( effectWork->sprayCounts[k] < 0 ) {
            // the turn is a VECTOR (Map_StartSpray clears it as three words), handed over as is
            mainIface->RotMatrix( &effectWork->sprayTurn, &effectWork->sprayMatrix );
            mainIface->ScaleMatrix( &effectWork->sprayMatrix, &effectWork->sprayScales[k] );
            mainIface->TransMatrix( &effectWork->sprayMatrix, &effectWork->sprayMoves[k] );
            gte_SetRotMatrix( &effectWork->sprayMatrix );
            gte_SetTransMatrix( &effectWork->sprayMatrix );
            poly = &effectWork->sprayQuads[buf][k];
            gte_ldv0( &sprayCorners[0] );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            gte_ldv0( &sprayCorners[1] );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            gte_ldv0( &sprayCorners[2] );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            gte_ldv0( &sprayCorners[3] );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            addPrim( ot, poly );
        }
    }
}

/*
================
Map_StartRushBand

A mirrored band that rushes to the left. Start handler: takes the first free record for handler n,
without an animation and with workA cleared, sets up both buffers' four semi-transparent textured
quads of the work area, and keeps layer record 0's place (rushBandX, rushBandY; as cdstg096's
Map_StartMirrorBackdrop)
================
*/
void Map_StartRushBand( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, then code
            // 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 4; j++ ) {
                    poly = &effectWork->rushBands[buf][j];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 3, 384, 0 );
                    poly->clut = getClut( 0, 481 );
                    setUV4( poly, 0, 200, 127, 200, 0, 240, 127, 240 );
                }
            }
            rushBandX = mainIface->layers[0]->scrollX;
            rushBandY = mainIface->layers[0]->scrollY;
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg076/nonmatchings/map_076", Map_StepRushBand);

#ifdef NON_MATCHING
/*
================
Map_StepRushBand

Step handler of Map_StartRushBand's record: adds the four quads (the second and fourth mirrored) at
the scroll workA and script variable 0 below the screen offset, with layer record 0's move since
the init (rushBandY), to entry 1 of ordering table 2; the scroll goes 32 to the left per frame
and wraps at -512

Parked, 50 words (LCS) off, the same length as retail (2026-12-17): addPrim through the loop
pointer poly (one giv, as retail's t0; addPrim on &rushBands[buf][j] reloaded effectWork and gave
two givs, 93 off). Left are registers, all one off from retail's: the layer's scrollY (loaded
early, used after the x stores) takes t0 where retail has a1, because local-alloc gives block 2's
effectWork a1 and mainIface a0 (retail a0 and a3). The place of poly's assignment (before the
stores, before dx, in the for) and stores through poly[k] (worse) were compiled
Lane 142: about 1350 forms, none nearer. Retail loads the layers' pointer only after it has used the
address of the effect's record, and has scrollY in $a1, the record in $a0, mainIface in $a3
================
*/
void Map_StepRushBand( progRec_t *rec, mapOts_t *arg, s32 buf )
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

    ot = &arg->ot[2][1];
    y = mainIface->settings->screenY;
    x = mainIface->settings->screenX;
    dy = mainIface->script->vars[0].n;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    dx = rec->workA;
    y += rushBandY - mainIface->layers[0]->scrollY;
    top = dy + 36 + y;
    left = dx + x;
    setXYWH( &effectWork->rushBands[buf][0], left, top, 256, 140 );
    setXY4( &effectWork->rushBands[buf][1], dx + 512 + x, top, dx + 256 + x, top,
            dx + 512 + x, dy + 176 + y, dx + 256 + x, dy + 176 + y );
    left = dx + 512 + x;
    setXYWH( &effectWork->rushBands[buf][2], left, top, 256, 140 );
    setXY4( &effectWork->rushBands[buf][3], dx + 1024 + x, top, dx + 768 + x, top,
            dx + 1024 + x, dy + 176 + y, dx + 768 + x, dy + 176 + y );
    poly = effectWork->rushBands[buf];
    for ( j = 0; j < 4; j++, poly++ ) {
        addPrim( ot, poly );
    }
    rec->workA -= 32;
    if ( rec->workA < -511 ) {
        rec->workA += 512;
    }
}
#endif

/*
================
Map_StartBandShade

The band between Map_StartLetterbox's bars darkens towards the bottom. Start handler: takes the
first free record for handler n and sets up both buffers' shaded band (black at the top, 0x2D grey
at the bottom, subtractive) and its draw mode
================
*/
void Map_StartBandShade( s32 n )
{
    progRec_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x3A
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &effectWork->bandShades[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0, 0, 0 );
                setRGB1( poly, 0, 0, 0 );
                setRGB2( poly, 0x2D, 0x2D, 0x2D );
                setRGB3( poly, 0x2D, 0x2D, 0x2D );
                setStgDrawMode( &effectWork->bandShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepBandShade

Step handler of Map_StartBandShade's record: adds the buffer's band (320 x 144, 32 below the top
of the screen) and its draw mode to ordering table 3 (entry 1)
================
*/
void Map_StepBandShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    s32     x;
    s32     y;

    ot = arg->ot[3];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    setXY4( &effectWork->bandShades[buf], x, y + 32, x + 320, y + 32,
            x, y + 176, x + 320, y + 176 );
    addPrim( &ot[1], &effectWork->bandShades[buf] );
    addPrim( &ot[1], &effectWork->bandShadeModes[buf] );
}

/*
================
Map_StartScreenGlow

The band between Map_StartLetterbox's bars goes to white (handler 6), or comes back from white
(the other). Start handler: takes the first free record for handler n; for handler 6 (workA 0)
both buffers' black tile and its draw mode, else (workA 255) the white tile and its own
================
*/
void Map_StartScreenGlow( s32 n )
{
    progRec_t   *rec;
    TILE            *tile;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setTile and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 3 and no link, and code 0x63 once
            if ( n == 6 ) {
                rec->workA = 0;
                for ( buf = 0; buf < 2; buf++ ) {
                    tile = &effectWork->glowBlacks[buf];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x63 );
                    setRGB0( tile, 0, 0, 0 );
                    setStgDrawMode( &effectWork->glowBlackModes[buf], 0, 0,
                                    getTPage( 0, 1, 0, 0 ) );
                }
            } else {
                rec->workA = 255;
                for ( buf = 0; buf < 2; buf++ ) {
                    tile = &effectWork->glowWhites[buf];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x63 );
                    setRGB0( tile, 255, 255, 255 );
                    setStgDrawMode( &effectWork->glowWhiteModes[buf], 0, 0,
                                    getTPage( 0, 1, 0, 0 ) );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepScreenGlow

Step handler of Map_StartScreenGlow's record (a record turned off is freed): adds its tile (320 x
144, 32 below the view's origin, grey workA) and draw mode to entry 1 of the fourth ordering
table; handler 6's (black) brightens by 4 a frame up to 255, the other (white) darkens by 2 down
to 0
================
*/
void Map_StepScreenGlow( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    TILE    *tile;
    s32     x;
    s32     y;
    s32     bright;

    ot = arg->ot[3];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    bright = rec->workA;
    if ( rec->id == 6 ) {
        tile = &effectWork->glowBlacks[buf];
        setXY0( tile, x, y + 32 );
        setRGB0( tile, bright, bright, bright );
        setWH( tile, 320, 144 );
        addPrim( &ot[1], tile );
        addPrim( &ot[1], &effectWork->glowBlackModes[buf] );
        rec->workA += 4;
        if ( rec->workA >= 256 ) {
            rec->workA = 255;
        }
    } else {
        tile = &effectWork->glowWhites[buf];
        setXY0( tile, x, y + 32 );
        setRGB0( tile, bright, bright, bright );
        setWH( tile, 320, 144 );
        addPrim( &ot[1], tile );
        addPrim( &ot[1], &effectWork->glowWhiteModes[buf] );
        rec->workA -= 2;
        if ( rec->workA < 0 ) {
            rec->workA = 0;
        }
    }
}

/*
================
Map_StartTintWave

The map's tint swings. Start handler: takes the first free record for handler n with workF
cleared, and starts the map's tint (mapTint): on, 0x7FFF, colours 160, 160 and 128 x 4
================
*/
void Map_StartTintWave( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workF = 0;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 160;
            mainIface->tint->g = mainIface->tint->gTo = 128;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepTintWave

Step handler of Map_StartTintWave's record: the fade's last four colours swing by 24 around 96
with the cosine of the record's angle workF (up by 64 a frame), and the first layer record gets
flags 3. The colour's value is kept in workC
================
*/
void Map_StepTintWave( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    rec->workC = mainIface->rcos( rec->workF ) * 24 / 4096 + 96;
    rec->workF += 64;
    mainIface->tint->frames = 0x7FFF;
    mainIface->tint->g = mainIface->tint->gTo = mainIface->tint->b =
        mainIface->tint->bTo = rec->workC;
    mainIface->layers[0]->flags |= 3;
}

/*
================
Map_StartDrifters

Starts up to 16 free records with handler n: random workC and workD (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in workE and a random delay of 1..64 frames in workH (as
cdstg005's Map_StartDrifters)
================
*/
void Map_StartDrifters( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 16 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC =
                ( mainIface->rsin( 0x600 ) << 2 ) * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workD =
                ( mainIface->rsin( 0x600 ) << 2 ) * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workE = i;
            count++;
            rec->workH = ( mainIface->rand() & 0x3F ) + 1;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepDrifters

A drifting particle (cdstg027's Map_StepDrifters without the test of runFlags): a record turned
off is freed at once; after its delay workH it takes animation record workE (resource 403, entry
1) at a random place; then it moves by workC / workD (in 1/64) against the player's step, and
starts again at the top once it leaves the screen. The part of the way not yet moved is kept in
workF / workG
================
*/
void Map_StepDrifters( progRec_t *rec )
{
    fldAnim_t *anim;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            anim = &mapRecAnims[rec->workE];
            rec->anim = anim;
            anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 403;
            rec->anim->entry = 1;
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = ( mainIface->rand() & 0x7F ) + 88;
            rec->anim->pos.vz = 0;
        }
    } else {
        rec->workF += rec->workC;
        rec->workG += rec->workD;
        rec->anim->pos.vx += rec->workF >> 6;
        rec->anim->pos.vy -= rec->workG >> 6;
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        rec->workF &= 0x3F;
        rec->workG &= 0x3F;
        if ( rec->anim->pos.vy < -104 || rec->anim->pos.vx > 160 ) {
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = 88;
        }
    }
}

/*
================
Map_SetBurstStep

Gives the record a random speed (8..23) in the direction angle: its step workF, workG
================
*/
void Map_SetBurstStep( progRec_t *rec, s16 angle )
{
    s32 s;
    s32 c;
    s32 speed;

    s = mainIface->rsin( angle );
    c = mainIface->rcos( angle );
    speed = mainIface->rand() % 16 + 8;
    rec->workF = speed * c / 4096;
    rec->workG = speed * s / 4096;
}

/*
================
Map_StartPlaceBurst

A burst of 24 at a place the script gives. Start handler: takes the first 24 free records for
handler n, at script variables 0, 1 (in tiles), each going out in its own direction (170 apart)
for 64 frames, with its own animation record (resource 403, entry 6)
================
*/
void Map_StartPlaceBurst( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 24 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            Map_SetBurstStep( rec, count * 170 );
            rec->workC = mainIface->script->vars[0].n * 16;
            rec->workD = mainIface->script->vars[1].n * 16;
            rec->workE = 64;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 403;
            rec->anim->entry = 6;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepPlaceBurst

Step handler of Map_StartPlaceBurst's records: unless the debug view, a battle, a screen or the
menu is on, keeps the animation at the record's place (in 16ths) on the screen, moves the record
by its step, and ends it once its frames workE have run out. The place is workC / workD, the step
workF / workG
================
*/
void Map_StepPlaceBurst( progRec_t *rec )
{
    fldLayer_t *layer;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->pos.vx = rec->workC / 16 - layer->scrollX - 160;
    rec->anim->pos.vy = rec->workD / 16 - layer->scrollY - 120;
    rec->workC += rec->workF;
    rec->workD += rec->workG;
    if ( --rec->workE == 0 ) {
        rec->id = 0;
    }
}

/*
================
Map_ResetMiddleFaller

Starts the record over at a random place (x -64..63, y -104..-199, in 16ths) with a random step (x
-24..23, y 64..127). The place goes in workC / workD, the step in workF / workG
================
*/
void Map_ResetMiddleFaller( progRec_t *rec )
{
    rec->workC = ( mainIface->rand() % 128 - 64 ) * 16;
    rec->workD = ( -104 - mainIface->rand() % 96 ) * 16;
    rec->workF = mainIface->rand() % 48 - 24;
    rec->workG = mainIface->rand() % 64 + 64;
}

/*
================
Map_StartMiddleFallers

28 that fall through the middle of the screen. Start handler: takes the first 28 free records for
handler n, each started over by Map_ResetMiddleFaller, with its own animation record (resource
403, entry 10)
================
*/
void Map_StartMiddleFallers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 28 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            Map_ResetMiddleFaller( rec );
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 403;
            rec->anim->entry = 10;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepMiddleFallers

Step handler of Map_StartMiddleFallers's records: unless the debug view, a battle, a screen or the
menu is on, keeps the animation at the record's place (in 16ths) and moves the record by its step;
below y 0x580 it starts over at the top (y -0x680) with its animation restarted. The place is
workC / workD, the step workF / workG
================
*/
void Map_StepMiddleFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
    }
    rec->anim->pos.vx = rec->workC / 16;
    rec->anim->pos.vy = rec->workD / 16;
    rec->workC += rec->workF;
    rec->workD += rec->workG;
    if ( rec->workD >= 0x580 ) {
        Map_ResetMiddleFaller( rec );
        rec->workD = -0x680;
        rec->anim->frame = -1;
        rec->anim->hold = 0;
    }
}

/*
================
Map_ResetRushPoint

Starts point i of rushPoints again: x -250..249, y -200..199, z 0x1000
================
*/
void Map_ResetRushPoint( s32 i )
{
    rushPoints[i].vx = mainIface->rand() % 500 - 250;
    rushPoints[i].vy = mainIface->rand() % 400 - 200;
    rushPoints[i].vz = 0x1000;
}

/*
================
Map_StartRushPoints

128 points that rush towards the eye. Start handler: takes the first free record for handler n,
clears the turn rushTurn, sets the translation (0, -64, 512) and the scale (1.5, 1.5, 1), and
starts the 128 points of rushPoints with their quads (8 x 8) in both buffers and their order
rushDelays (4 i)
================
*/
void Map_StartRushPoints( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             j;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rushTurn.vx = 0;
            rushTurn.vy = 0;
            rushTurn.vz = 0;
            rushTrans.vx = 0;
            rushTrans.vy = -64;
            rushTrans.vz = 512;
            rushScale.vx = 0x1800;
            rushScale.vy = 0x1800;
            rushScale.vz = 0x1000;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 128; j++ ) {
                    Map_ResetRushPoint( j );
                    rushDelays[j] = j * 4;
                    poly = &rushQuads[buf][j];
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
Map_StepRushPoints

Step handler of Map_StartRushPoints's record: turns, scales and moves the points' matrix rushMatrix
(rushTurn, rushScale, rushTrans) into the GTE; a point still waiting (rushDelays) counts down
and is not drawn, the others come 160 nearer (started again by Map_ResetRushPoint at 0x200 or
less) and get their 12 x 12 quad projected around them; then the quads drawn this frame
(rushDrawn) go into entry 1 of the fourth ordering table
================
*/
void Map_StepRushPoints( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    SVECTOR     v;
    s32         i;

    ot = &arg->ot[3][1];
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    mainIface->RotMatrix( &rushTurn, &rushMatrix );
    mainIface->ScaleMatrix( &rushMatrix, &rushScale );
    mainIface->TransMatrix( &rushMatrix, &rushTrans );
    gte_SetRotMatrix( &rushMatrix );
    gte_SetTransMatrix( &rushMatrix );
    for ( i = 0; i < 128; i++ ) {
        if ( rushDelays[i] != 0 ) {
            rushDelays[i]--;
            rushDepths[i] = rushPoints[i].vz;
            rushDrawn[i] = -1;
        } else {
            rushPoints[i].vz -= 160;
            if ( rushPoints[i].vz <= 0x200 ) {
                Map_ResetRushPoint( i );
            }
            v.vx = rushPoints[i].vx - 6;
            v.vy = rushPoints[i].vy - 6;
            v.vz = rushPoints[i].vz;
            poly = &rushQuads[buf][i];
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x0 );
            v.vx = rushPoints[i].vx + 6;
            v.vy = rushPoints[i].vy - 6;
            v.vz = rushPoints[i].vz;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x1 );
            v.vx = rushPoints[i].vx - 6;
            v.vy = rushPoints[i].vy + 6;
            v.vz = rushPoints[i].vz;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x2 );
            v.vx = rushPoints[i].vx + 6;
            v.vy = rushPoints[i].vy + 6;
            v.vz = rushPoints[i].vz;
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( &poly->x3 );
            rushDepths[i] = rushPoints[i].vz;
            rushDrawn[i] = i;
        }
    }
    for ( i = 0; i < 128; i++ ) {
        if ( rushDrawn[i] != -1 ) {
            poly = &rushQuads[buf][rushDrawn[i]];
            addPrim( ot, poly );
        }
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[12] = {
    { Map_StartLetterbox, Map_StepLetterbox },
    { Map_StartColumnScroll, Map_StepColumnScroll },
    { Map_StartSpray, Map_StepSpray },
    { Map_StartRushBand, Map_StepRushBand },
    { Map_StartBandShade, Map_StepBandShade },
    { Map_StartScreenGlow, Map_StepScreenGlow },
    { Map_StartScreenGlow, Map_StepScreenGlow },
    { Map_StartTintWave, Map_StepTintWave },
    { Map_StartDrifters, Map_StepDrifters },
    { Map_StartPlaceBurst, Map_StepPlaceBurst },
    { Map_StartMiddleFallers, Map_StepMiddleFallers },
    { Map_StartRushPoints, Map_StepRushPoints },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc != 0 ) {
        mapHandlers[argc - 1].start( argc );
    } else {
        rec = mainIface->rec;
        if ( rec->id != 0 ) {
            mapHandlers[ABS( rec->id ) - 1].step( rec, argv, mainIface->buf );
        }
    }
}
