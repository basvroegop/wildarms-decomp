// map_088.c -- the program of map 88 (nameless: an event after the Forest Mound); BIN\CDSTG.BIN
// entry 88. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x3F18 of the program, formerly 3F18.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg088/map_088.h"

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
the actor of the kind in script variable 0 (in 16ths), with a step in the direction of script
variable 1 and of the speed in variable 2 (workC its sine, workD its cosine part; cdstg087's
Map_StartActorGlide with the speed)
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
the kind in script variable 0 at the record's place, then moves the place by its step. A record
with a negative id ends. The place is workA / y, in 16ths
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
    actor = Map_FindActor( mainIface->script->vars[0].n );
    mainIface->actors[actor].body.x = rec->workA / 16;
    mainIface->actors[actor].body.z = rec->y / 16;
    rec->workA += rec->workC;
    rec->y += rec->workD;
}

/*
================
Map_StartActorAnim

Start handler: takes the first free record for handler n and gives it its own animation record
(resource 401, entry 0) at the place on the screen of the actor of the kind in script variable 0
(layer record 0's offsets, 160 and 104 off; as cdstg057's Map_StartLeaderAnim)
================
*/
void Map_StartActorAnim( s32 n )
{
    progRec_t   *rec;
    fldLayer_t      *layer;
    s32             actor;
    s32             i;

    layer = mainIface->layers[0];
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 401;
            rec->anim->entry = 0;
            rec->anim->pos.vx = mainIface->actors[actor].body.x - layer->scrollX - 160;
            rec->anim->pos.vy = mainIface->actors[actor].body.z - layer->scrollY - 104;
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
Map_StepActorAnim

Unless the debug view, a battle, a screen or the menu is on: turns the record off (id 0) once its
animation is done
================
*/
void Map_StepActorAnim( progRec_t *rec )
{
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && Map_IsAnimDone( rec ) ) {
        rec->id = 0;
    }
}

/*
================
Map_StartSparkSource

Start handler: takes the first free record for handler n, without an animation and with workB
cleared, at the place of the actor of the kind in script variable 0, 8 down in z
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
            rec->y = mainIface->actors[actor].body.z + 8;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepSparkSource

Step handler of Map_StartSparkSource's record: every 12 frames (workB) takes the first free record
for handler 4 as a spark at a random spot within 8 of the record's place, with its own animation
record (resource 400, entry 43 or 44, mode 1) there on the screen. A record with a negative id
ends. The place is workA / y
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
    if ( rec->workB % 12 == 0 ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                spark->id = 4;
                spark->workA = rec->workA - ( 8 - mainIface->rand() % 16 );
                spark->y = rec->y - ( 8 - mainIface->rand() % 16 );
                spark->workB = 0;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 1;
                spark->anim->resId = 400;
                spark->anim->entry = ( mainIface->rand() & 1 ) + 43;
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

Step handler: y down by one per frame; the animation's offsets are (workA, y) less layer
record 0's scrollX / scrollY and the half screen (160, 120); the record goes off after 40 frames
================
*/
void Map_StepSpark( progRec_t *rec )
{
    rec->y--;
    rec->anim->pos.vx = rec->workA - mainIface->layers[0]->scrollX - 160;
    rec->anim->pos.vy = rec->y - mainIface->layers[0]->scrollY - 120;
    if ( ++rec->workB >= 40 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartActorGlide, Map_StepActorGlide },
    { Map_StartActorAnim, Map_StepActorAnim },
    { Map_StartSparkSource, Map_StepSparkSource },
    { NULL, Map_StepSpark },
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

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F040);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F088);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F08C);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F20C);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F210);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_8014F2B8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506A0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506A4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506A8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506AC);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506D0);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506D4);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506D8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506E8);

INCLUDE_RODATA("asm/cdstg088/nonmatchings/map_088", D_801506EC);
