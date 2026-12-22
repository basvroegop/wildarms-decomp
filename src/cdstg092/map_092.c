// map_092.c -- the program of map 92 (nameless: an event after Arctica Castle); BIN\CDSTG.BIN entry
// 92. Boundaries and evidence: reports/overlays.md.
// Text at offset 0x3D48 of the program, formerly 3D48.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg092/map_092.h"

/*
================
Map_StartFallers

Start handler: starts up to 10 free records with handler n, each with a random speed of 16..47 in
workD, a random height of 120..247 (in 16ths, y) and its own animation record (resource 400,
entry script variable 0) at a random x and that height (as cdstg048's Map_StartFallers)
================
*/
void Map_StartFallers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 10 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workD = mainIface->rand() % 32 + 16;
            rec->y = ( ( mainIface->rand() & 0x7F ) + 120 ) * 16;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = mainIface->script->vars[0].n;
            rec->anim->pos.vx = mainIface->rand() % 240 - 120;
            rec->anim->pos.vy = rec->y / 16;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepFallers

Step handler of Map_StartFallers' records: unless the debug view, a battle, a screen or the menu
is on, the animation falls by workD a frame (in 16ths); once it is past the bottom it starts
again at the top (y 104) at a random x, or the record ends if it is turned off
================
*/
void Map_StepFallers( progRec_t *rec )
{
    fldAnim_t *anim;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->y -= rec->workD;
    rec->anim->pos.vy = rec->y / 16;
    anim = rec->anim;
    if ( anim->pos.vy < -120 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        anim->frame = -1;
        rec->anim->hold = 0;
        rec->anim->pos.vx = mainIface->rand() % 240 - 120;
        rec->y = 0x680;
        rec->anim->pos.vy = 104;
    }
}

/*
================
Map_StartRisingTower

A tower of ten parts that rises out of the ground ("Ka Dingel"). Start handler: starts up to 10
free records with handler n, at height 0x780 (in 16ths), the first at once and each next one 128
frames after the one before (+32; delay workB), with its own animation record (resource 400,
entry 15 for the first, 16 for the others) at x 0
================
*/
void Map_StartRisingTower( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 10 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->y = 0x780;
            if ( count != 0 ) {
                rec->workB = count * 128 + 32;
            } else {
                rec->workB = 0;
            }
            rec->workA = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1002;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = count == 0 ? 15 : 16;
            rec->anim->pos.vx = 0;
            rec->anim->pos.vy = rec->y / 16;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepRisingTower

Step handler of Map_StartRisingTower's records: unless the debug view, a battle, a screen or the
menu is on, after the delay workB the animation rises 1 a frame (16ths in y), wobbling -2, 0,
2, 0 in x by the frame count workA; the record ends below -280, or when it is turned off
================
*/
void Map_StepRisingTower( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    rec->workA++;
    if ( rec->workB != 0 ) {
        rec->workB--;
        return;
    }
    rec->y -= 16;
    rec->anim->pos.vy = rec->y / 16;
    switch ( rec->workA % 4 ) {
    case 0:
        rec->anim->pos.vx = -2;
        break;
    case 1:
    case 3:
        rec->anim->pos.vx = 0;
        break;
    case 2:
        rec->anim->pos.vx = 2;
        break;
    }
    if ( rec->anim->pos.vy < -280 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartRisers

Start handler: starts up to 5 free records with handler n, each with a random rise speed of 32..63
in workD and a random depth below the screen (y, in 16ths), and its own animation record
(resource 400, entry 3..6 at random) at a random x and that depth
================
*/
void Map_StartRisers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 5 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workD = mainIface->rand() % 32 + 32;
            rec->y = ( -120 - ( mainIface->rand() & 0x7F ) ) * 16;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 0;
            rec->anim->resId = 400;
            rec->anim->entry = mainIface->rand() % 4 + 3;
            rec->anim->pos.vx = mainIface->rand() % 240 - 120;
            rec->anim->pos.vy = rec->y / 16;
            count++;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepRisers

Step handler of Map_StartRisers' records: unless the debug view, a battle, a screen or the menu is
on, the animation rises by workD a frame (in 16ths); once it is past the top it starts again at
the bottom (y -168) with a random entry and x, or the record ends if it is turned off
================
*/
void Map_StepRisers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->y += rec->workD;
    rec->anim->pos.vy = rec->y / 16;
    if ( rec->anim->pos.vy > 120 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->entry = mainIface->rand() % 4 + 3;
        rec->anim->flags = 0x1000;
        rec->anim->pos.vx = mainIface->rand() % 240 - 120;
        rec->y = -0xA80;
        rec->anim->pos.vy = -168;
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
Map_StartSplashingActor

Start handler: takes the first free record for handler n, without an animation and with script
variable 0 in workB, at the place of the actor of that kind (in 16ths), with a step in the
direction of script variable 1 and of the speed in variable 2 (workC its sine, workD its cosine
part; as cdstg077's Map_StartActorGlide)
================
*/
void Map_StartSplashingActor( s32 n )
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
            rec->workB = mainIface->script->vars[0].n;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x << 4;
            rec->y = mainIface->actors[actor].body.z << 4;
            dir = mainIface->script->vars[1].n;
            // RULE-EXCEPTION: R30, retail keeps the speed in the register of the actor index
            // (dead here), the program's generic local, as cdstg077's Map_StartActorGlide
            actor = mainIface->script->vars[2].n;
            rec->workC = actor * mainIface->rsin( dir ) / 4096;
            rec->workD = actor * mainIface->rcos( dir ) / 4096;
            return;
        }
    }
}

/*
================
Map_StepSplashingActor

Step handler of Map_StartSplashingActor's record: unless a battle or a screen is on, puts the
actor of the kind in workB at the record's place and moves the place by its step; once it is past
0x1400 in z, starts a splash (handler 5, its own animation record: resource 400, entry 9 or 10) at
the place on the screen (and requests the map's sound 4 while script variable 9 is 0), and the
place goes back to 0x700. A record with a negative id ends. The place is workA / y, in 16ths
================
*/
void Map_StepSplashingActor( progRec_t *rec )
{
    fldLayer_t      *layer;
    progRec_t   *spark;
    s32             actor;
    s32             i;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    actor = Map_FindActor( rec->workB );
    mainIface->actors[actor].body.x = rec->workA / 16;
    mainIface->actors[actor].body.z = rec->y / 16;
    rec->workA += rec->workC;
    rec->y += rec->workD;
    if ( rec->y > 0x1400 ) {
        spark = mapRecs;
        for ( i = 0; i < 32; i++, spark++ ) {
            if ( spark->id == 0 ) {
                if ( mainIface->script->vars[9].n == 0 ) {
                    mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
                }
                // R36: looks the actor up again and drops the result, as retail
                Map_FindActor( mainIface->script->vars[0].n );
                spark->workB = 0;
                spark->id = 5;
                spark->anim = &mapRecAnims[i];
                spark->anim->flags = 0x1000;
                spark->anim->depth = 3;
                spark->anim->resId = 400;
                spark->anim->entry = ( mainIface->rand() & 1 ) + 9;
                spark->anim->pos.vx = rec->workA / 16 - layer->scrollX - 160;
                spark->anim->pos.vy = rec->y / 16 - layer->scrollY - 104;
                spark->anim->pos.vz = 0;
                break;
            }
        }
        rec->y = 0x700;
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
Map_StepSplash

The splash of Map_StepSplashingActor's actor. Step handler: unless the debug view, a battle, a
screen or the menu is on, the animation moves against the player's step, and the record ends after
31 frames (workB)
================
*/
void Map_StepSplash( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->pos.vx -= mainIface->gameState->player->stepX;
    rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
    if ( ++rec->workB >= 31 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartFallers, Map_StepFallers },
    { Map_StartRisingTower, Map_StepRisingTower },
    { Map_StartRisers, Map_StepRisers },
    { Map_StartSplashingActor, Map_StepSplashingActor },
    { NULL, Map_StepSplash },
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

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F040);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F088);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F08C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0E0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0E4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F0E8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F20C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F210);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F30C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F310);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8014F32C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_8015049C);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504A0);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504A4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504A8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504D4);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504D8);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504DC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504EC);

INCLUDE_RODATA("asm/cdstg092/nonmatchings/map_092", D_801504F0);
