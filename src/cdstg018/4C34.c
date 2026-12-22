// 4C34.c -- the program of map 18, Elw Pyramid; BIN\CDSTG.BIN entry 18; placeholder unit name
// (R7). Boundaries and evidence: reports/overlays.md.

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
Map_StepLightBeams

Step handler of Map_StartLightBeams' record: unless a battle or a screen is on (a record turned
off is freed), places the six quads at their corners of D_80155868 about the spot D_8015580C of
the interface's currentRect, in map coordinates, and adds them and their draw mode to entry 1 of the
fourth ordering table (as cdstg037's Map_StepLightBeams). The corners are locals of their own:
retail reads all eight before it stores any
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
Map_StartTwoLayerScroll

Start handler: takes the first free record for handler n with unk_C and unk_1C at -0x800, and sets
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
Map_StepTwoLayerScroll

Step handler of Map_StartTwoLayerScroll's record: adds the buffer's page window, both sprites with
their texture windows and the draw mode to ordering table 0 (entry 511), the sprites at unk_C / 16
and unk_1C / 16 below the screen offset. While script variable 4 is 0, variable 3 (their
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
    addPrim( ot, &D_80157A80[buf] );
    for ( j = 0; j < 2; j++ ) {
        sprt = &D_801579B8[buf][j];
        if ( j == 0 ) {
            dy = rec->unk_C / 16;
        } else {
            dy = rec->unk_1C / 16;
        }
        setXY0( sprt, x, dy + y );
        if ( mainIface->script->vars[4].n == 0 && mainIface->script->vars[3].n != 0x80 ) {
            mainIface->script->vars[3].n++;
        }
        bright = mainIface->script->vars[3].n;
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
Map_ResetZoomLine

Starts line i again: at a random point of the screen (x -160..159, y -120..119, z 512..1023) for
both ends, with a random speed 8..15 and z / speed steps
================
*/
void Map_ResetZoomLine( s32 i )
{
    D_80156D18[i].unk_0.vx = D_80156D18[i].unk_8.vx = mainIface->rand() % 320 - 160;
    D_80156D18[i].unk_0.vy = D_80156D18[i].unk_8.vy = mainIface->rand() % 240 - 120;
    D_80156D18[i].unk_0.vz = D_80156D18[i].unk_8.vz = mainIface->rand() % 512 + 512;
    D_80156D18[i].unk_20 = D_80156D18[i].unk_22 = mainIface->rand() % 8 + 8;
    D_80156D18[i].unk_24 = 0;
    D_80156D18[i].unk_26 = 0;
    D_80156D18[i].unk_18 = 0;
    D_80156D18[i].unk_1A = 0;
    D_80156D18[i].unk_1C = D_80156D18[i].unk_0.vz / D_80156D18[i].unk_20;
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
    D_80156D18[i].unk_10.vx = mainIface->rand() % 320 - 160;
    D_80156D18[i].unk_10.vy = mainIface->rand() % 240 - 120;
    if ( mainIface->script->vars[1].n == 0 ) {
        D_80156D18[i].unk_10.vz = mainIface->rand() % 256 + 256;
        D_80157718[i].unk_8 = mainIface->rand() % 8 + 12;
    } else {
        D_80157718[i].unk_8 = mainIface->rand() % 8 + 24;
        D_80156D18[i].unk_10.vz = mainIface->rand() % 128 + 128;
    }
    D_80157718[i].unk_0 = 0;
    D_80157718[i].unk_2 = 0;
    D_80157718[i].unk_4 = D_80156D18[i].unk_10.vz / D_80157718[i].unk_8;
    if ( mainIface->script->vars[1].n == 0 ) {
        D_80157718[i].unk_8 += 5;
    } else {
        D_80157718[i].unk_8 += 15;
    }
}

/*
================
Map_StartZoomLines

64 lines and dots that fly towards the eye. Start handler: the turn, move (0, 0, 0x200) and scale
(1.0) of Map_StepZoomLines and the colour pick D_80157A98 start again; the first free record takes
handler n, and both buffers' 64 lines (semi-transparent, grey 128; Map_ResetZoomLine) and 64 tiles
(2 x 2, semi-transparent, grey 128; Map_ResetZoomDot) are set up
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
                    line = &D_80157AA0[buf][k];
                    line->tag = 3 << 24;
                    setcode( line, 0x42 );
                    setRGB0( line, 128, 128, 128 );
                    Map_ResetZoomDot( k );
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
Map_MoveZoomLines

Moves the 64 lines and dots: a line's first point by the step (unk_18, unk_1A, unk_1C; z towards
the eye), and once its count unk_22 has run out (unk_24 set; it starts again at unk_20) the
second; when both have arrived the line starts again (Map_ResetZoomLine), and is hidden (unk_26)
while script variable 2 is 1. The dots move by their own steps and start again (Map_ResetZoomDot)
when their count runs out
================
*/
void Map_MoveZoomLines( void )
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
            Map_ResetZoomLine( i );
            if ( mainIface->script->vars[2].n == 1 ) {
                D_80156D18[i].unk_26 = 1;
            }
        }
        D_80156D18[i].unk_10.vx += D_80157718[i].unk_0;
        D_80156D18[i].unk_10.vy += D_80157718[i].unk_2;
        D_80156D18[i].unk_10.vz -= D_80157718[i].unk_4;
        if ( --D_80157718[i].unk_8 == 0 ) {
            Map_ResetZoomDot( i );
        }
    }
}

/*
================
Map_SetZoomColour

Gives the line and the dot colour D_80157A98 mod 7 of D_801558C8. i (their index) is not read
================
*/
void Map_SetZoomColour( LINE_F2 *line, TILE *tile, s32 i )
{
    s32 k;

    k = D_80157A98 % 7;
    setRGB0( line, D_801558C8[k][0], D_801558C8[k][2], D_801558C8[k][1] );
    setRGB0( tile, D_801558C8[k][0], D_801558C8[k][2], D_801558C8[k][1] );
}

/*
================
Map_StepZoomLines

Step handler: unless a battle is on, turns the lines and dots (by -8 a frame down to -0x400 about
x while script variable 0 is 1), scales and moves them (D_80157A38, D_80157A40, D_80157A50 through
D_80157A60), and adds every line (unless hidden) and dot, in its colour, to entry 509 of the first
ordering table; then moves them (Map_MoveZoomLines) and the colour pick D_80157A98 on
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
    if ( mainIface->script->vars[0].n == 1 && D_80157A38.vx != -0x400 ) {
        D_80157A38.vx -= 8;
    }
    mainIface->RotMatrix( &D_80157A38, &D_80157A60 );
    mainIface->ScaleMatrix( &D_80157A60, &D_80157A40 );
    mainIface->TransMatrix( &D_80157A60, &D_80157A50 );
    gte_SetRotMatrix( &D_80157A60 );
    gte_SetTransMatrix( &D_80157A60 );
    for ( i = 0; i < 64; i++ ) {
        line = &D_80157AA0[buf][i];
        tile = &D_80155948[buf][i];
        Map_SetZoomColour( line, tile, i );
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
    Map_MoveZoomLines();
    D_80157A98++;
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
variable 5 (unk_14 its sine, unk_16 its cosine part; as cdstg087's Map_StartActorGlide)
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
            rec->unk_8 = mainIface->actors[actor].body.x << 4;
            rec->unk_C = ( mainIface->actors[actor].body.z + 32 ) << 4;
            dir = mainIface->script->vars[5].n;
            rec->unk_14 = mainIface->rsin( dir ) / 1024 * 16;
            rec->unk_16 = mainIface->rcos( dir ) / 1024 * 16;
            return;
        }
    }
}

/*
================
Map_StepActorGlide

Step handler of Map_StartActorGlide's record: unless a battle or a screen is on, puts the actor of
kind 59 at the record's place, then moves the place by its step. A record with a negative id ends
(as cdstg088's Map_StepActorGlide)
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
    mainIface->actors[actor].body.x = rec->unk_8 / 16;
    mainIface->actors[actor].body.z = rec->unk_C / 16;
    rec->unk_8 += rec->unk_14;
    rec->unk_C += rec->unk_16;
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
