// map_089_bartholomews_ship.c -- the program of map 89 (nameless: aboard Bartholomew's ship);
// BIN\CDSTG.BIN entry 89. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x5F98 of the program, formerly 5F98.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg089/map_089_bartholomews_ship.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F040);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F088);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F08C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F1D4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F1D8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F2FC);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F300);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F4C4);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_8014F4C8);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B28);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B2C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B30);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B34);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B78);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B7C);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B80);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B94);

INCLUDE_RODATA("asm/cdstg089/nonmatchings/map_089_bartholomews_ship", D_80150B98);

/*
================
Map_StartTiledScroll

Start handler: takes the first free record for handler n, without an animation, with workA and
y cleared and layer record 0's scrollX / scrollY in workC / workD, and sets up both
buffers' sprite (322 x 242), its draw mode and two texture windows: a 64 x 64 tile, and the whole
page again after it (as cdstg080's Map_StartBand)
================
*/
void Map_StartTiledScroll( s32 n )
{
    RECT            tw[2] = { { 0, 0, 64, 64 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            rec->y = 0;
            rec->workC = mainIface->layers[0]->scrollX;
            rec->workD = mainIface->layers[0]->scrollY;
            // RULE-EXCEPTION: R31, the sprite's tag as a whole word and code 0x65 at once, as in
            // cdstg074's Map_StartScrollBackdrop
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &tiledScrolls[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x65 );
                sprt->clut = getClut( 192, 487 );
                setWH( sprt, 322, 242 );
                setStgDrawMode( &tiledScrollModes[buf], 0, 1, getTPage( 0, 1, 768, 0 ) );
                setStgTexWindow( &tiledScrollWindows[buf][0], &tw[0] );
                setStgTexWindow( &tiledScrollWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
Map_StepTiledScroll

Step handler of Map_StartTiledScroll's record: unless a battle is on, moves the scroll (workA,
y) by how far layer record 0 moved since the last frame (16 per unit, and 96 a frame to -x),
and adds to entry 511 of the first ordering table, inside the tile's texture window and draw mode,
the sprite at the view's origin with its texture at the scroll / 16 mod 256 (the even part; the
odd pixel moves the sprite instead, as cdstg017's Map_StepScrollScreen)
================
*/
void Map_StepTiledScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    SPRT    *sprt;
    s32     x;
    s32     y;
    s32     dx;
    s32     dz;
    u_long  u;      // the texel offsets, unsigned: retail masks them with andi 0xFE
    u_long  v;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    dx = mainIface->layers[0]->scrollX - rec->workC;
    dz = mainIface->layers[0]->scrollY - rec->workD;
    rec->workC = mainIface->layers[0]->scrollX;
    rec->workD = mainIface->layers[0]->scrollY;
    u = rec->workA / 16 % 256;
    v = rec->y / 16 % 256;
    addPrim( ot, &tiledScrollWindows[buf][1] );
    sprt = &tiledScrolls[buf];
    setXY0( sprt, x - ( u & 1 ), y - ( v & 1 ) );
    setUV0( sprt, u & 0xFE, v & 0xFE );
    addPrim( ot, sprt );
    addPrim( ot, &tiledScrollModes[buf] );
    addPrim( ot, &tiledScrollWindows[buf][0] );
    rec->workA += dx * 16 - 96;
    rec->y += dz * 16;
}

/*
================
Map_StartStreaks

Puts id into the first free record of the map's 32 (id 0), without an animation and with workB
cleared
================
*/
void Map_StartStreaks( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_SetStreakAnim

Gives a streak animation record i (resource 401, entry 0) at its place (workA, y) on the
screen, and requests the map's sound 0
================
*/
void Map_SetStreakAnim( progRec_t *rec, s32 i )
{
    rec->anim = &mapRecAnims[i];
    rec->anim->flags = 0x1000;
    rec->anim->depth = 0;
    rec->anim->resId = 401;
    rec->anim->entry = 0;
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    rec->anim->pos.vz = 0;
    mainIface->requests = MAPREQ_SOUND | SND_MAP;
}

/*
================
Map_StepStreaks

Step handler of Map_StartStreaks' record: every 12th frame starts three records of handler 3, each
in the first free record, at (352, 136), (384, 104) and (384, 168), with their animation
(Map_SetStreakAnim); counts the frames in workB. A record with a negative id ends. A streak gets
its place in workA / y
================
*/
void Map_StepStreaks( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB % 12 == 0 ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 3;
                spark->workA = 352;
                spark->y = 136;
                spark->workB = 0;
                Map_SetStreakAnim( spark, i );
                break;
            }
        }
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 3;
                spark->workA = 384;
                spark->y = 104;
                spark->workB = 0;
                Map_SetStreakAnim( spark, i );
                break;
            }
        }
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 3;
                spark->workA = 384;
                spark->y = 168;
                spark->workB = 0;
                Map_SetStreakAnim( spark, i );
                break;
            }
        }
    }
    rec->workB++;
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
Map_StepStreak

Step handler: workA up by 4 per frame; the animation's offsets are (workA, y) less layer
record 0's scrollX / scrollY and the half screen (160, 120); the record goes off after 55 frames (as
cdstg051's Map_StepSpark)
================
*/
void Map_StepStreak( progRec_t *rec )
{
    rec->workA += 4;
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 55 ) {
        rec->id = 0;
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
Map_StartSparkSource

Start handler: takes the first free record for handler n, without an animation and with workB
cleared, at the place of the actor of the kind in script variable 0 (as cdstg051's
Map_StartSparkSource)
================
*/
void Map_StartSparkSource( s32 n )
{
    progRec_t   *rec;
    s32             actor;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x;
            rec->y = mainIface->actors[actor].body.z;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler of Map_StartSparkSource's record: every 16th frame starts a spark (handler 5) at its
place, with its own animation record (resource 401, entry 1 or 2) there on the screen; counts the
frames in workB. A record with a negative id ends. The place is workA / y
================
*/
void Map_StepSparkSource( progRec_t *rec )
{
    progRec_t   *spark;
    s32             i;

    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( rec->workB & 0xF ) ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 5;
                spark->workA = rec->workA;
                spark->y = rec->y;
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 0;
                spark->anim->resId = 401;
                spark->anim->entry = ( mainIface->rand() & 1 ) + 1;
                spark->anim->pos.vx = spark->workA - mainIface->layers[0]->scrollX - 160;
                spark->anim->pos.vy = spark->y - mainIface->layers[0]->scrollY - 120;
                spark->anim->pos.vz = 0;
                break;
            }
        }
    }
    rec->workB++;
}

/*
================
Map_StepSpark

Step handler of Map_StepSparkSource's sparks: workA up and y down by 2 per frame; the animation's
offsets are (workA, y) less layer record 0's scrollX / scrollY and the half screen (160, 120); the
record goes off after 31 frames (as Map_StepStreak). workB counts the frames
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->workA += 2;
    rec->y -= 2;
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 31 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartRandomSound

Takes the first free record for effect n, without an animation, with workC cleared
================
*/
void Map_StartRandomSound( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->workC = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepRandomSound

Plays the map's sound 5 now and then (one chance in 256 a frame), until the effect is turned off
(id < 0)
================
*/
void Map_StepRandomSound( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( mainIface->rand() & 0xFF ) ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x5;
    }
}

/*
================
Map_StartRepeatSound

Takes the first free record for effect n, without an animation, its frame count workB cleared
================
*/
void Map_StartRepeatSound( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepRepeatSound

Plays system sound 9 every 60 frames, until the effect is turned off (id < 0)
================
*/
void Map_StepRepeatSound( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
    } else if ( rec->workB == ( ( rec->workB / 60 ) * 0x3C ) ) {
        mainIface->requests = MAPREQ_SOUND | 0x9;
    }
    rec->workB += 1;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[7] = {
    { Map_StartTiledScroll, Map_StepTiledScroll },
    { Map_StartStreaks, Map_StepStreaks },
    { NULL, Map_StepStreak },
    { Map_StartSparkSource, Map_StepSparkSource },
    { NULL, Map_StepSpark },
    { Map_StartRandomSound, Map_StepRandomSound },
    { Map_StartRepeatSound, Map_StepRepeatSound },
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
