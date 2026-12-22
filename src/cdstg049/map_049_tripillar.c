// map_049_tripillar.c -- the program of map 49, Tripillar; BIN\CDSTG.BIN entry 49. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xB2F8 of the program, formerly B2F8.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg049/map_049_tripillar.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F040);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F088);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F08C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F37C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F380);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F384);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F568);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F56C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F6A0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014F6A4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014FFC8);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_8014FFCC);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_801500D0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152CE0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152CE4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152CE8);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152CEC);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152D40);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152D44);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152DB4);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152E80);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152E90);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152EA0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152EB0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152EF0);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F00);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F10);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F20);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F3C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F4C);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F50);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F68);

INCLUDE_RODATA("asm/cdstg049/nonmatchings/map_049_tripillar", D_80152F6C);

/*
================
Map_GatherParty

For a script: the party gathers at the leader: character 0 on its place, 1 and 2 beside it
================
*/
void Map_GatherParty( void )
{
    gameState_t *game;
    s32 x;
    s32 z;

    game = mainIface->gameState;
    x = game->leader->body.x;
    z = game->leader->body.z;
    game->charMaps[2] = 49;
    game->charMaps[1] = 49;
    game->charMaps[0] = 49;
    mainIface->gameState->places[0].body.x = x;
    mainIface->gameState->places[0].body.z = z;
    mainIface->gameState->places[0].body.dir = 12;
    mainIface->gameState->places[1].body.x = x + 19;
    mainIface->gameState->places[1].body.z = z + 11;
    mainIface->gameState->places[1].body.dir = 18;
    mainIface->gameState->places[2].body.x = x - 19;
    mainIface->gameState->places[2].body.z = z + 11;
    mainIface->gameState->places[2].body.dir = 6;
}

/*
================
Map_SetFlag

Sets flag n of the game (gameFlags)
================
*/
void Map_SetFlag( s32 n )
{
    mainIface->gameFlags[n / 32] |= 1 << ( n % 32 );
}

/*
================
Map_ClearFlag

Clears flag n of the game (gameFlags)
================
*/
void Map_ClearFlag( s32 n )
{
    mainIface->gameFlags[n / 32] &= ~( 1 << ( n % 32 ) );
}

/*
================
Map_TestFlag

Flag n of the game (gameFlags): -1 if set, else 0
================
*/
s32 Map_TestFlag( s32 n )
{
    u32 flag;

    flag = mainIface->gameFlags[n / 32] & ( 1 << ( n % 32 ) );
    return flag ? -1 : 0;
}

/*
================
Map_PlaceUnflaggedParty

For a script: puts each character whose flag 0x487 + id is clear at a place of its own

R36: an implicit-int definition in the original: retail keeps $v0 (the last flag test) live at
the exit, so it falls off the end with no return, as retail
================
*/
s32 Map_PlaceUnflaggedParty( void )
{
    if ( Map_TestFlag( 0x487 ) == 0 ) {
        mainIface->gameState->places[0].body.x = 0x280;
        mainIface->gameState->places[0].body.z = 0x28C;
        mainIface->gameState->places[0].body.dir = 12;
    }
    if ( Map_TestFlag( 0x488 ) == 0 ) {
        mainIface->gameState->places[1].body.x = 0x293;
        mainIface->gameState->places[1].body.z = 0x297;
        mainIface->gameState->places[1].body.dir = 18;
    }
    if ( Map_TestFlag( 0x489 ) == 0 ) {
        mainIface->gameState->places[2].body.x = 0x26D;
        mainIface->gameState->places[2].body.z = 0x297;
        mainIface->gameState->places[2].body.dir = 6;
    }
}

/*
================
Map_StartWaveStrips

Start handler: takes the first free record for handler n, with its counters cleared and a random
start line (0..236, a multiple of 4), and sets up both buffers' 120 semi-transparent strips and
their texture windows (cdstg059's Map_StartWaveStrips without its handler switch)
================
*/
void Map_StartWaveStrips( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;
    s32             strip;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            rec->workF = 0;
            rec->workG = 0;
            rec->workE = 0;
            rec->workH = ABS( mainIface->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 9 and no link, and code
            // 0x2E once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( strip = 0; strip < 120; strip++ ) {
                    poly = &waveStrips[buf][strip];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2E );
                    poly->tpage = getTPage( 0, 1, 576, 0 );
                    poly->clut = getClut( 0, 484 );
                }
                setStgTexWindow( &waveStripWindows[buf][0], &tw[0] );
                setStgTexWindow( &waveStripWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg049/nonmatchings/map_049_tripillar", Map_StepWaveStrips);

#ifdef NON_MATCHING
/*
================
Map_StepWaveStrips

Step handler of Map_StartWaveStrips' record: cdstg059's wave (Map_StepWaveStrips) without the
handler switch, every other strip unless the record runs handler 1, its brightness workA rising by
2 to 0xC0. The record counts the frames in workE, the phases in workF / workG; the start line is
workH

Parked, 10 words off (2026-12-02): the strip's upper line as a local y = i * 2 set before the odd
test and the lower line as ( i + 1 ) * 2 give retail's induction variables (only i * 2 + 2 is
reduced; i * 2 is computed afresh before the test). Left: retail's v2 is rec->workG / 2 + ( i + 1 )
with i + 1 computed afresh; spelled so, GCC combines that i + 1 with the two inside the lower lines
and reduces it (-dL: worth while with three, not with two); without the grouping it adds i, then 1
================
*/
void Map_StepWaveStrips( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         step;
    s32         i;
    s32         odd;
    s32         x;
    s32         y;

    ot = &arg->ot[4][4];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    addPrim( ot, &waveStripWindows[buf][1] );
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
        if ( !( ++rec->workE & 0xF ) ) {
            rec->workH = ( rec->workH + 4 ) % 240;
        }
        rec->workF++;
        rec->workF %= 256;
        rec->workG++;
        rec->workG %= 256;
    }
    if ( rec->workA != 0xC0 ) {
        rec->workA += 2;
    }
    step = 2;
    if ( rec->id == 1 ) {
        step = 1;
    }
    for ( i = 0; i < 120; i += step ) {
        odd = i & 1;
        x = mainIface->rsin( ( ( rec->workF + i ) << 5 ) + ( odd << 11 ) ) / 64;
        poly = &waveStrips[buf][i];
        if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_MENU ) ) ) {
            y = i * 2;
            if ( odd ) {
                poly->x0 = poly->x2 = x - 64;
                poly->y0 = poly->y1 = y;
                poly->x1 = poly->x3 = x + 384;
                poly->y2 = poly->y3 = ( i + 1 ) * 2;
            } else if ( ( y + rec->workH ) % 240 < ( ( i + 1 ) * 2 + rec->workH ) % 240 ) {
                poly->x0 = poly->x2 = x - 64;
                poly->x1 = poly->x3 = x + 384;
                poly->y0 = poly->y1 = ( y + rec->workH ) % 240;
                poly->y2 = poly->y3 = ( ( i + 1 ) * 2 + rec->workH ) % 240;
            }
            poly->u0 = poly->u2 = rec->workF / 2;
            poly->u1 = poly->u3 = rec->workF / 2 + 127;
            poly->v0 = poly->v1 = rec->workG / 2 + i;
            poly->v2 = poly->v3 = rec->workG / 2 + i + 1;
        }
        setRGB0( poly, rec->workA, rec->workA, rec->workA );
        addPrim( ot, poly );
    }
    addPrim( ot, &waveStripWindows[buf][0] );
}
#endif

/*
================
Map_StartColourBackdrop

Start handler: takes the first free record for handler n, with workA and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode (as cdstg040's
Map_StartColourBackdrop)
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
                setStgDrawMode( &colourBackdropModes[buf], 0, 1, getTPage( 0, 1, 576, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepColourBackdrop

Step handler of Map_StartColourBackdrop's record: unless a battle is on, adds the buffer's screen
quad and its draw mode to ordering table 0 (entry 511): its corners' red and blue swing with the
three colour phases, scaled by the record's fade-in workA (up by 8 a frame to 0x400; cdstg084's
Map_StepColourBackdrop without its colour offsets)
================
*/
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    POLY_G4     *poly;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         fade;
    s32         blue;
    s32         red0;
    s32         red1;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    poly = &colourBackdrops[buf];
    fade = rec->workA;
    blue = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( colourPhase1 ) / 4096;
    red0 = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( colourPhase2 ) / 4096;
    red1 = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( colourPhase3 ) / 4096;
    setRGB0( poly, red0, 0, blue );
    setRGB1( poly, red1, 0, blue );
    setRGB2( poly, red1, 0, blue );
    setRGB3( poly, red0, 0, blue );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    colourPhase1 = ( colourPhase1 + 16 ) & 0x7FF;
    colourPhase2 = ( colourPhase2 + 24 ) & 0x7FF;
    colourPhase3 = ( colourPhase3 + 24 ) & 0x7FF;
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &colourBackdropModes[buf] );
    if ( rec->workA != 0x400 ) {
        rec->workA += 8;
    }
}

/*
================
Map_ResetTargetLine

Starts line i again: both ends at a random point of the screen (in 16ths), 6..11 steps, a step
per frame that reaches the target point (targetLineX, targetLineY) in that many, and 3 steps less
left (as cdstg018's Map_ResetZoomLine)
================
*/
void Map_ResetTargetLine( s32 i )
{
    targetLines[i].head.vx = targetLines[i].tail.vx = mainIface->rand() % 320 * 16;
    targetLines[i].head.vy = targetLines[i].tail.vy = mainIface->rand() % 240 * 16;
    targetLines[i].steps = targetLines[i].left = mainIface->rand() % 6 + 6;
    targetLines[i].tailMoves = 0;
    targetLines[i].colourTicks = 0;
    targetLines[i].step.vx = ( targetLineX * 16 - targetLines[i].head.vx ) / targetLines[i].steps;
    targetLines[i].step.vy = ( targetLineY * 16 - targetLines[i].head.vy ) / targetLines[i].steps;
    targetLines[i].steps -= 3;
    targetLines[i].left = targetLines[i].steps;
}

/*
================
Map_StartTargetLines

30 lines that shoot from random points to one target on the screen. Start handler: takes the first
30 free records for handler n, without an animation, each with its number in workB and 10 times
it in workE, starts its line (Map_ResetTargetLine) and sets up both buffers' semi-transparent
line
================
*/
void Map_StartTargetLines( s32 n )
{
    progRec_t   *rec;
    LINE_F2         *line;
    s32             count;
    s32             i;
    s32             buf;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 30 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = count;
            rec->workE = count * 10;
            Map_ResetTargetLine( count );
            // RULE-EXCEPTION: R31, setLineF2 and setSemiTrans store the length alone (sb) and
            // the code twice; retail writes the whole tag word, length 3 and no link, then code
            // 0x42
            for ( buf = 0; buf < 2; buf++ ) {
                line = &targetLinePrims[buf][count];
                line->tag = 3 << 24;
                setcode( line, 0x42 );
            }
            count++;
        }
    }
}

/*
================
Map_StepTargetLines

Step handler of Map_StartTargetLines's records: unless a battle is on, once the record's delay
workE has run out, adds its line (the record's number workB; both ends in 16ths from the view's
origin, colour colourTicks mod 7 of targetLineColours) to entry 510 of the first ordering table;
moves the head by the step until the steps have run out, then the tail, and starts the line again
(Map_ResetTargetLine) when the tail has run out as well
================
*/
void Map_StepTargetLines( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    LINE_F2 *line;
    s32     x;
    s32     y;
    s32     i;
    s32     c;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( --rec->workE > 0 ) {
        return;
    }
    i = rec->workB;
    rec->workE = 0;
    c = targetLines[i].colourTicks % 7;
    line = &targetLinePrims[buf][i];
    setXY2( line, targetLines[i].head.vx / 16 + x, targetLines[i].head.vy / 16 + y,
            targetLines[i].tail.vx / 16 + x, targetLines[i].tail.vy / 16 + y );
    setRGB0( line, targetLineColours[c][0], targetLineColours[c][2], targetLineColours[c][1] );
    addPrim( &ot[510], line );
    if ( targetLines[i].tailMoves == 0 ) {
        targetLines[i].head.vx += targetLines[i].step.vx;
        targetLines[i].head.vy += targetLines[i].step.vy;
    } else {
        targetLines[i].tail.vx += targetLines[i].step.vx;
        targetLines[i].tail.vy += targetLines[i].step.vy;
    }
    if ( targetLines[i].left != 0 ) {
        targetLines[i].left--;
    } else {
        targetLines[i].tailMoves = 1;
        targetLines[i].left = targetLines[i].steps;
    }
    targetLines[i].colourTicks++;
    if ( targetLines[i].left == 0 && targetLines[i].tailMoves == 1 ) {
        Map_ResetTargetLine( i );
    }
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
Map_StartActorSwap

Two actors change places in a half circle; the script swaps its two variables along. Start
handler: takes the first free record for handler n, between the actors of kind 87 + script
variables 0 and 1 (their places workC, workD and workF, workG, their indexes workE and
workH): its place (workA, y) is half way, workB cleared
================
*/
void Map_StartActorSwap( s32 n )
{
    progRec_t   *rec;
    s32             id;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            id = Map_FindActor( mainIface->script->vars[0].n + 87 );
            rec->workC = mainIface->actors[id].body.x;
            rec->workD = mainIface->actors[id].body.z;
            rec->workE = id;
            id = Map_FindActor( mainIface->script->vars[1].n + 87 );
            rec->workF = mainIface->actors[id].body.x;
            rec->workG = mainIface->actors[id].body.z;
            rec->workH = id;
            rec->workA = rec->workC + ( rec->workF - rec->workC ) / 2;
            rec->y = rec->workD + ( rec->workG - rec->workD ) / 2;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepActorSwap

Step handler of Map_StartActorSwap's record: unless a battle, a screen or the menu is on, turns both
actors about the record's place (workA, y) by workB, and the places of the characters in script
variables 0 and 1 (gameState.places) with them; at a half turn (0x800) each stands on the other's
starting place; the turn goes on by 0x20 per frame, and the record ends after the half turn
================
*/
void Map_StepActorSwap( progRec_t *rec )
{
    s32 id;
    s32 angle;
    s32 x;
    s32 z;
    s32 dx0;
    s32 dz0;
    s32 dx1;
    s32 dz1;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    id = rec->workE;
    angle = rec->workB;
    x = rec->workA;
    z = rec->y;
    dx0 = x - rec->workC;
    dz0 = z - rec->workD;
    dx1 = x - rec->workF;
    dz1 = z - rec->workG;
    mainIface->actors[id].body.x =
        x - ( dx0 * mainIface->rcos( angle ) - dz0 * mainIface->rsin( angle ) ) / 4096;
    mainIface->actors[id].body.z =
        z - ( dx0 * mainIface->rsin( angle ) + dz0 * mainIface->rcos( angle ) ) / 4096;
    mainIface->gameState->places[mainIface->script->vars[0].n].body.x =
        mainIface->actors[id].body.x;
    mainIface->gameState->places[mainIface->script->vars[0].n].body.z =
        mainIface->actors[id].body.z;
    if ( rec->workB == 0x800 ) {
        mainIface->actors[id].body.x = rec->workF;
        mainIface->actors[id].body.z = rec->workG;
        mainIface->gameState->places[mainIface->script->vars[0].n].body.x = rec->workF;
        mainIface->gameState->places[mainIface->script->vars[0].n].body.z = rec->workG;
    }
    id = rec->workH;
    mainIface->actors[id].body.x =
        x - ( dx1 * mainIface->rcos( angle ) - dz1 * mainIface->rsin( angle ) ) / 4096;
    mainIface->actors[id].body.z =
        z - ( dx1 * mainIface->rsin( angle ) + dz1 * mainIface->rcos( angle ) ) / 4096;
    mainIface->gameState->places[mainIface->script->vars[1].n].body.x =
        mainIface->actors[id].body.x;
    mainIface->gameState->places[mainIface->script->vars[1].n].body.z =
        mainIface->actors[id].body.z;
    if ( rec->workB == 0x800 ) {
        mainIface->actors[id].body.x = rec->workC;
        mainIface->actors[id].body.z = rec->workD;
        mainIface->gameState->places[mainIface->script->vars[1].n].body.x = rec->workC;
        mainIface->gameState->places[mainIface->script->vars[1].n].body.z = rec->workD;
    }
    rec->workB += 0x20;
    if ( rec->workB > 0x800 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartWaveStrips, Map_StepWaveStrips },
    { Map_StartColourBackdrop, Map_StepColourBackdrop },
    { Map_StartTargetLines, Map_StepTargetLines },
    { Map_StartActorSwap, Map_StepActorSwap },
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
