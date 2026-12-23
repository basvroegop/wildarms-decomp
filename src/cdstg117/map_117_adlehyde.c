// map_117_adlehyde.c -- the program of map 117, Adlehyde; BIN\CDSTG.BIN entry 117. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xC72C of the program, formerly C72C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg117/map_117_adlehyde.h"

/*
================
Map_StartPlaceFall

Start handler, by n, for the first record it applies to: 1 takes a free record (placeIndex in
workE, eight times it in workH); 2 gives a record of handler 1 whose workE is the script
variable scriptBlock.mapVars[6] its animation record at the place of that index; 3 restarts the
animation of such a record of handler 2 at the place placeScreenXs / placeScreenYs hold
================
*/
void Map_StartPlaceFall( s32 n )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        switch ( n ) {
        case 1:
            if ( rec->id == 0 ) {
                rec->id = n;
                rec->workD = 240;
                rec->workH = placeIndex * 8;
                rec->workE = placeIndex;
                rec->anim = NULL;
                i = 32;
            }
            break;
        case 2:
            if ( rec->id != 0 && rec->id == 1
                 && rec->workE == mainIface->script->mapVars[6] ) {
                rec->id = n;
                rec->workD = 240;
                rec->workG = placeYs[rec->workE];
                rec->anim = &mapRecAnims[i];
                rec->anim->flags = 0x1000;
                rec->anim->depth = placeDepths[rec->workE];
                rec->anim->resId = 400;
                rec->anim->entry = 32;
                rec->anim->pos.vx = placeXs[rec->workE] - 160;
                rec->anim->pos.vy = placeYs[rec->workE] - 120;
                rec->anim->pos.vz = 0;
                i = 32;
            }
            break;
        case 3:
            if ( rec->id != 0 && rec->id == 2
                 && rec->workE == mainIface->script->mapVars[6] ) {
                rec->id = n;
                rec->anim->flags = 0x1000;
                rec->anim->resId = 400;
                rec->anim->entry = 33;
                rec->anim->depth = 0;
                rec->anim->pos.vx = placeScreenXs[rec->workE];
                rec->anim->pos.vy = placeScreenYs[rec->workE];
                i = 32;
            }
            break;
        }
    }
}

/*
================
Map_StepPlaceFall

Step handler of Map_StartPlaceFall's records: ends a record with id < 0. Handler 2: after the
delay workH, lets the animation fall by 8 a frame from 240 above its place; once it is 32 or less
above it, keeps its place in placeScreenXs / placeScreenYs for the place index, sets the index's
word of scriptBlock.mapVars30 and requests the map's sound 4. Handler 3 places the animation there.
The height above the place is workD, the place's y workG
================
*/
void Map_StepPlaceFall( progRec_t *rec )
{
    s32 idx;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    idx = rec->workE;
    switch ( rec->id ) {
    case 2:
        if ( rec->workH != 0 ) {
            rec->workH--;
        } else {
            rec->workD -= 8;
        }
        rec->anim->pos.vy = rec->workG - rec->workD - 120;
        if ( rec->workD <= 32 ) {
            placeScreenXs[idx] = rec->anim->pos.vx;
            placeScreenYs[idx] = rec->workG - 124;
            mainIface->script->mapVars30[idx] = 1;
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
        }
        break;
    case 3:
        rec->anim->pos.vx = placeScreenXs[idx];
        rec->anim->pos.vy = placeScreenYs[idx];
        break;
    }
}

/*
================
Map_StartPlaceRisers

Start handler: starts up to 4 free records with handler n: the frame count cleared, workE from
the script variable scriptBlock.mapVars[6], the slot in workG and a delay in workH (1 for the first,
1..32 at random for the others)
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
            rec->workD = 0;
            if ( count != 0 ) {
                rec->workH = ( mainIface->rand() & 0x1F ) + 1;
            } else {
                rec->workH = 1;
            }
            count++;
            rec->workG = i;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepPlaceRisers

Step handler of Map_StartPlaceRisers' records: ends a record with id < 0. After the delay workH,
takes animation record workG (resource 602, entry 3) within 15 of the place placeScreenXs /
placeScreenYs of index workE, facing up when below it, with a random speed in workC; then drifts
it up and away from the place sideways, and waits again (workH 1, no animation) once the animation
has played its entry to the end. The sideways way gone is workF, in 1/32; workD is cleared but not
used
================
*/
void Map_StepPlaceRisers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 place;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    place = rec->workE;
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            rec->anim = &mapRecAnims[rec->workG];
            rec->anim->flags = 0x1000;
            rec->anim->resId = 602;
            rec->anim->entry = 3;
            rec->anim->pos.vx = placeScreenXs[place] + ( mainIface->rand() & 0x1F ) - 15;
            rec->anim->pos.vy = placeScreenYs[place] + ( mainIface->rand() & 0x1F ) - 15;
            rec->anim->pos.vz = 0;
            rec->anim->depth = rec->anim->pos.vy >= placeScreenYs[place];
            rec->workC = mainIface->rand() & 0x1F;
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
        if ( anim->hold == 1 && anim->frame + 1 == entry->count ) {
            rec->workD = 0;
            rec->workH = 1;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StartScreenRisers

Start handler: starts up to 8 free records with handler n: workC cleared, a delay in workH (1
for the first, 1..32 at random for the others), the slot in workB and workG, and a random
direction (0 or 1) in workE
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
            if ( count != 0 ) {
                rec->workH = ( mainIface->rand() & 0x1F ) + 1;
            } else {
                rec->workH = 1;
            }
            rec->workB = i;
            rec->workG = i;
            count++;
            rec->workE = mainIface->rand() & 1;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepScreenRisers

Step handler of Map_StartScreenRisers' records: ends a record with id < 0. After the delay workH,
takes animation record workG (resource 602, entry 3) at a random place on the screen, with a
random speed in workC, and requests the map's sound 4; then drifts it up and sideways (by workE),
and waits again (workH 1, no animation) once the animation has played its entry to the end. The
sideways way gone is workF, in 1/32; workD is cleared but not used
================
*/
void Map_StepScreenRisers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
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
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x4;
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
Map_StartGroupRisers

Start handler: picks a random place (x -160..159, y -120..119) for the place index of
scriptBlock.mapVars30[9], and takes up to three free records for handler n there, their delays 1,
17 and 33 (the later two up to 7 frames more), each with its slot, a random direction and its
number among the three
================
*/
void Map_StartGroupRisers( s32 n )
{
    progRec_t   *rec;
    s32             place;
    s32             count;
    s32             i;

    place = mainIface->script->mapVars30[9];
    groupXs[place] = mainIface->rand() % 320 - 160;
    groupYs[place] = mainIface->rand() % 240 - 120;
    count = 0;
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 3 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workH = count * 16 + 1;
            if ( rec->workH != 1 ) {
                rec->workH += mainIface->rand() & 7;
            }
            rec->workB = i;
            rec->workG = i;
            rec->workE = mainIface->rand() & 1;
            rec->workA = count++;
            rec->y = place;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepGroupRisers

Step handler of Map_StartGroupRisers' records: the first record of a place (workA 0) moves the
place groupXs / groupYs of index y against the player's step, and wraps it round the screen to a
random point on the far edge. After the delay workH, takes animation record workG (resource 602,
entry 3) at the place, with a random speed in workC; then drifts it up and sideways (by workE)
against the player's step, within the screen, and waits again (workH 1, no animation) once the
animation has played its entry to the end. The sideways way gone is workF, in 1/32; the slot in
workB is not read
================
*/
void Map_StepGroupRisers( progRec_t *rec )
{
    fldAnim_t *anim;
    fldAnimEntry_t *entry;
    s32 place;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    place = rec->y;
    if ( rec->workA == 0 ) {
        groupXs[place] -= mainIface->gameState->player->stepX;
        groupYs[place] -= mainIface->gameState->player->stepZ;
        if ( groupXs[place] < -192 ) {
            groupXs[place] = 192;
            groupYs[place] = mainIface->rand() % 240 - 120;
        }
        if ( groupXs[place] > 192 ) {
            groupXs[place] = -192;
            groupYs[place] = mainIface->rand() % 240 - 120;
        }
        if ( groupYs[place] < -152 ) {
            groupYs[place] = 152;
            groupXs[place] = mainIface->rand() % 320 - 160;
        }
        if ( groupYs[place] > 152 ) {
            groupYs[place] = -152;
            groupXs[place] = mainIface->rand() % 320 - 160;
        }
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            rec->anim = &mapRecAnims[rec->workG];
            rec->anim->flags = 0x1000;
            rec->anim->resId = 602;
            rec->anim->entry = 3;
            rec->anim->pos.vx = groupXs[place];
            rec->anim->pos.vy = groupYs[place];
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
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        if ( rec->anim->pos.vx < -192 ) {
            rec->anim->pos.vx = -192;
        }
        if ( rec->anim->pos.vx > 192 ) {
            rec->anim->pos.vx = 192;
        }
        if ( rec->anim->pos.vy < -152 ) {
            rec->anim->pos.vy = -152;
        }
        if ( rec->anim->pos.vy > 152 ) {
            rec->anim->pos.vy = 152;
        }
        anim = rec->anim;
        entry = &anim->entries[anim->entry];
        if ( anim->hold == 1 && anim->frame + 1 == entry->count ) {
            rec->workH = 1;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StartActorRisers

Start handler: starts up to 8 free records with handler n at the last actor whose definition has
kind 0xAB (y): the slot in workB and workG, the count in workA, a random direction (0 or 1)
in workE and a delay in workH of 1, 7, 13, ... plus 0..7 at random after the first
================
*/
void Map_StartActorRisers( s32 n )
{
    progRec_t *rec;
    s32 actor;
    s32 count;
    s32 i;

    actor = 0;
    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0xAB ) {
            actor = i;
        }
    }
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workH = count * 6 + 1;
            if ( rec->workH != 1 ) {
                rec->workH += mainIface->rand() & 7;
            }
            rec->workB = i;
            rec->workG = i;
            rec->workE = mainIface->rand() & 1;
            rec->workA = count;
            count++;
            rec->y = actor;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepActorRisers

Step handler of Map_StartActorRisers' records: after the delay workH, takes animation record workG
(resource 602) at the actor of index y, 32 above it, with a random speed in workC; then drifts it
up and sideways (by workE) against the player's step, and waits again (workH 1, no animation) once
the animation has played its entry to the end. The sideways way gone is workF, in 1/64 to the
right and 1/32 to the left
================
*/
void Map_StepActorRisers( progRec_t *rec )
{
    fldActor_t *actor;
    fldAnim_t *anim;
    fldAnimEntry_t *entry;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            actor = &mainIface->actors[rec->y];
            rec->anim = &mapRecAnims[rec->workG];
            rec->anim->flags = 0x1000;
            rec->anim->resId = 602;
            rec->anim->entry = 1;
            rec->anim->pos.vx = actor->anim.pos.vx;
            rec->anim->pos.vy = actor->anim.pos.vy - 32;
            rec->anim->pos.vz = 0;
            rec->anim->depth = 1;
            rec->workC = mainIface->rand() & 0x1F;
            rec->workF = 0;
        }
    } else {
        rec->workF += rec->workC;
        if ( rec->workE != 0 ) {
            rec->anim->pos.vx += rec->workF >> 6;
        } else {
            rec->anim->pos.vx -= rec->workF >> 5;
        }
        rec->workF &= 0x3F;
        rec->anim->pos.vy--;
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        anim = rec->anim;
        entry = &anim->entries[anim->entry];
        if ( anim->hold == 1 && anim->frame + 1 == entry->count ) {
            rec->workH = 1;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StartDrifters

Starts up to 8 free records of the map's 32 with id: random workC and workD (rsin( 0x600 ) times
1..4, / 1024, times 16), the slot in workE and a random delay of 1..64 frames in workH
================
*/
void Map_StartDrifters( s32 id )
{
    progRec_t *rec;
    s32 n;
    s32 i;

    rec = mapRecs;
    n = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( n >= 8 ) {
            return;
        }
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->workC = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workD = ( mainIface->rsin( 0x600 ) << 2 )
                          * ( mainIface->rand() % 4 + 1 ) / 4096 * 16;
            rec->workE = i;
            n++;
            rec->workH = ( mainIface->rand() & 0x3F ) + 1;
            rec->workF = 0;
            rec->workG = 0;
            rec->anim = NULL;
        }
    }
}

/*
================
Map_StepDrifters

A drifting particle: after its delay workH it takes animation record workE at a random place; then
it moves by workC / workD (in 1/64) against the player's step, and starts again at the top (or the
record ends, when id is negative) once it leaves the screen. The part of the way not yet moved is
kept in workF / workG
================
*/
void Map_StepDrifters( progRec_t *rec )
{
    fldAnim_t *anim;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workH != 0 ) {
        if ( --rec->workH == 0 ) {
            anim = &mapRecAnims[rec->workE];
            rec->anim = anim;
            anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 29;
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = ( mainIface->rand() & 0x7F ) + 120;
            rec->anim->pos.vz = 0;
        }
    } else {
        rec->workF += rec->workC;
        rec->workG += rec->workD;
        rec->anim->pos.vx += rec->workF >> 6;
        rec->anim->pos.vy -= rec->workG >> 6;
        rec->anim->pos.vx -= mainIface->gameState->player->stepX;
        rec->anim->pos.vy -= mainIface->gameState->player->stepZ;
        rec->workF &= 0x3F;
        rec->workG &= 0x3F;
        if ( rec->anim->pos.vy < -120 || rec->anim->pos.vx > 160 ) {
            if ( rec->id < 0 ) {
                rec->id = 0;
                return;
            }
            rec->anim->pos.vx = mainIface->rand() % 320 - 320;
            rec->anim->pos.vy = 104;
        }
    }
}

/*
================
Map_StartTintFlicker

Start handler: takes the first free record for handler n, at brightness 128 (workC) going down
(workD -1, workE 1) without an animation, and starts the map's tint (mapTint): the first
component to 240 for handler 9, else 160, the other two to grey 128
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
            mainIface->tint->r = mainIface->tint->rTo = n == 9 ? 240 : 160;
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

Step handler of Map_StartTintFlicker's record: moves the brightness workC by workE and, once it
leaves 88..128 (104..128 for handler 9), turns back at a random speed of workD or twice it; the
map's tint (mapTint) gets it as all its components
================
*/
void Map_StepTintFlicker( progRec_t *rec )
{
    mapTint_t *fade;

    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workC += rec->workE;
    if ( rec->id == 9 ) {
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
Map_StartScreenShade

Start handler: takes the first free record for handler n, with workB cleared, and sets up both
buffers' semi-transparent screen quad and its draw mode
================
*/
void Map_StartScreenShade( s32 n )
{
    progRec_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &screenShades[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &screenShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepScreenShade

Step handler: draws the screen quad over the whole screen, fading in by the record's workB (15 a
frame, in 16ths, up to 0x780): first the top-right corner up to grey 60, then the other three
corners after it, into entry 1 of the second ordering table
================
*/
void Map_StepScreenShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    c = rec->workB / 16;
    poly = &screenShades[buf];
    if ( c < 60 ) {
        setRGB0( poly, 0, 0, 0 );
        setRGB1( poly, c, c, c );
        setRGB2( poly, 0, 0, 0 );
        setRGB3( poly, 0, 0, 0 );
    } else {
        c -= 60;
        setRGB0( poly, c, c, c );
        setRGB1( poly, 60, 60, 60 );
        setRGB2( poly, c, c, c );
        setRGB3( poly, c, c, c );
    }
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &screenShadeModes[buf] );
    if ( rec->workB < 0x780 ) {
        rec->workB += 15;
    }
}

/*
================
Map_StartAmbientSound

Puts id into the first free record of the map's 32 (id 0), without an animation and with workC
cleared
================
*/
void Map_StartAmbientSound( s32 id )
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
Map_StepAmbientSound

Plays the looping sound 9 of the map now and then: one chance in 256 a frame starts it, for 128 to
255 frames (the length workE against the count workD, workC while it plays), then it is stopped
(0x20000). It also stops while the debug view, a battle, a screen or the menu is on, and when the
effect is turned off (id < 0)
================
*/
void Map_StepAmbientSound( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        if ( rec->workC != 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x9;
            rec->workC = 0;
        }
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        if ( rec->workC != 0 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x9;
            rec->workC = 0;
        }
        return;
    }
    if ( rec->workC != 0 ) {
        if ( ++rec->workD > rec->workE + 128 ) {
            mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x9;
            rec->workC = 0;
        }
    } else if ( ( mainIface->rand() & 0xFF ) == 0 ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x9;
        rec->workC = 1;
        rec->workD = 0;
        rec->workE = mainIface->rand() & 0x7F;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[12] = {
    { Map_StartPlaceFall, Map_StepPlaceFall },
    { Map_StartPlaceFall, Map_StepPlaceFall },
    { Map_StartPlaceFall, Map_StepPlaceFall },
    { Map_StartPlaceRisers, Map_StepPlaceRisers },
    { Map_StartScreenRisers, Map_StepScreenRisers },
    { Map_StartGroupRisers, Map_StepGroupRisers },
    { Map_StartActorRisers, Map_StepActorRisers },
    { Map_StartDrifters, Map_StepDrifters },
    { Map_StartTintFlicker, Map_StepTintFlicker },
    { Map_StartTintFlicker, Map_StepTintFlicker },
    { Map_StartScreenShade, Map_StepScreenShade },
    { Map_StartAmbientSound, Map_StepAmbientSound },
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
Map_PlaceCecilia

For a script: puts Cecilia (character 2) at a place on map 6, facing down
================
*/
void Map_PlaceCecilia( void )
{
    mainIface->gameState->charMaps[2] = 6;
    mainIface->gameState->places[2].body.x = 0xC8;
    mainIface->gameState->places[2].body.z = 0x980;
    mainIface->gameState->places[2].body.dir = 0xC;
}

/*
================
Map_FaceActorsDown

Every actor of kind 0x8B: body.facing to 12
================
*/
void Map_FaceActorsDown( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x8B ) {
            mainIface->actors[i].body.facing = 12;
        }
    }
}

/*
================
Map_ResetActorsFacing8B

Every actor of kind 0x8B: body.facing to -1
================
*/
void Map_ResetActorsFacing8B( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x8B ) {
            mainIface->actors[i].body.facing = -1;
        }
    }
}

/*
================
Map_ResetActorsFacing

Every actor of kind 0x89, 0x8A, 0x3E: body.facing to -1
================
*/
void Map_ResetActorsFacing( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind == 0x89 || kind == 0x8A || kind == 0x3E ) {
            mainIface->actors[i].body.facing = -1;
        }
    }
}

/*
================
Map_SetWideTouchA6

For a script: actors of kind 0xA6..0xAA no longer stop the leader and start their scripts on
touch, from any side (flags 0x10009), in an extent half as large again
================
*/
void Map_SetWideTouchA6( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind >= 0xA6 && kind <= 0xAA ) {
            mainIface->actors[i].flags |= ACTF_PASSABLE | ACTF_ANY_SIDE | ACTF_ON_TOUCH;
            mainIface->actors[i].body.width = mainIface->actors[i].body.width * 3 / 2;
            mainIface->actors[i].body.depth = mainIface->actors[i].body.depth * 3 / 2;
        }
    }
}

/*
================
Map_SetWideTouchAB

For a script: actors of kind 0xAB..0xAF and 0xBF..0xC8 no longer stop the leader and start their
scripts on touch, from any side (flags 0x10009), in an extent half as large again
================
*/
void Map_SetWideTouchAB( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( ( kind >= 0xAB && kind <= 0xAF ) || ( kind >= 0xBF && kind <= 0xC8 ) ) {
            mainIface->actors[i].flags |= ACTF_PASSABLE | ACTF_ANY_SIDE | ACTF_ON_TOUCH;
            mainIface->actors[i].body.width = mainIface->actors[i].body.width * 3 / 2;
            mainIface->actors[i].body.depth = mainIface->actors[i].body.depth * 3 / 2;
        }
    }
}

/*
================
Map_GrowActors

For a script: lets every actor of kind script variable 18 grow, each at its own random speed
(scaleSpeedX, 1..256)
================
*/
void Map_GrowActors( void )
{
    fldActor_t *actor;
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            actor = &mainIface->actors[i];
            actor->scaleSpeedX = ( mainIface->rand() & 0xFF ) + 1;
        }
    }
}

/*
================
Map_IsActorGrown

For a script: 1 once the first actor of kind script variable 18 has grown to full scale (0x1000,
where it is held); its own scale (BODYF_SCALED) then goes off
================
*/
s32 Map_IsActorGrown( void )
{
    fldActor_t *actor;
    s32 done;
    s32 i;

    done = 0;
    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            actor = &mainIface->actors[i];
            if ( actor->scaleX >= 0x1000 ) {
                actor->scaleX = 0x1000;
            }
            if ( actor->scaleY >= 0x1000 ) {
                actor->scaleY = 0x1000;
            }
            if ( actor->scaleX == 0x1000 && actor->scaleY == 0x1000 ) {
                done = 1;
                actor->body.flags &= ~BODYF_SCALED;
            }
            break;
        }
    }
    return done;
}

/*
================
Map_PutActorsAtPlace

Puts every actor whose definition has the kind in script variable 18 at the
place the script variable scriptBlock.mapVars[6] picks (kept in placeIndex), on its layer
================
*/
void Map_PutActorsAtPlace( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            placeIndex = mainIface->script->mapVars[6];
            mainIface->actors[i].body.x = mainIface->layers[0]->scrollX + placeXs[placeIndex];
            mainIface->actors[i].body.z =
                mainIface->layers[0]->scrollY + placeYs[placeIndex];
            mainIface->actors[i].body.layer = placeDepths[placeIndex];
        }
    }
}

/*
================
Map_PutActorsAtPlaceUp12

Like Map_PutActorsAtPlace, 12 higher, and on layer 0
================
*/
void Map_PutActorsAtPlaceUp12( void )
{
    s16 place;
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            place = placeIndex = mainIface->script->mapVars[6];
            mainIface->actors[i].body.x = mainIface->layers[0]->scrollX + placeXs[place];
            mainIface->actors[i].body.z =
                mainIface->layers[0]->scrollY + placeYs[place] - 12;
            mainIface->actors[i].body.layer = 0;
        }
    }
}

/*
================
Map_PutActorsAtPlaceUp6

Like Map_PutActorsAtPlace, 6 higher, and on layer 0
================
*/
void Map_PutActorsAtPlaceUp6( void )
{
    s16 place;
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            place = placeIndex = mainIface->script->mapVars[6];
            mainIface->actors[i].body.x = mainIface->layers[0]->scrollX + placeXs[place];
            mainIface->actors[i].body.z = mainIface->layers[0]->scrollY + placeYs[place] - 6;
            mainIface->actors[i].body.layer = 0;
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

/*
================
Map_RestCecilia

For a script: Map_RestParty for Cecilia (character 2) alone: her HP (unless she has Disease) and
MP full, and her luck one step up or down by chance
================
*/
void Map_RestCecilia( void )
{
    gameState_t *game;

    game = mainIface->gameState;
    if ( !( game->chars[2].states & 0x40 ) ) {
        game->chars[2].hp = game->chars[2].maxHp;
    }
    game->chars[2].mp = game->chars[2].maxMp;
    game->chars[2].condition += mainIface->rand() % 3 - 1;
    if ( game->chars[2].condition < 0 ) {
        game->chars[2].condition = 0;
    }
    if ( game->chars[2].condition >= 5 ) {
        game->chars[2].condition = 4;
    }
}

/*
================
Map_CureCecilia

For a script: clears every state of Cecilia (character 2)
================
*/
void Map_CureCecilia( void )
{
    mainIface->gameState->chars[2].states = 0;
}

/*
================
Map_PlaceCeciliaAtActor

For a script: puts Cecilia (character 2) on map 29, where the actor of kind 0x8B stands, facing
down
================
*/
void Map_PlaceCeciliaAtActor( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x8B ) {
            mainIface->gameState->charMaps[2] = 29;
            mainIface->gameState->places[2].body.x = mainIface->actors[i].body.x;
            mainIface->gameState->places[2].body.z = mainIface->actors[i].body.z;
            mainIface->gameState->places[2].body.dir = 12;
        }
    }
}

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F040);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F088);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F08C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80150350);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80150354);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_801504EC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80150534);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80150538);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80156464);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80156468);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8015646C);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80156470);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_801564FC);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80156500);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80156504);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_80156518);

INCLUDE_RODATA("asm/cdstg117/nonmatchings/map_117_adlehyde", D_8015651C);
