// map_018_elw_pyramid.c -- the program of map 18, Elw Pyramid; BIN\CDSTG.BIN entry 18. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0x4C34 of the program, formerly 4C34.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include "cdstg018/map_018_elw_pyramid.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F040);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F088);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F08C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F314);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F318);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F31C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F370);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F374);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F4A8);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F4AC);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F9D0);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8014F9D4);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8015100C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_80151010);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_80151014);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_80151018);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8015107C);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_80151080);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_80151084);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_80151098);

INCLUDE_RODATA("asm/cdstg018/nonmatchings/map_018_elw_pyramid", D_8015109C);

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 10
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0xA;
}

/*
================
Map_StartLightBeams

Start handler: a record of handler -n (turned off) is turned on again as n; else the first free
record takes handler n, and the first time also sets up both buffers' six semi-transparent quads
(three pairs, each lit at a different corner) and their draw mode (as cdstg037's
Map_StartLightBeams)
================
*/
void Map_StartLightBeams( s32 n )
{
    progRec_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             quad;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == ABS( n ) ) {
            rec->id = n;
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            if ( lightBeamsReady == 0 ) {
                // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length
                // alone (sb) and the code twice; retail writes the whole tag word, length 8 and
                // no link, and code 0x3A once
                for ( buf = 0; buf < 2; buf++ ) {
                    for ( k = 0; k < 3; k++ ) {
                        quad = k * 2;
                        poly = &lightBeams[buf][quad];
                        poly->tag = 8 << 24;
                        setcode( poly, 0x3A );
                        setRGB0( poly, 1, 1, 1 );
                        setRGB1( poly, 0xB0, 0xB0, 0xB0 );
                        setRGB2( poly, 1, 1, 1 );
                        setRGB3( poly, 1, 1, 1 );
                        quad++;
                        poly = &lightBeams[buf][quad];
                        poly->tag = 8 << 24;
                        setcode( poly, 0x3A );
                        setRGB0( poly, 0xB0, 0xB0, 0xB0 );
                        setRGB1( poly, 1, 1, 1 );
                        setRGB2( poly, 1, 1, 1 );
                        setRGB3( poly, 1, 1, 1 );
                    }
                    setStgDrawMode( &lightBeamModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
                }
                lightBeamsReady = 1;
            }
            return;
        }
    }
}

/*
================
Map_StepLightBeams

Step handler of Map_StartLightBeams' record: unless a battle or a screen is on (a record turned
off is freed), places the six quads at their corners of lightBeamCorners about the spot
lightBeamSpots of the interface's currentRect, in map coordinates, and adds them and their draw
mode to entry 1 of the fourth ordering table (as cdstg037's Map_StepLightBeams). The corners are
locals of their own: retail reads all eight before it stores any
================
*/
void Map_StepLightBeams( progRec_t *rec, mapOts_t *arg, s32 buf )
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

    ot = &arg->ot[3][1];
    spot = mainIface->currentRect;
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    ox = mainIface->layers[0]->scrollX;
    oy = mainIface->layers[0]->scrollY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    for ( k = 0; k < 6; k++ ) {
        x0 = x + ( lightBeamSpots[spot][0] + lightBeamCorners[k][0] - ox );
        y0 = y + ( lightBeamSpots[spot][1] + lightBeamCorners[k][1] - oy );
        x1 = x + ( lightBeamSpots[spot][0] + lightBeamCorners[k][2] - ox );
        y1 = y + ( lightBeamSpots[spot][1] + lightBeamCorners[k][3] - oy );
        x2 = x + ( lightBeamSpots[spot][0] + lightBeamCorners[k][4] - ox );
        y2 = y + ( lightBeamSpots[spot][1] + lightBeamCorners[k][5] - oy );
        x3 = x + ( lightBeamSpots[spot][0] + lightBeamCorners[k][6] - ox );
        y3 = y + ( lightBeamSpots[spot][1] + lightBeamCorners[k][7] - oy );
        setXY4( &lightBeams[buf][k], x0, y0, x1, y1, x2, y2, x3, y3 );
        addPrim( ot, &lightBeams[buf][k] );
    }
    addPrim( ot, &lightBeamModes[buf] );
}

/*
================
Map_StartTwoLayerScroll

Start handler: takes the first free record for handler n with y and workG at -0x800, and sets
up both buffers' two sprites (320 x 384, each with a texture window of its 128 x 128 tile), their
draw mode, and a texture window of the whole page after them
================
*/
void Map_StartTwoLayerScroll( s32 n )
{
    RECT            tw[3] = { { 0, 0, 128, 128 }, { 0, 128, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             row;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->y = -0x800;
            rec->workG = -0x800;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 2; j++ ) {
                    sprt = &twoLayerSprites[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x64 );
                    sprt->clut = getClut( 0, 484 );
                    // BUG: row is never set (retail reads a saved register that nothing writes);
                    // the texture windows say j was meant
                    setUV0( sprt, 0, row * 128 );
                    setWH( sprt, 320, 384 );
                    setStgTexWindow( &twoLayerWindows[buf][j], &tw[j] );
                }
                setStgDrawMode( &twoLayerModes[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
                setStgTexWindow( &twoLayerPages[buf], &tw[2] );
            }
            return;
        }
    }
}

/*
================
Map_StepTwoLayerScroll

Step handler of Map_StartTwoLayerScroll's record: adds the buffer's page window, both sprites with
their texture windows and the draw mode to ordering table 0 (entry 511), the sprites at y / 16
and workG / 16 below the screen offset. While script variable 4 is 0, variable 3 (their
brightness) goes up by 1 a frame to 0x80. Both offsets scroll against the player's z step, the
second at half the speed, and wrap in -0x800..0
================
*/
void Map_StepTwoLayerScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    SPRT        *sprt;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         step;
    s32         dy;
    s32         bright;
    s32         j;

    ot = arg->ot[0] + 511;
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    step = mainIface->gameState->player->stepZ;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( ot, &twoLayerPages[buf] );
    for ( j = 0; j < 2; j++ ) {
        sprt = &twoLayerSprites[buf][j];
        if ( j == 0 ) {
            dy = rec->y / 16;
        } else {
            dy = rec->workG / 16;
        }
        setXY0( sprt, x, dy + y );
        if ( mainIface->script->vars[4].n == 0 && mainIface->script->vars[3].n != 0x80 ) {
            mainIface->script->vars[3].n++;
        }
        bright = mainIface->script->vars[3].n;
        setRGB0( sprt, bright, bright, bright );
        addPrim( ot, sprt );
        addPrim( ot, &twoLayerWindows[buf][j] );
    }
    addPrim( ot, &twoLayerModes[buf] );
    rec->y -= ( step << 4 ) >> 1;
    rec->workG -= ( step << 4 ) >> 2;
    if ( rec->y < -0x800 ) {
        rec->y += 0x800;
    }
    if ( rec->workG < -0x800 ) {
        rec->workG += 0x800;
    }
    if ( rec->y > 0 ) {
        rec->y -= 0x800;
    }
    if ( rec->workG > 0 ) {
        rec->workG -= 0x800;
    }
}

/*
================
Map_ResetZoomLine

Starts line i again: at a random point of the screen (x -160..159, y -120..119, z 512..1023) for
both ends, with a random speed 8..15 and z / speed steps
================
*/
void Map_ResetZoomLine( s32 i )
{
    zoomLines[i].head.vx = zoomLines[i].tail.vx = mainIface->rand() % 320 - 160;
    zoomLines[i].head.vy = zoomLines[i].tail.vy = mainIface->rand() % 240 - 120;
    zoomLines[i].head.vz = zoomLines[i].tail.vz = mainIface->rand() % 512 + 512;
    zoomLines[i].frames = zoomLines[i].left = mainIface->rand() % 8 + 8;
    zoomLines[i].tailMoves = 0;
    zoomLines[i].hidden = 0;
    zoomLines[i].stepX = 0;
    zoomLines[i].stepY = 0;
    zoomLines[i].stepZ = zoomLines[i].head.vz / zoomLines[i].frames;
}

/*
================
Map_ResetZoomDot

Starts dot i again at a random point of the screen (x -160..159, y -120..119): while script
variable 1 is 0 at z 256..511 with a speed of 12..19, else at z 128..255 with 24..31; z / speed
steps, and the speed then 5 (15) more
================
*/
void Map_ResetZoomDot( s32 i )
{
    zoomLines[i].dot.vx = mainIface->rand() % 320 - 160;
    zoomLines[i].dot.vy = mainIface->rand() % 240 - 120;
    if ( mainIface->script->vars[1].n == 0 ) {
        zoomLines[i].dot.vz = mainIface->rand() % 256 + 256;
        zoomDots[i].left = mainIface->rand() % 8 + 12;
    } else {
        zoomDots[i].left = mainIface->rand() % 8 + 24;
        zoomLines[i].dot.vz = mainIface->rand() % 128 + 128;
    }
    zoomDots[i].stepX = 0;
    zoomDots[i].stepY = 0;
    zoomDots[i].stepZ = zoomLines[i].dot.vz / zoomDots[i].left;
    if ( mainIface->script->vars[1].n == 0 ) {
        zoomDots[i].left += 5;
    } else {
        zoomDots[i].left += 15;
    }
}

/*
================
Map_StartZoomLines

64 lines and dots that fly towards the eye. Start handler: the turn, move (0, 0, 0x200) and scale
(1.0) of Map_StepZoomLines and the colour pick zoomColourTicks start again; the first free record
takes handler n, and both buffers' 64 lines (semi-transparent, grey 128; Map_ResetZoomLine) and 64
tiles (2 x 2, semi-transparent, grey 128; Map_ResetZoomDot) are set up
================
*/
void Map_StartZoomLines( s32 n )
{
    progRec_t   *rec;
    LINE_F2         *line;
    TILE            *tile;
    s32             i;
    s32             buf;
    s32             k;

    zoomTurn.vx = 0;
    zoomTurn.vy = 0;
    zoomTurn.vz = 0;
    zoomMove.vx = 0;
    zoomMove.vy = 0;
    zoomMove.vz = 0x200;
    zoomScale.vx = 0x1000;
    zoomScale.vy = 0x1000;
    zoomScale.vz = 0x1000;
    zoomColourTicks = 0;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setLineF2 / setTile and setSemiTrans store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 3 and no link,
            // and code 0x42 / 0x62 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 64; k++ ) {
                    Map_ResetZoomLine( k );
                    line = &zoomLinePrims[buf][k];
                    line->tag = 3 << 24;
                    setcode( line, 0x42 );
                    setRGB0( line, 128, 128, 128 );
                    Map_ResetZoomDot( k );
                    tile = &zoomDotPrims[buf][k];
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
Map_MoveZoomLines

Moves the 64 lines and dots: a line's head by the step (z towards the eye), and once its frames
have run out (tailMoves) the tail, as long; when both have arrived the line starts again
(Map_ResetZoomLine), and is hidden while script variable 2 is 1. The dots move by their own steps
and start again (Map_ResetZoomDot) when their frames run out
================
*/
void Map_MoveZoomLines( void )
{
    s32 i;

    for ( i = 0; i < 64; i++ ) {
        if ( zoomLines[i].tailMoves == 0 ) {
            zoomLines[i].head.vx += zoomLines[i].stepX;
            zoomLines[i].head.vy += zoomLines[i].stepY;
            zoomLines[i].head.vz -= zoomLines[i].stepZ;
        } else {
            zoomLines[i].tail.vx += zoomLines[i].stepX;
            zoomLines[i].tail.vy += zoomLines[i].stepY;
            zoomLines[i].tail.vz -= zoomLines[i].stepZ;
        }
        if ( zoomLines[i].left != 0 ) {
            zoomLines[i].left--;
        } else {
            zoomLines[i].tailMoves = 1;
            zoomLines[i].left = zoomLines[i].frames;
        }
        if ( zoomLines[i].left == 0 && zoomLines[i].tailMoves == 1 ) {
            Map_ResetZoomLine( i );
            if ( mainIface->script->vars[2].n == 1 ) {
                zoomLines[i].hidden = 1;
            }
        }
        zoomLines[i].dot.vx += zoomDots[i].stepX;
        zoomLines[i].dot.vy += zoomDots[i].stepY;
        zoomLines[i].dot.vz -= zoomDots[i].stepZ;
        if ( --zoomDots[i].left == 0 ) {
            Map_ResetZoomDot( i );
        }
    }
}

/*
================
Map_SetZoomColour

Gives the line and the dot colour zoomColourTicks mod 7 of zoomColours. i (their index) is not read
================
*/
void Map_SetZoomColour( LINE_F2 *line, TILE *tile, s32 i )
{
    s32 k;

    k = zoomColourTicks % 7;
    setRGB0( line, zoomColours[k][0], zoomColours[k][2], zoomColours[k][1] );
    setRGB0( tile, zoomColours[k][0], zoomColours[k][2], zoomColours[k][1] );
}

/*
================
Map_StepZoomLines

Step handler: unless a battle is on, turns the lines and dots (by -8 a frame down to -0x400 about
x while script variable 0 is 1), scales and moves them (zoomTurn, zoomScale, zoomMove through
zoomMatrix), and adds every line (unless hidden) and dot, in its colour, to entry 509 of the first
ordering table; then moves them (Map_MoveZoomLines) and the colour pick zoomColourTicks on
================
*/
void Map_StepZoomLines( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    LINE_F2 *line;
    TILE    *tile;
    s32     i;

    ot = &arg->ot[0][509];
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( mainIface->script->vars[0].n == 1 && zoomTurn.vx != -0x400 ) {
        zoomTurn.vx -= 8;
    }
    mainIface->RotMatrix( &zoomTurn, &zoomMatrix );
    mainIface->ScaleMatrix( &zoomMatrix, &zoomScale );
    mainIface->TransMatrix( &zoomMatrix, &zoomMove );
    gte_SetRotMatrix( &zoomMatrix );
    gte_SetTransMatrix( &zoomMatrix );
    for ( i = 0; i < 64; i++ ) {
        line = &zoomLinePrims[buf][i];
        tile = &zoomDotPrims[buf][i];
        Map_SetZoomColour( line, tile, i );
        if ( zoomLines[i].hidden == 0 ) {
            gte_ldv0( &zoomLines[i].head );
            gte_rtps();
            gte_stsxy( &line->x0 );
            gte_ldv0( &zoomLines[i].tail );
            gte_rtps();
            gte_stsxy( &line->x1 );
            addPrim( ot, line );
        }
        gte_ldv0( &zoomLines[i].dot );
        gte_rtps();
        gte_stsxy( &tile->x0 );
        addPrim( ot, tile );
    }
    Map_MoveZoomLines();
    zoomColourTicks++;
}

/*
================
Map_FindActor

The first actor of the map whose definition has the given kind, or the number of actors
================
*/
s32 Map_FindActor( s32 kind )
{
    s32 n;
    s32 i;

    n = mainIface->actorCount;
    for ( i = 0; i < n; i++ ) {
        if ( mainIface->actors[i].def->kind == kind ) {
            break;
        }
    }
    return i;
}

/*
================
Map_StartActorGlide

Start handler: takes the first free record for handler n, without an animation, at the place of
the actor of kind 58, 32 on in z (in 16ths), with a step of 4 per unit in the direction of script
variable 5 (workC its sine, workD its cosine part; as cdstg087's Map_StartActorGlide)
================
*/
void Map_StartActorGlide( s32 n )
{
    progRec_t   *rec;
    s32             actor;
    s32             dir;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( 58 );
            rec->workA = mainIface->actors[actor].body.x << 4;
            rec->y = ( mainIface->actors[actor].body.z + 32 ) << 4;
            dir = mainIface->script->vars[5].n;
            rec->workC = mainIface->rsin( dir ) / 1024 * 16;
            rec->workD = mainIface->rcos( dir ) / 1024 * 16;
            return;
        }
    }
}

/*
================
Map_StepActorGlide

Step handler of Map_StartActorGlide's record: unless a battle or a screen is on, puts the actor of
kind 59 at the record's place, then moves the place by its step. A record with a negative id ends
(as cdstg088's Map_StepActorGlide). The place is workA / y, in 16ths
================
*/
void Map_StepActorGlide( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    actor = Map_FindActor( 59 );
    mainIface->actors[actor].body.x = rec->workA / 16;
    mainIface->actors[actor].body.z = rec->y / 16;
    rec->workA += rec->workC;
    rec->y += rec->workD;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartLightBeams, Map_StepLightBeams },
    { Map_StartTwoLayerScroll, Map_StepTwoLayerScroll },
    { Map_StartZoomLines, Map_StepZoomLines },
    { Map_StartActorGlide, Map_StepActorGlide },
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
