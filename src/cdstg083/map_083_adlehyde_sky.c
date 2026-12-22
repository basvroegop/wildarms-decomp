// map_083_adlehyde_sky.c -- the program of map 83 (nameless: the sky over Adlehyde); BIN\CDSTG.BIN
// entry 83. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x3B24 of the program, formerly 3B24.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include <inline_c.h>
#include <gtemac.h>
#include "cdstg083/map_083_adlehyde_sky.h"

INCLUDE_ASM("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", Map_StartRisingStrips);

#ifdef NON_MATCHING
/*
================
Map_StartRisingStrips

Start handler: takes the first free record for handler n with workB from the second argument,
workA and y cleared and workD at 0xF00, and sets up both buffers' two rows of 24 strips (176
x 2, the first row semi-transparent) and their draw mode

Parked: registers only. GCC hoists the CLUT constant 0x78C0 out of the strip loop (into t2),
retail builds it in the loop and keeps the tag word in t2 and the table in t3; the code as a
default with an override, a ternary, if / else, and its place before or after the tag do not
change that (tried). Lane 68: -dL shows the inner loop at 28 insns; at 30 (setcode with the
?: inline) the loop pass keeps 0x78C0 in the loop as retail, but then the code is set after the tag.
Lane 105: -dL moves the tag word (regno 102) and 0x78C0 (103) at life 1 and then finds 176 and 2
not desirable (the threshold falls as movables are moved); retail moves only the tag. A walking
sprt (sprt++), the stores through &risingStrips[buf][row][k] without sprt, setClut, sprt->w / h:
no better (the pointer walk and no-local forms worse)
================
*/
// RULE-EXCEPTION: R25, defined with a second parameter that main's call through the table
// (unk_0( argc )) does not pass: retail stores $a1, which nothing in the function sets
void Map_StartRisingStrips( s32 n, s32 arg )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             row;
    s32             k;
    s32             code;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = arg;
            rec->workA = 0;
            rec->y = 0;
            rec->workD = 0xF00;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            // or 0x65
            for ( buf = 0; buf < 2; buf++ ) {
                for ( row = 0; row < 2; row++ ) {
                    for ( k = 0; k < 24; k++ ) {
                        sprt = &risingStrips[buf][row][k];
                        code = 0x65;
                        if ( row == 0 ) {
                            code = 0x66;
                        }
                        sprt->tag = 4 << 24;
                        setcode( sprt, code );
                        sprt->clut = getClut( 0, 483 );
                        setWH( sprt, 176, 2 );
                    }
                }
                setStgDrawMode( &risingStripModes[buf], 0, 1, getTPage( 0, 1, 512, 0 ) );
            }
            return;
        }
    }
}
#endif

/*
================
Map_StepRisingStrips

Step handler of Map_StartRisingStrips's record: unless a battle or a screen is on (a record turned
off is freed), adds to ordering table 0 (entry 511) both rows of 24 two-pixel strips at the screen
offset + 64, 24 down and rising with workD / 16: each strip's u waves with the phase workA (64 on
per strip), the first row's v from 140 with a brightness waving with workA, the second row's v
from 64 less a 64th of the sine of y; then the draw mode. workA moves on by 16, y by 8, and workD
goes down by 2 to 0. workB keeps the start handler's argument, which nothing reads
================
*/
void Map_StepRisingStrips( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         top;
    s32         rise;
    s32         wave;
    s32         x;
    s32         y;
    s32         phase;
    s32         u;
    s32         v;
    s32         bright;
    s32         row;
    s32         i;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    phase = rec->workA;
    wave = rec->workA;
    top = 64 - mainIface->rsin( rec->y ) / 64;
    rise = rec->workD / 16;
    for ( row = 0; row < 2; row++ ) {
        for ( i = 0; i < 24; i++ ) {
            sprt = &risingStrips[buf][row][i];
            u = 40 - mainIface->rsin( phase ) * 40 / 4096;
            if ( row == 0 ) {
                v = i * 2 + 140;
                bright = 96 - mainIface->rsin( wave ) * 80 / 4096;
                setRGB0( sprt, bright, bright, bright );
            } else {
                v = top + i * 2;
            }
            phase = ( phase + 64 ) & 0xFFF;
            setUV0( sprt, u, v );
            setXY0( sprt, x + 64, i * 2 + ( y + 24 ) - rise );
            addPrim( ot, sprt );
        }
    }
    addPrim( ot, &risingStripModes[buf] );
    rec->workA = ( rec->workA + 16 ) & 0xFFF;
    rec->y = ( rec->y + 8 ) & 0xFFF;
    if ( rec->workD != 0 ) {
        rec->workD -= 2;
    }
}

/*
================
Map_ResetFlake

Starts flake i again: 120 above the middle and 512 deep, at a random x in a band whose width
follows the flake's timer flakeDelays (-99, never started, counts as 480), with a random shape
(0..3) and fall speed (1..2), as cdstg098's Map_ResetFlake
================
*/
void Map_ResetFlake( s32 i )
{
    s32 t;
    s32 w;
    s32 n;

    t = flakeDelays[i];
    if ( t == -99 ) {
        t = 480;
    }
    w = t - 479;
    if ( w < 0 ) {
        w = t - 416;
    }
    n = ( w >> 6 ) + 1;
    flakePoints[i].vx = mainIface->rand() % n * 9 - n * 9 / 2;
    flakePoints[i].vy = -120;
    flakePoints[i].vz = 512;
    flakeKinds[i] = mainIface->rand() % 4;
    flakeSpeeds[i] = mainIface->rand() % 2 + 1;
}

/*
================
Map_StartFlakes

Start handler: takes the first free record for handler n, clears the three turns and sets up the
54 flakes: started by Map_ResetFlake (their timers flakeDelays are data), at scale 1, unturned, with
a grey semi-transparent triangle per buffer (cdstg098's Map_StartFlakes without the timers)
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
                for ( k = 0; k < 54; k++ ) {
                    Map_ResetFlake( k );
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

Step handler: the 54 flakes, as cdstg098's Map_StepFlakes: each one whose timer has run out (-99:
never) is placed in the view: its point turned by flakeFieldTurn, then its own turn flakeTurns and
scale flakeScales about it; its triangle (shape flakeKinds) goes into entry 1 of the second
ordering table. It falls by its speed down to 152 and stays there (it does not start again); its
turn moves on by a random 0..56 about x and y
================
*/
void Map_StepFlakes( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_F3 *poly;
    s32     shape;
    s32     i;

    ot = &arg->ot[1][1];
    mainIface->RotMatrix( &flakeFieldTurn, &flakeFieldMatrix );
    for ( i = 0; i < 54; i++ ) {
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
        }
        flakeTurns[i].vx += mainIface->rand() % 8 * 8;
        flakeTurns[i].vy += mainIface->rand() % 8 * 8;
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
Map_DropFlakeAtActor

Starts flake n (script variable 1) at once with shape 1 at the screen place of the first actor
of kind n, 512 deep
================
*/
void Map_DropFlakeAtActor( void )
{
    s32 n;
    s32 actor;

    n = mainIface->script->vars[1].n;
    actor = Map_FindActor( n );
    flakePoints[n].vx = mainIface->actors[actor].body.x - mainIface->layers[0]->scrollX - 160;
    flakePoints[n].vy = mainIface->actors[actor].body.z - mainIface->layers[0]->scrollY - 120;
    flakePoints[n].vz = 512;
    flakeDelays[n] = 1;
    flakeKinds[n] = 1;
}

/*
================
Map_StartFlashTimeline

Seven flashes with a sound at fixed times. Start handler: takes the first free record for handler
n at step 0 of flashSteps (its delay in workB) and gives it its own animation record (resource
400, entry 11) at 320, 0
================
*/
void Map_StartFlashTimeline( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workA = 0;
            rec->workB = flashSteps[rec->workA].delay;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 11;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 0;
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
Map_IsAnimDone

1 once the animation of the record has played its entry to the end, or is stopped; else 0
================
*/
s32 Map_IsAnimDone( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 done;

    anim = rec->anim;
    done = 0;
    entry = &anim->entries[anim->entry];
    if ( ( anim->hold == 0 && anim->frame + 1 >= entry->count ) || anim->hold == 0x8000 ) {
        done = 1;
    }
    return done;
}

/*
================
Map_StepFlashTimeline

Step handler of Map_StartFlashTimeline's record: workB counts down; at 0 the animation starts
again at step workA of flashSteps (mirrored when the step says so) and the screen fades from 0x40
to 0xC0 in 0x20 frames, with the map's sound 6; at -5 it fades back in 4 frames; below that, once
the animation is done, the next step's delay goes to workB
================
*/
void Map_StepFlashTimeline( progRec_t *rec )
{
    switch ( rec->workB ) {
    case 0:
        if ( flashSteps[rec->workA++].mirror == 0 ) {
            rec->anim->flags = 0x1002;
        } else {
            rec->anim->flags = 0x1003;
        }
        rec->anim->frame = -1;
        rec->anim->hold = 0;
        rec->anim->pos.vx = 0;
        mainIface->fade->r = 0x40;
        mainIface->fade->g = 0x40;
        mainIface->fade->b = 0x40;
        mainIface->fade->rTo = 0xC0;
        mainIface->fade->gTo = 0xC0;
        mainIface->fade->bTo = 0xC0;
        mainIface->fade->speed = 0x20;
        mainIface->fade->mode = 0x101;
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x6;
        break;
    case -5:
        mainIface->fade->r = 0xC0;
        mainIface->fade->g = 0xC0;
        mainIface->fade->b = 0xC0;
        mainIface->fade->rTo = 0x40;
        mainIface->fade->gTo = 0x40;
        mainIface->fade->bTo = 0x40;
        mainIface->fade->speed = 4;
        mainIface->fade->mode = 0x101;
        break;
    default:
        if ( rec->workB < 0 && Map_IsAnimDone( rec ) ) {
            rec->workB = flashSteps[rec->workA].delay;
            rec->anim->pos.vx = 320;
        }
        break;
    }
    rec->workB--;
}

/*
================
Map_StartBlast

A blast at a place the script gives, and two that rise from it. Start handler: takes the first
three free records, for handlers n, n + 1 and n + 2, each with its own animation record (resource
400): the first (entry 12) at the place in script variables 0 and 1; the other two (entries 15 and
20) waiting 22 frames, with that place in workA / y, 32 and 64 lower
================
*/
void Map_StartBlast( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n + count;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->pos.vz = 0;
            if ( count == 0 ) {
                rec->workB = 0;
                rec->anim->entry = 12;
                rec->anim->pos.vx = mainIface->script->vars[0].n;
                rec->anim->pos.vy = mainIface->script->vars[1].n;
            } else {
                if ( count == 1 ) {
                    rec->workA = mainIface->script->vars[0].n;
                    rec->y = mainIface->script->vars[1].n + 32;
                    rec->workB = 22;
                    rec->anim->entry = 15;
                    rec->anim->pos.vx = 320;
                    rec->anim->pos.vy = 0;
                } else {
                    rec->workA = mainIface->script->vars[0].n;
                    rec->y = mainIface->script->vars[1].n + 64;
                    rec->workB = 22;
                    rec->anim->entry = 20;
                    rec->anim->pos.vx = 320;
                    rec->anim->pos.vy = 0;
                }
            }
            count++;
        }
    }
}

/*
================
Map_StepBlast

Step handler of the first of Map_StartBlast's records: once its animation is done it plays entry
13; 24 frames later entry 16; once that is done the record is freed. The state is workB, the
frames left workA
================
*/
void Map_StepBlast( progRec_t *rec )
{
    switch ( rec->workB ) {
    case 0:
        if ( Map_IsAnimDone( rec ) ) {
            rec->anim->flags = 0x1002;
            rec->anim->entry = 13;
            rec->workA = 24;
            rec->workB++;
        }
        break;
    case 1:
        if ( --rec->workA == 0 ) {
            rec->anim->flags = 0x1002;
            rec->anim->entry = 16;
            rec->workA = 24;
            rec->workB++;
        }
        break;
    case 2:
        if ( Map_IsAnimDone( rec ) ) {
            rec->id = 0;
        }
        break;
    }
}

/*
================
Map_StepBlastRiser

Step handler of the second of Map_StartBlast's records: when its wait runs out it plays entry 15
at its place workA / y, then rises by 1 a frame until the animation is done and the record is
freed. The wait is workB
================
*/
void Map_StepBlastRiser( progRec_t *rec )
{
    if ( rec->workB == 0 ) {
        rec->anim->flags = 0x1002;
        rec->anim->entry = 15;
        rec->anim->pos.vx = rec->workA;
        rec->anim->pos.vy = rec->y;
    } else if ( rec->workB < 0 ) {
        rec->anim->pos.vy--;
        if ( Map_IsAnimDone( rec ) ) {
            rec->id = 0;
        }
    }
    rec->workB--;
}

/*
================
Map_StepBlastRiserFast

Step handler of the third of Map_StartBlast's records: as Map_StepBlastRiser with entry 20, rising
by 3 a frame. The place is workA / y, the wait workB
================
*/
void Map_StepBlastRiserFast( progRec_t *rec )
{
    if ( rec->workB == 0 ) {
        rec->anim->flags = 0x1002;
        rec->anim->entry = 20;
        rec->anim->pos.vx = rec->workA;
        rec->anim->pos.vy = rec->y;
    } else if ( rec->workB < 0 ) {
        rec->anim->pos.vy -= 3;
        if ( Map_IsAnimDone( rec ) ) {
            rec->id = 0;
        }
    }
    rec->workB--;
}

/*
================
Map_StartLoneRiser

One that rises from below the screen. Start handler: takes the first free record for handler n,
its height y at 0xC00 (in 16ths) and 810 frames to wait, with its own animation record
(resource 400, entry 14) at 0, 192
================
*/
void Map_StartLoneRiser( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->y = 0xC00;
            rec->workB = 810;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = 14;
            rec->anim->pos.vx = 0;
            rec->anim->pos.vy = 192;
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
Map_StepLoneRiser

Step handler of Map_StartLoneRiser's record: the animation rises with y / 16 (4 a frame in 16ths);
when the wait runs out it plays entry 17 and requests the map's sound 9; once that is done the
record is freed. The wait is workB
================
*/
void Map_StepLoneRiser( progRec_t *rec )
{
    rec->anim->pos.vy = rec->y / 16;
    rec->y -= 4;
    if ( --rec->workB == 0 ) {
        rec->anim->flags = 0x1002;
        rec->anim->resId = 400;
        rec->anim->entry = 17;
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x9;
    } else if ( rec->workB < 0 && Map_IsAnimDone( rec ) ) {
        rec->id = 0;
    }
}

/*
================
Map_StartPlaceTimeline

Six animations at fixed times and places of the map. Start handler: takes the first free record
for handler n at step 0 of placeSteps (its delay in workB) and gives it its own animation record
(resource 400, entry 18) at 320, 0
================
*/
void Map_StartPlaceTimeline( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workA = 0;
            rec->workB = placeSteps[rec->workA].delay;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 18;
            rec->anim->pos.vx = 320;
            rec->anim->pos.vy = 0;
            rec->anim->pos.vz = 0;
            return;
        }
    }
}

/*
================
Map_StepPlaceTimeline

Step handler of Map_StartPlaceTimeline's record: workB counts down; at 0 the animation starts
again at step workA of placeSteps (mirrored when the step says so), at the step's map place on the
screen; below 0, once the animation is done, the next step's delay goes to workB and the
animation moves off screen
================
*/
void Map_StepPlaceTimeline( progRec_t *rec )
{
    if ( rec->workB == 0 ) {
        if ( placeSteps[rec->workA].mirror == 0 ) {
            rec->anim->flags = 0x1002;
        } else {
            rec->anim->flags = 0x1003;
        }
        rec->anim->frame = -1;
        rec->anim->hold = 0;
        rec->anim->pos.vx = placeSteps[rec->workA].x - mainIface->layers[0]->scrollX - 160;
        rec->anim->pos.vy = placeSteps[rec->workA].z - mainIface->layers[0]->scrollY - 120;
        rec->workA++;
    } else if ( rec->workB < 0 && Map_IsAnimDone( rec ) ) {
        rec->workB = placeSteps[rec->workA].delay;
        rec->anim->pos.vx = 320;
        rec->anim->pos.vy = 0;
    }
    rec->workB--;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[8] = {
    { (void (*)( s32 n ))Map_StartRisingStrips, Map_StepRisingStrips },
    { Map_StartFlakes, Map_StepFlakes },
    { Map_StartFlashTimeline, Map_StepFlashTimeline },
    { Map_StartBlast, Map_StepBlast },
    { NULL, Map_StepBlastRiser },
    { NULL, Map_StepBlastRiserFast },
    { Map_StartLoneRiser, Map_StepLoneRiser },
    { Map_StartPlaceTimeline, Map_StepPlaceTimeline },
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

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F040);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F088);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F08C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F20C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F210);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F38C);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8014F390);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_801506D8);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_801506DC);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_801506E0);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_801506E4);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_80150740);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_80150744);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_80150748);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_80150758);

INCLUDE_RODATA("asm/cdstg083/nonmatchings/map_083_adlehyde_sky", D_8015075C);
