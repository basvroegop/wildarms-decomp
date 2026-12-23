// map_124_volcannon_trap.c -- the program of map 124, Volcannon Trap; BIN\CDSTG.BIN entry 124.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xBBC8 of the program, formerly BBC8.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg124/map_124_volcannon_trap.h"

/*
================
Map_PlaceInwardSpark

Starts the record's animation (resource 403, entry 18) at radius 64..127 and a random angle, with
the given speed in workC. The radius goes in workA (its fraction workF, cleared), the angle in
workB
================
*/
void Map_PlaceInwardSpark( progRec_t *rec, s32 speed )
{
    rec->workA = ( mainIface->rand() & 0x3F ) + 64;
    rec->workF = 0;
    rec->workC = speed;
    rec->workB = mainIface->rand() % 4096;
    rec->anim->flags = 0x1000;
    rec->anim->depth = 1;
    rec->anim->resId = 403;
    rec->anim->entry = 18;
    rec->anim->pos.vz = 0;
}

/*
================
Map_StartInwardSpark

Start handler: takes the first free record for handler n, with its own animation record, and
starts it (Map_PlaceInwardSpark, speed 16)
================
*/
void Map_StartInwardSpark( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            Map_PlaceInwardSpark( rec, 16 );
            return;
        }
    }
}

/*
================
Map_StepInwardSpark

Step handler of Map_StartInwardSpark's record: the animation falls in towards the point 64 above
the screen's centre, faster each frame (workC, up to 64), and starts again once within 8 (or the
record ends, when id is negative). The radius is workA (its fraction workF), the angle workB
================
*/
void Map_StepInwardSpark( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->pos.vx = mainIface->rcos( rec->workB ) * rec->workA / 4096;
    rec->anim->pos.vy = mainIface->rsin( rec->workB ) * rec->workA / 4096 - 64;
    if ( rec->workC < 64 ) {
        rec->workC++;
    }
    rec->workF += rec->workC;
    rec->workA -= rec->workF >> 4;
    rec->workF &= 0xF;
    if ( rec->workA < 9 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        Map_PlaceInwardSpark( rec, 64 );
    }
}

/*
================
Map_PlaceOutwardSpark

Starts the record's animation (resource 403, entry 18) at radius 0..31 and a random angle, with
the given speed plus 0..31 in workC. The radius goes in workA (its fraction workF, cleared), the
angle in workB
================
*/
void Map_PlaceOutwardSpark( progRec_t *rec, s32 speed )
{
    rec->workA = mainIface->rand() & 0x1F;
    rec->workF = 0;
    rec->workC = speed + ( mainIface->rand() & 0x1F );
    rec->workB = mainIface->rand() % 4096;
    rec->anim->flags = 0x1000;
    rec->anim->depth = 1;
    rec->anim->resId = 403;
    rec->anim->entry = 18;
    rec->anim->pos.vz = 0;
}

/*
================
Map_StartOutwardSpark

Start handler: takes the first free record for handler n, with its own animation record, and
starts it (Map_PlaceOutwardSpark, speed 16)
================
*/
void Map_StartOutwardSpark( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            Map_PlaceOutwardSpark( rec, 16 );
            return;
        }
    }
}

/*
================
Map_StepOutwardSpark

Step handler of Map_StartOutwardSpark's record: the animation flies out from the point 72 above
the screen's centre, faster each frame (workC, up to 64), and starts again once at radius 192 (or
the record ends, when id is negative). The radius is workA (its fraction workF), the angle workB
================
*/
void Map_StepOutwardSpark( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->anim->pos.vx = mainIface->rcos( rec->workB ) * rec->workA / 4096;
    rec->anim->pos.vy = mainIface->rsin( rec->workB ) * rec->workA / 4096 - 72;
    if ( rec->workC < 64 ) {
        rec->workC++;
    }
    rec->workF += rec->workC;
    rec->workA += rec->workF >> 4;
    rec->workF &= 0xF;
    if ( rec->workA >= 192 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        Map_PlaceOutwardSpark( rec, 64 );
    }
}

/*
================
Map_StartFallers

Start handler: starts up to 8 free records with handler n, each with its own animation record
(resource 400, entry 25) at a random point above the top of the screen and a random fall speed of
32..63 in workD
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
        if ( count >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workG = 0;
            count++;
            rec->workD = ( mainIface->rand() & 0x1F ) + 32;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 25;
            rec->anim->pos.vx = mainIface->rand() % 320 - 160;
            rec->anim->pos.vy = -120 - ( mainIface->rand() & 0x7F );
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepFallers

Step handler: lets the record's animation fall by workD (in 16ths) against the player's step, and
starts it again at a random point above the top once it is past the bottom (or ends the record,
when id is negative). The part of the way not yet moved is kept in workG, in 16ths
================
*/
void Map_StepFallers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workG -= mainIface->gameState->player->stepZ;
    rec->workG += rec->workD;
    rec->anim->pos.vy += rec->workG >> 4;
    rec->workG &= 0xF;
    if ( rec->anim->pos.vy > 120 ) {
        if ( rec->id < 0 ) {
            rec->id = 0;
            return;
        }
        rec->anim->pos.vx = mainIface->rand() % 320 - 160;
        rec->anim->pos.vy = -136;
    }
}

/*
================
Map_StartScreenRisers

Start handler: starts up to 8 free records with handler n: the slot in workB and workG, the
count in workA, a random direction (0 or 1) in workE and a delay of 1, 5, 9, ... in workH
================
*/
void Map_StartScreenRisers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workD = 0;
            rec->workH = count * 4 + 1;
            rec->workB = i;
            rec->workG = i;
            rec->workE = mainIface->rand() & 1;
            rec->anim = NULL;
            rec->workA = count;
            count++;
        }
    }
}

/*
================
Map_StepScreenRisers

Step handler of Map_StartScreenRisers' records: after the delay workH, takes animation record
workG (resource 602, entry 3) at a random place on the screen, with a random speed in workC; then
drifts it up and sideways (by workE), and waits again (workH 1, no animation) once the animation
has played its entry to the end. The sideways way gone is workF, in 1/32; workD is cleared but not
used
================
*/
void Map_StepScreenRisers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            rec->anim = &mapRecAnims[rec->workG];
            rec->anim->flags = 0x1000;
            rec->anim->resId = 602;
            rec->anim->entry = 3;
            rec->anim->pos.vx = mainIface->rand() % 320 - 160;
            rec->anim->pos.vy = mainIface->rand() % 240 - 120;
            rec->anim->pos.vz = 0;
            rec->anim->depth = 1;
            rec->workC = mainIface->rand() & 0x1F;
            rec->workF = 0;
        }
    } else {
        rec->workF += rec->workC;
        if ( rec->workE != 0 ) {
            rec->anim->pos.vx += rec->workF >> 5;
        } else {
            rec->anim->pos.vx -= rec->workF >> 5;
        }
        rec->workF &= 0x1F;
        rec->anim->pos.vy--;
        anim = rec->anim;
        entry = &anim->entries[anim->entry];
        if ( anim->hold == 1 && anim->frame + 1 == entry->count ) {
            rec->workD = 0;
            rec->workH = 1;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StartPlaceRisers

Start handler: starts up to 4 free records with handler n: workE from the script variable
scriptBlock.mapVars[6], the slot in workG and a delay of 1, 17, 33, 49 in workH
================
*/
void Map_StartPlaceRisers( s32 n )
{
    progRec_t *rec;
    s32 count;
    s32 i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 4 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workE = mainIface->script->mapVars[6];
            rec->workH = count * 16 + 1;
            count++;
            rec->workD = 0;
            rec->workG = i;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepPlaceRisers

Step handler of Map_StartPlaceRisers' records: after the delay workH, takes animation record workG
(resource 400, entry 23) near the place placeScreenXs / placeScreenYs of index workE, with a
random speed in workC; then drifts it up and away from the place sideways. Once the animation is
stopped or has played its entry to the end it waits again (workH 1, no animation), or ends the
record after 300 frames (workD). The sideways way gone is workF, in 1/32
================
*/
void Map_StepPlaceRisers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 place;

    place = rec->workE;
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            rec->anim = &mapRecAnims[rec->workG];
            rec->anim->flags = 0x1000;
            rec->anim->resId = 400;
            rec->anim->entry = 23;
            rec->anim->pos.vx = placeScreenXs[place] + ( mainIface->rand() & 0xF ) - 7;
            rec->anim->pos.vy = placeScreenYs[place] - ( mainIface->rand() & 0xF );
            rec->anim->pos.vz = 0;
            rec->anim->depth = 1;
            rec->workC = mainIface->rand() & 0xF;
            rec->workF = 0;
        }
    } else {
        rec->workF += rec->workC;
        if ( rec->anim->pos.vx >= placeScreenXs[place] ) {
            rec->anim->pos.vx += rec->workF >> 5;
        } else {
            rec->anim->pos.vx -= rec->workF >> 5;
        }
        rec->workF &= 0x1F;
        rec->anim->pos.vy--;
        anim = rec->anim;
        entry = &anim->entries[anim->entry];
        rec->workD++;
        if ( anim->hold == 0x8000
             || ( rec->anim->hold == 1 && anim->frame + 1 == entry->count ) ) {
            if ( rec->workD >= 300 ) {
                rec->id = 0;
            } else {
                rec->workH = 1;
                rec->anim = NULL;
            }
        }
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

Plays system sound 9 every 30 frames, until the effect is turned off (id < 0)
================
*/
void Map_StepRepeatSound( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->workB == ( ( rec->workB / 30 ) * 0x1E ) ) {
        mainIface->requests = MAPREQ_SOUND | 0x9;
    }
    rec->workB += 1;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[6] = {
    { Map_StartInwardSpark, Map_StepInwardSpark },
    { Map_StartOutwardSpark, Map_StepOutwardSpark },
    { Map_StartFallers, Map_StepFallers },
    { Map_StartScreenRisers, Map_StepScreenRisers },
    { Map_StartPlaceRisers, Map_StepPlaceRisers },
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

/*
================
Map_MoveActorsDown

For a script: moves every actor of kind script variable 18 down by 64 (z)
================
*/
void Map_MoveActorsDown( void )
{
    fldActor_t *actor;
    s32 i;

    actor = mainIface->actors;
    for ( i = 0; i < mainIface->actorCount; i++, actor++ ) {
        if ( actor->def->kind == mainIface->script->vars[18].n ) {
            mainIface->actors[i].body.z += 64;
        }
    }
}

/*
================
Map_SetHurtSound

For a script: a hurting floor sounds with the map's sound 14
================
*/
void Map_SetHurtSound( void )
{
    mainIface->requests = MAPREQ_HURT_SOUND | SND_MAP | 0xE;
}

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F040);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F088);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F08C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F450);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F454);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F588);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014F58C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014FC28);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014FC2C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8014FCE8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801526F0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801526F4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801526F8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801526FC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_80152778);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8015277C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801527CC);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8015281C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8015282C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8015283C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_8015284C);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801528B8);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801528D4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801528F0);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_801528F4);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_80152910);

INCLUDE_RODATA("asm/cdstg124/nonmatchings/map_124_volcannon_trap", D_80152914);
