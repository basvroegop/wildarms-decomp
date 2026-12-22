// map_109_vassims_lab.c -- the program of map 109 (nameless: an event at Vassim's Lab);
// BIN\CDSTG.BIN entry 109. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x7060 of the program, formerly 7060.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg109/map_109_vassims_lab.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F040);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F088);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F08C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F128);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F12C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F130);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F154);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F158);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F284);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F288);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F480);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F484);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_8014F4BC);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151AC8);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151ACC);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151AD0);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151AD4);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151B10);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151B14);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151B18);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151B2C);

INCLUDE_RODATA("asm/cdstg109/nonmatchings/map_109_vassims_lab", D_80151B30);


/*
================
Map_StartTiledBackdrop

Start handler: takes the first free record for handler n and sets up both buffers' four sprites
(160 x 128 each, a 2 x 2 tiling of the texture) and draw mode
================
*/
void Map_StartTiledBackdrop( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             k;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 4; k++ ) {
                    sprt = &tiledBackdrops[buf][k];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 482 );
                    setUV0( sprt, 0, k / 2 * 128 );
                    setWH( sprt, 160, 128 );
                }
                setStgDrawMode( &tiledBackdropModes[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTiledBackdrop

Step handler: unless a battle is on, places the four sprites at the view's origin and adds them
and their draw mode to the ordering table
================
*/
void Map_StepTiledBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     k;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    for ( k = 0; k < 4; k++ ) {
        sprt = &tiledBackdrops[buf][k];
        setXY0( sprt, k % 2 * 160 + x, k / 2 * 128 + y );
        addPrim( ot, sprt );
    }
    addPrim( ot, &tiledBackdropModes[buf] );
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
Map_StartActorSlide

Start handler: takes the first free record for handler n, from the place of the first actor of
kind 8 (in 16ths), for 16 frames
================
*/
void Map_StartActorSlide( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( 8 );
            rec->workA = mainIface->actors[actor].body.x * 16;
            rec->y = mainIface->actors[actor].body.z * 16;
            rec->workB = 16;
            return;
        }
    }
}

/*
================
Map_StepActorSlide

Step handler: moves the first actor of kind 8 to the record's place, and the place by (4, 1.5) a
frame, until the record's frames are up. The place is workA / y (in 16ths), the frames left workB
================
*/
void Map_StepActorSlide( progRec_t *rec )
{
    s32 actor;

    actor = Map_FindActor( 8 );
    mainIface->actors[actor].body.x = rec->workA / 16;
    mainIface->actors[actor].body.z = rec->y / 16;
    rec->workA += 64;
    rec->y += 24;
    if ( --rec->workB == 0 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartBand

Start handler: takes the first free record for handler n and sets up both buffers' sprite (a 320 x
96 band), its draw mode and two texture windows: the band's 64 x 128 tile, and the whole page
again after it
================
*/
void Map_StartBand( s32 n )
{
    RECT            tw[2] = { { 0, 128, 64, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            bandPhase = 0;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &bands[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 32, 489 );
                setUV0( sprt, 0, 128 );
                setWH( sprt, 320, 96 );
                setStgDrawMode( &bandModes[buf], 0, 1, getTPage( 0, 1, 896, 0 ) );
                setStgTexWindow( &bandWindows[buf][0], &tw[0] );
                setStgTexWindow( &bandWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
Map_StepBand

Step handler: a record turned off (id < 0) is freed; else adds the band 144 lines below the view's
origin to ordering table entry 1, inside its texture window and draw mode, and moves the counter
bandPhase on by 32 (mod 4096)
================
*/
void Map_StepBand( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    x = mainIface->settings->screenX;
    ot = arg->ot[0];
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( &ot[1], &bandWindows[buf][1] );
    sprt = &bands[buf];
    setXY0( sprt, x, y + 144 );
    addPrim( &ot[1], sprt );
    addPrim( &ot[1], &bandModes[buf] );
    addPrim( &ot[1], &bandWindows[buf][0] );
    bandPhase = ( bandPhase + 32 ) & 0xFFF;
}

/*
================
Map_StartTintFlicker

Start handler: takes the first free record for handler n, at brightness 128 (workC) going down
(workD -1, workE 1) without an animation, and starts the map's tint (mapTint): the first
component to 240 for handler 4, else 160, the other two to grey 128
================
*/
void Map_StartTintFlicker( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = 128;
            rec->workD = -1;
            rec->workE = 1;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = n == 4 ? 240 : 160;
            mainIface->tint->g = mainIface->tint->gTo = 128;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepTintFlicker

Step handler of Map_StartTintFlicker's record: a record turned off (id < 0) is freed; else moves
the brightness workC by workE and, once it leaves 88..128 (104..128 for other handlers than 4),
turns back at a random speed of workD or twice it; the map's tint (mapTint) gets it as all its
components. The same as cdstg027's Map_StepTintFlicker, with handler 4 for 9
================
*/
void Map_StepTintFlicker( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    rec->workC += rec->workE;
    if ( rec->id == 4 ) {
        if ( rec->workC < 88 || rec->workC > 128 ) {
            rec->workD = -rec->workD;
            rec->workE = rec->workD << ( mainIface->rand() & 1 );
        }
        if ( rec->workC > 128 ) {
            rec->workC = 128;
        }
        if ( rec->workC < 88 ) {
            rec->workC = 88;
        }
    } else {
        if ( rec->workC < 104 || rec->workC > 128 ) {
            rec->workD = -rec->workD;
            rec->workE = rec->workD << ( mainIface->rand() & 1 );
        }
        if ( rec->workC > 128 ) {
            rec->workC = 128;
        }
        if ( rec->workC < 104 ) {
            rec->workC = 104;
        }
    }
    mainIface->tint->frames = 0x7FFF;
    fade = mainIface->tint;
    fade->g = fade->gTo = fade->b = fade->bTo = rec->workC;
    mainIface->layers[0]->flags |= 3;
}

/*
================
Map_ResetFlake

Starts flake i again: at a random x (-160..152, in steps of 8), 120 above the middle and 512
deep, with a random shape (0..3) and fall speed (1..2)
================
*/
void Map_ResetFlake( s32 i )
{
    flakePoints[i].vx = mainIface->rand() % 40 * 8 - 160;
    flakePoints[i].vy = -120;
    flakePoints[i].vz = 512;
    flakeKinds[i] = mainIface->rand() % 4;
    flakeSpeeds[i] = mainIface->rand() % 2 + 1;
}

/*
================
Map_StartFlakes

Start handler: takes the first free record for handler n, clears the three turns and sets up the
48 flakes: started by Map_ResetFlake, each 6 frames after the one before, at scale 1, unturned,
with a grey semi-transparent triangle per buffer
================
*/
void Map_StartFlakes( s32 n )
{
    progRec_t   *rec;
    POLY_F3         *poly;
    s32             i;
    s32             buf;
    s32             k;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            flakeFieldTurn.vx = flakeFieldTurn.vy = flakeFieldTurn.vz = 0;
            flakeCommonTurn.vx = flakeCommonTurn.vy = flakeCommonTurn.vz = 0;
            flakeTrans.vx = flakeTrans.vy = flakeTrans.vz = 0;
            // RULE-EXCEPTION: R31, setPolyF3 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x22 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 48; k++ ) {
                    Map_ResetFlake( k );
                    flakeDelays[k] = k * 6;
                    flakeScales[k].vx = 0x1000;
                    flakeScales[k].vy = 0x1000;
                    flakeScales[k].vz = 0x1000;
                    flakeTurns[k].vx = flakeTurns[k].vy = flakeTurns[k].vz = 0;
                    poly = &flakePrims[buf][k];
                    poly->tag = 4 << 24;
                    setcode( poly, 0x22 );
                    setRGB0( poly, 0xC0, 0xC0, 0xC0 );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepFlakes

Step handler: the 48 flakes. Each one whose timer has run out (-99: never) is placed in the view:
its point turned by flakeFieldTurn, then its own turn flakeTurns and scale flakeScales about it; its
triangle (shape flakeKinds) goes into entry 1 of the fourth ordering table. It falls by its speed
down to 152, and starts again from the top below that; its turn moves on by a random 0..56 about x
and y
================
*/
void Map_StepFlakes( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F3 *poly;
    s32     shape;
    s32     i;

    ot = &arg->ot[3][1];
    mainIface->RotMatrix( &flakeFieldTurn, &flakeFieldMatrix );
    for ( i = 0; i < 48; i++ ) {
        if ( flakeDelays[i] == -99 ) {
            continue;
        }
        if ( --flakeDelays[i] > 0 ) {
            continue;
        }
        flakeDelays[i] = 1;
        gte_SetRotMatrix( &flakeFieldMatrix );
        gte_SetTransMatrix( &flakeFieldMatrix );
        gte_ApplyRotMatrix( &flakePoints[i], &flakePlace );
        mainIface->TransMatrix( &flakeMatrix, &flakePlace );
        mainIface->RotMatrix( &flakeCommonTurn, &flakeMatrix );
        gte_ldclmv( &flakeMatrix );
        gte_rtir();
        gte_stclmv( &flakeMatrix );
        gte_ldclmv( (char *)&flakeMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&flakeMatrix + 2 );
        gte_ldclmv( (char *)&flakeMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&flakeMatrix + 4 );
        // BUG: ScaleMatrix and TransMatrix take a VECTOR (longs); the scale and flakeTrans are
        // SVECTORs
        mainIface->ScaleMatrix( &flakeMatrix, &flakeScales[i] );
        mainIface->RotMatrix( &flakeTurns[i], &flakeTurnMatrix );
        mainIface->TransMatrix( &flakeTurnMatrix, &flakeTrans );
        gte_SetRotMatrix( &flakeTurnMatrix );
        gte_SetTransMatrix( &flakeTurnMatrix );
        gte_ldclmv( &flakeMatrix );
        gte_rtir();
        gte_stclmv( &flakeMatrix );
        gte_ldclmv( (char *)&flakeMatrix + 2 );
        gte_rtir();
        gte_stclmv( (char *)&flakeMatrix + 2 );
        gte_ldclmv( (char *)&flakeMatrix + 4 );
        gte_rtir();
        gte_stclmv( (char *)&flakeMatrix + 4 );
        gte_SetRotMatrix( &flakeMatrix );
        gte_SetTransMatrix( &flakeMatrix );
        poly = &flakePrims[buf][i];
        shape = flakeKinds[i];
        gte_ldv0( &flakeShapes[shape][0] );
        gte_rtps();
        gte_stsxy( &poly->x0 );
        gte_ldv0( &flakeShapes[shape][1] );
        gte_rtps();
        gte_stsxy( &poly->x1 );
        gte_ldv0( &flakeShapes[shape][2] );
        gte_rtps();
        gte_stsxy( &poly->x2 );
        addPrim( ot, poly );
        if ( flakePoints[i].vy < 152 ) {
            flakePoints[i].vy += flakeSpeeds[i];
        } else {
            Map_ResetFlake( i );
        }
        flakeTurns[i].vx += mainIface->rand() % 8 * 8;
        flakeTurns[i].vy += mainIface->rand() % 8 * 8;
    }
}

/*
================
Map_StartColourBackdrop

Start handler: takes the first free record for handler n, with workA and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode
================
*/
void Map_StartColourBackdrop( s32 n )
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
            rec->workA = 0;
            colourPhase1 = 0;
            colourPhase2 = 0;
            colourPhase3 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &colourBackdrops[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &colourBackdropModes[buf], 0, 1, getTPage( 0, 1, 448, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepColourBackdrop

Step handler: unless a battle is on (a record turned off is freed), draws the screen quad,
additive, into entry 1 of the third ordering table: its corners mix three colour waves (amplitudes
100, 70 and 45, phases colourPhase1, colourPhase2, colourPhase3), all faded in by the sine of the
record's workA, which grows by 8 a frame up to 0x400
================
*/
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     fade;
    s32     a;
    s32     b;
    s32     c;

    ot = arg->ot[2];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    poly = &colourBackdrops[buf];
    fade = rec->workA;
    a = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( colourPhase1 ) / 4096;
    b = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( colourPhase2 ) / 4096;
    c = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( colourPhase3 ) / 4096;
    setRGB0( poly, a, b, 0 );
    setRGB1( poly, a, c, b );
    setRGB2( poly, a, c, 0 );
    setRGB3( poly, a, b, c );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    colourPhase1 = ( colourPhase1 + 16 ) & 0x7FF;
    colourPhase2 = ( colourPhase2 + 24 ) & 0x7FF;
    colourPhase3 = ( colourPhase3 + 24 ) & 0x7FF;
    addPrim( &ot[1], poly );
    addPrim( &ot[1], &colourBackdropModes[buf] );
    if ( rec->workA != 0x400 ) {
        rec->workA += 8;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartTiledBackdrop, Map_StepTiledBackdrop },
    { Map_StartActorSlide, Map_StepActorSlide },
    { Map_StartBand, Map_StepBand },
    { Map_StartTintFlicker, Map_StepTintFlicker },
    { Map_StartFlakes, Map_StepFlakes },
    { Map_StartColourBackdrop, Map_StepColourBackdrop },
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
