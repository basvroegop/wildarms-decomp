// map_077.c -- the program of map 77 (nameless: an event after Adlehyde Castle); BIN\CDSTG.BIN
// entry 77. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x3C94 of the program, formerly 3C94.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg077/map_077.h"

/*
================
Map_StartDiagonalFallers

Start handler: takes the first twelve free records for handler n, with the frame count workB
cleared, each drifting right and down by a random multiple (1..4) of 4 sin 0x600 (in 16ths), with
its own animation record (resource 400, entry 2 or 3, mode 1) at a random place left of and above
the screen (cdstg038's Map_StartDiagonalFallers, the other way)
================
*/
void Map_StartDiagonalFallers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 12 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workB = 0;
            rec->workC = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workD = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            count++;
            rec->anim->entry = mainIface->rand() % 2 + 2;
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = -120 - ( mainIface->rand() & 0x3F );
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepDiagonalFallers

Step handler of Map_StartDiagonalFallers' records: unless the debug view is on, the record's
animation drifts right by workC in 32nds and down by workD in 64ths (the fractions kept in
workF, workG); once it is past the bottom or the right edge, it starts again at a random x left
of the screen, or ends after frame 420 (workB)
================
*/
void Map_StepDiagonalFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & RUNF_DEBUG_VIEW ) {
        return;
    }
    rec->workF += rec->workC;
    rec->workG += rec->workD;
    rec->anim->pos.vx += rec->workF >> 5;
    rec->anim->pos.vy += rec->workG >> 6;
    rec->workF &= 0x1F;
    rec->workG &= 0x3F;
    if ( rec->anim->pos.vy > 120 || rec->anim->pos.vx > 160 ) {
        if ( rec->workB > 420 ) {
            rec->id = 0;
        } else {
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = -136;
        }
    }
    rec->workB++;
}

/*
================
Map_StartLeftCover

A black cover that comes in from the left with the scroll of the script. Start handler: records
already running handler 2 take n. If there are none, the first free record takes n, without an
animation and with workC and its width workF cleared, and both buffers' band (a black tile, 0 x
240) is set up
================
*/
void Map_StartLeftCover( s32 n )
{
    progRec_t   *rec;
    TILE            *tile;
    s32             found;
    s32             i;
    s32             buf;

    found = 0;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 2 ) {
            rec->id = n;
            found++;
        }
    }
    if ( found != 0 ) {
        return;
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workC = 0;
            rec->workF = 0;
            // RULE-EXCEPTION: R31, setTile stores the length alone (sb); retail writes the
            // whole tag word, length 3 and no link, then code 0x61
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, retail counts the tiles in the register of the
                // re-entry count (found is dead here)
                for ( found = 0; found < 1; found++ ) {
                    tile = &leftCovers[buf][found];
                    tile->tag = 3 << 24;
                    setcode( tile, 0x61 );
                    setRGB0( tile, 0, 0, 0 );
                    setXY0( tile, 0, 0 );
                    setWH( tile, 0, 240 );
                }
            }
            return;
        }
    }
}

/*
================
Map_StepLeftCover

Step handler of Map_StartLeftCover's record: the buffer's band into entry 4 of the fifth ordering
table, its width workF growing (unless the debug view is on) by the script's scroll
(map->scrollX), in 16ths (the fraction kept in workC). A record with a negative id ends
================
*/
void Map_StepLeftCover( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    TILE    *tile;
    s32     k;

    ot = &arg->ot[4][4];
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    for ( k = 0; k < 1; k++ ) {
        tile = &leftCovers[buf][k];
        if ( !( mainIface->runFlags & RUNF_DEBUG_VIEW ) ) {
            rec->workC += ABS( mainIface->map->scrollX );
            rec->workF += rec->workC >> 4;
            rec->workC &= 0xF;
        }
        tile->w = rec->workF;
        addPrim( ot, tile );
    }
}

/*
================
Map_StartScrollFallers

Four that fall past while the script scrolls the map. Start handler: takes the first four free
records for handler n, with a fall speed of 8 (workD) and the fraction workG cleared, each with
its own animation record (resource 402, entry 18) at x 160, 76 apart from 152 above the screen
================
*/
void Map_StartScrollFallers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 4 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workD = 8;
            rec->workG = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 402;
            rec->anim->entry = 18;
            rec->anim->pos.vx = 160;
            rec->anim->pos.vy = -152 - count * 76;
            rec->anim->pos.vz = 0;
            count++;
        }
    }
}

/*
================
Map_StepScrollFallers

Step handler of Map_StartScrollFallers's records: unless the debug view is on, the animation falls
by the record's speed workD less the script's scroll, in 16ths (the fraction kept in workG);
below y 176 it starts again from 128 above the screen, or ends if the record is turned off
================
*/
void Map_StepScrollFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & RUNF_DEBUG_VIEW ) {
        return;
    }
    rec->workG += rec->workD - mainIface->map->scrollZ;
    rec->anim->pos.vy += rec->workG >> 4;
    rec->workG &= 0xF;
    if ( rec->anim->pos.vy > 176 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
        } else {
            rec->anim->pos.vy = -128;
        }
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
Map_StartActorGlide

Start handler: takes the first free record for handler n, without an animation and with its frame
count workB cleared, at the place of the actor of the kind in script variable 0 (in 16ths), with
a step in the direction of script variable 1 and of the speed in variable 2 (workC its sine,
workD its cosine part; as cdstg088's Map_StartActorGlide)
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
            rec->workB = 0;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x << 4;
            rec->y = mainIface->actors[actor].body.z << 4;
            dir = mainIface->script->vars[1].n;
            // RULE-EXCEPTION: R30, retail keeps the speed in the register of the actor index
            // (dead here), the program's generic local
            actor = mainIface->script->vars[2].n;
            rec->workC = actor * mainIface->rsin( dir ) / 4096;
            rec->workD = actor * mainIface->rcos( dir ) / 4096;
            return;
        }
    }
}

/*
================
Map_StepActorGlide

Step handler of Map_StartActorGlide's record: unless a battle or a screen is on, puts the actor of
the kind in script variable 0 at the record's place, then moves the place by its step; the record
ends after 166 frames (workB). The place is workA / y, in 16ths
================
*/
void Map_StepActorGlide( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( ++rec->workB >= 166 ) {
        rec->id = 0;
        return;
    }
    actor = Map_FindActor( mainIface->script->vars[0].n );
    mainIface->actors[actor].body.x = rec->workA / 16;
    mainIface->actors[actor].body.z = rec->y / 16;
    rec->workA += rec->workC;
    rec->y += rec->workD;
}

/*
================
Map_StartCaption

Start handler: takes the first free record for handler n, without an animation, with its
brightness workB and frame count workA cleared, and sets up both buffers' sprite (120 x 24,
black) and its draw mode (dithered, drawing to the display area allowed)
================
*/
void Map_StartCaption( s32 n )
{
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            rec->workA = 0;
            // RULE-EXCEPTION: R31, setSprt stores the length alone (sb); retail writes the
            // whole tag word, length 4 and no link, then code 0x64
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &captions[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x64 );
                sprt->clut = getClut( 128, 497 );
                setUV0( sprt, 0, 40 );
                setWH( sprt, 120, 24 );
                setRGB0( sprt, 0, 0, 0 );
                setStgDrawMode( &captionModes[buf], 1, 1, getTPage( 0, 1, 704, 256 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepCaption

Step handler of Map_StartCaption's record: unless a battle is on, the buffer's sprite at (100, 98)
from the view's origin, at grey workB, and its draw mode into entry 1 of the fifth ordering
table; the grey goes up by one a frame for the first 128 frames (workA) and down to 0 after frame
248
================
*/
void Map_StepCaption( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;

    ot = &arg->ot[4][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    sprt = &captions[buf];
    setXY0( sprt, x + 100, y + 98 );
    setRGB0( sprt, rec->workB, rec->workB, rec->workB );
    addPrim( ot, sprt );
    addPrim( ot, &captionModes[buf] );
    if ( rec->workA < 128 ) {
        rec->workB++;
    }
    if ( rec->workA > 248 && rec->workB > 0 ) {
        rec->workB--;
    }
    rec->workA++;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartDiagonalFallers, Map_StepDiagonalFallers },
    { Map_StartLeftCover, Map_StepLeftCover },
    { Map_StartScrollFallers, Map_StepScrollFallers },
    { Map_StartActorGlide, Map_StepActorGlide },
    { Map_StartCaption, Map_StepCaption },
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

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F040);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F088);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F08C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F0FC);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F150);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F154);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F278);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F27C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F7F8);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F7FC);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8014F898);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_80151040);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_80151044);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_80151048);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8015104C);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_80151058);

INCLUDE_RODATA("asm/cdstg077/nonmatchings/map_077", D_8015105C);
