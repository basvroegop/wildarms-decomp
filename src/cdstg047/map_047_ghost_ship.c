// map_047_ghost_ship.c -- the program of map 47, Ghost Ship; BIN\CDSTG.BIN entry 47. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xA89C of the program, formerly A89C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg047/map_047_ghost_ship.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F040);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F088);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F08C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F260);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F264);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F268);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F44C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F450);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F57C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014F580);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014FCAC);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014FCB0);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8014FD7C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151778);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8015177C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151780);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151784);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_801517B8);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_801517BC);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151800);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151810);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151820);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151830);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_8015187C);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151898);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_801518F4);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151904);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151908);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151920);

INCLUDE_RODATA("asm/cdstg047/nonmatchings/map_047_ghost_ship", D_80151924);

/*
================
Map_TouchActor5C

For a script: makes the party leader touch the first actor of kind 0x5C
================
*/
void Map_TouchActor5C( void )
{
    fldActor_t          *actor;
    s32                 n;
    s32                 i;

    n = mainIface->actorCount;
    actor = mainIface->actors;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->def->kind == 0x5C ) {
            break;
        }
    }
    mainIface->gameState->leader->touched = mainIface->gameState->leader->lastTouched = i + 1;
}

/*
================
Map_StartLeaderLight

Start handler: a record of handler -n (turned off) is turned on again as n; else takes the first
free record for handler n, and the first time also sets up both buffers' two textured quads
(cdstg038's Map_StartLeaderLight with other texels)
================
*/
void Map_StartLeaderLight( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == ABS( n ) ) {
            rec->id = n;
            rec->workA = 0;
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            if ( leaderLightReady == 0 ) {
                // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes
                // the whole tag word, length 9 and no link, then the code
                for ( buf = 0; buf < 2; buf++ ) {
                    poly = &leaderLights[buf][0];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 2, 704, 256 );
                    poly->clut = getClut( 112, 497 );
                    setUV4( poly, 0, 152, 96, 152, 0, 248, 96, 248 );
                    poly = &leaderLights[buf][1];
                    setcode( poly, 0x2D );
                    poly->tpage = getTPage( 0, 1, 704, 256 );
                    poly->tag = 9 << 24;
                    poly->clut = getClut( 112, 497 );
                    setUV4( poly, 96, 152, 192, 152, 96, 248, 192, 248 );
                }
                leaderLightReady = 1;
            }
            return;
        }
    }
}

/*
================
Map_StepLeaderLight

Step handler of Map_StartLeaderLight's record: unless a battle is on, and while workA is 0, adds
both quads of the buffer to ordering table 3 (entry 1), 96 x 96 around the party leader on the
screen

The quads' corners are locals of their own (x0, x1, y0, y1), as are x and y: retail computes
x's corners before it loads y's operands
================
*/
void Map_StepLeaderLight( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long          *ot;
    fldPlace_t      *leader;
    s16             x;
    s16             y;
    s16             x0;
    s16             x1;
    s16             y0;
    s16             y1;

    ot = arg->ot[3];
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workA == 0 ) {
        leader = mainIface->gameState->leader;
        x = leader->body.x - mainIface->layers[0]->scrollX + mainIface->settings->screenX;
        y = leader->body.z - mainIface->layers[0]->scrollY - 8 + mainIface->settings->screenY;
        x0 = x - 48;
        x1 = x + 48;
        y0 = y - 48;
        y1 = y + 48;
        setXY4( &leaderLights[buf][1], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &leaderLights[buf][1] );
        setXY4( &leaderLights[buf][0], x0, y0, x1, y0, x0, y1, x1, y1 );
        addPrim( &ot[1], &leaderLights[buf][0] );
    }
}

/*
================
Map_StartTintTimeline

Start handler: a record of handler n has its counter workA cleared; else the first free record
takes handler n (workA cleared) and the map's tint (mapTint) stops (its components at 0), layer
record 0 getting flags 0x3. A record of handler 1 gets workA 1 (cdstg038's Map_StartTintTimeline
with handler 1)
================
*/
void Map_StartTintTimeline( s32 n )
{
    progRec_t   *rec;
    s32             slot;
    s32             found;
    s32             other;
    s32             i;

    slot = -1;
    found = -1;
    other = -1;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 && slot == -1 ) {
            slot = i;
        }
        if ( rec->id == n ) {
            found = i;
        }
        if ( rec->id == 1 ) {
            other = i;
        }
    }
    rec = mapRecs;
    if ( found != -1 ) {
        rec[found].workA = 0;
    } else if ( slot != -1 ) {
        rec[slot].id = n;
        rec[slot].anim = NULL;
        rec[slot].workA = 0;
        mainIface->tint->on = 0;
        mainIface->tint->r = 0;
        mainIface->tint->g = 0;
        mainIface->tint->b = 0;
        mainIface->tint->frames = 0;
        mainIface->tint->step = 0;
        mainIface->layers[0]->flags |= 3;
    }
    if ( other != -1 ) {
        mapRecs[other].workA = 1;
    }
}

/*
================
Map_StepTintTimeline

Step handler of Map_StartTintTimeline's record: unless the debug view, a battle, a screen or the
menu is on (a record turned off is freed), a timeline in frames (workA): at 0 the map's tint
(mapTint) starts towards grey 128 and the record viewClip is cleared; at 1080 the fade goes
towards 64, at 1400 towards black; at 1416 towards grey 128 again, viewClip gets 2 and 0x60, 0x60,
and the record of handler 1 has its counter cleared; at 1432 the fade stops at grey 128, layer
record 0 gets flags 0x3 and the record ends (cdstg038's Map_StepTintTimeline with handler 1)
================
*/
void Map_StepTintTimeline( progRec_t *rec )
{
    progRec_t   *other;
    s32             i;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    switch ( rec->workA ) {
    case 0:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 128;
        mainIface->tint->gTo = 128;
        mainIface->tint->bTo = 128;
        mainIface->tint->frames = 0x7D00;
        mainIface->tint->step = 8;
        mainIface->viewClip->state = VIEWCLIP_OFF;
        break;
    case 1080:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 64;
        mainIface->tint->gTo = 64;
        mainIface->tint->bTo = 64;
        mainIface->tint->frames = 0x7D00;
        mainIface->tint->step = 1;
        break;
    case 1400:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 0;
        mainIface->tint->gTo = 0;
        mainIface->tint->bTo = 0;
        mainIface->tint->frames = 32;
        mainIface->tint->step = 1;
        break;
    case 1416:
        mainIface->tint->on = 1;
        mainIface->tint->rTo = 128;
        mainIface->tint->gTo = 128;
        mainIface->tint->bTo = 128;
        mainIface->tint->frames = 0x100;
        mainIface->tint->step = 4;
        mainIface->viewClip->state = VIEWCLIP_HELD;
        mainIface->viewClip->w = 0x60;
        mainIface->viewClip->h = 0x60;
        other = mapRecs;
        for ( i = 0; i < 32; i++, other++ ) {
            if ( other->id == 1 ) {
                other->workA = 0;
                break;
            }
        }
        break;
    case 1432:
        mainIface->tint->on = 0;
        mainIface->tint->r = 128;
        mainIface->tint->g = 128;
        mainIface->tint->b = 128;
        mainIface->layers[0]->flags |= 3;
        rec->id = 0;
        break;
    }
    rec->workA++;
}

/*
================
Map_StartWaveStrips

Start handler: records that run handler 3 switch to handler n; else takes the first free record
for handler n, with its counters cleared and a random start line (0..236, a multiple of 4), and
sets up both buffers' 120 semi-transparent textured strips and their texture windows (as
cdstg059's Map_StartWaveStrips with handler 3)
================
*/
void Map_StartWaveStrips( s32 n )
{
    RECT            tw[2] = { { 0, 0, 128, 128 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             count;
    s32             i;
    s32             buf;

    count = 0;
    for ( i = 0; i < 32; i++ ) {
        if ( mapRecs[i].id == 3 ) {
            mapRecs[i].id = n;
            count++;
        }
    }
    if ( count != 0 ) {
        return;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workF = 0;
            rec->workG = 0;
            rec->workE = 0;
            rec->workH = ABS( mainIface->rand() ) % 240 & ~3;
            // RULE-EXCEPTION: R31, setPolyFT4, setSemiTrans and setShadeTex store the length
            // alone (sb) and the code three times; retail writes the whole tag word, length 9 and
            // no link, and code 0x2F once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, count is the strips' counter as well: retail keeps both in
                // one register, as cdstg035's Map_StartWaveStrips
                for ( count = 0; count < 120; count++ ) {
                    poly = &waveStrips[buf][count];
                    poly->tag = 9 << 24;
                    setcode( poly, 0x2F );
                    poly->tpage = getTPage( 0, 1, 768, 0 );
                    poly->clut = getClut( 0, 487 );
                }
                setStgTexWindow( &waveStripWindows[buf][0], &tw[0] );
                setStgTexWindow( &waveStripWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

INCLUDE_ASM("asm/cdstg047/nonmatchings/map_047_ghost_ship", Map_StepWaveStrips);

#ifdef NON_MATCHING
/*
================
Map_StepWaveStrips

Step handler of Map_StartWaveStrips' record: cdstg059's Map_StepWaveStrips byte for byte (the
draft is ported; cdstg035's wave, every other strip for handler 3). The record counts the frames
in workE, the phases in workF / workG; the start line is workH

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
    step = 2;
    if ( rec->id == 3 ) {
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
        addPrim( ot, poly );
    }
    addPrim( ot, &waveStripWindows[buf][0] );
}
#endif

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[3] = {
    { Map_StartLeaderLight, Map_StepLeaderLight },
    { Map_StartTintTimeline, Map_StepTintTimeline },
    { Map_StartWaveStrips, Map_StepWaveStrips },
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

/*
================
Map_PushTouchedActor

For a script, when the P-Glove (TOOL_P_GLOVE) hits an actor: the actor the leader touches is
pushed off (ACTF_PUSHED) the way the player faces
================
*/
void Map_PushTouchedActor( void )
{
    fldActor_t *actor;

    actor = &mainIface->actors[mainIface->gameState->leader->touched - 1];
    actor->timer = -1;
    actor->flags |= ACTF_PUSHED;
    actor->body.dir = mainIface->gameState->player->dir;
}
