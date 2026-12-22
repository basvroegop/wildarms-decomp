// map_120_malduke.c -- the program of map 120, Malduke; BIN\CDSTG.BIN entry 120. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0x88FC of the program, formerly 88FC.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg120/map_120_malduke.h"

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
Map_StartLeaderAnim

Start handler: takes the first free record for handler n, with its own animation record (resource
400, entry 26) on the screen at the party leader's place
================
*/
void Map_StartLeaderAnim( s32 n )
{
    progRec_t   *rec;
    fldLayer_t      *layer;
    fldPlace_t      *leader;
    s32             i;

    rec = mapRecs;
    layer = mainIface->layers[0];
    leader = mainIface->gameState->leader;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 1;
            rec->anim->resId = 400;
            rec->anim->entry = 26;
            rec->anim->pos.vx = leader->body.x - layer->scrollX - 160;
            rec->anim->pos.vy = leader->body.z - layer->scrollY - 104;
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
Map_StepLeaderAnim

Unless the debug view, a battle, a screen or the menu is on: turns the record off (id 0) once its
animation is done
================
*/
void Map_StepLeaderAnim( progRec_t *rec )
{
    if ( !( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) )
         && Map_IsAnimDone( rec ) ) {
        rec->id = 0;
    }
}

/*
================
Map_StartKnockBack

Takes the first free record for effect n, without an animation (Map_StepKnockBack)
================
*/
void Map_StartKnockBack( s32 id )
{
    progRec_t *rec;
    s32 i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = id;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepKnockBack

Asks main to knock the leader back (MAPREQ_KNOCK_BACK) and ends at once
================
*/
void Map_StepKnockBack( progRec_t *rec )
{
    mainIface->requests = MAPREQ_KNOCK_BACK;
    rec->id = 0;
}

/*
================
Map_HurtParty

Every party character's HP down by 92, to 1 at the least
================
*/
void Map_HurtParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->chars[id].hp -= 92;
            if ( game->chars[id].hp <= 0 ) {
                game->chars[id].hp = 1;
            }
        }
    }
}

/*
================
Map_StartLeaderBlink

Puts id into the first free record of the map's 32 (id 0), without an animation and with workB
cleared
================
*/
void Map_StartLeaderBlink( s32 id )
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
Map_StepLeaderBlink

Step handler: blinks the first character record (body flag 1 every other frame); a record turned
off (id < 0) is freed with the flag set
================
*/
void Map_StepLeaderBlink( progRec_t *rec )
{
    gameState_t *game;

    game = mainIface->gameState;
    if ( rec->id < 0 ) {
        game->places[0].body.flags |= BODYF_IN_VIEW;
        rec->id = 0;
        return;
    }
    if ( rec->workB & 1 ) {
        game->places[0].body.flags |= BODYF_IN_VIEW;
    } else {
        game->places[0].body.flags &= ~BODYF_IN_VIEW;
    }
    rec->workB++;
}

/*
================
Map_IsLeaderShown

1 while the party leader is on the screen and does not fall, else 0
================
*/
s32 Map_IsLeaderShown( void )
{
    return ( mainIface->gameState->leader->body.flags & ( BODYF_IN_VIEW | BODYF_FALLING ) )
           == BODYF_IN_VIEW;
}

/*
================
Map_ActorCrumblingFloor

Behaviour of an actor (main's Fld_UpdateActors runs the program with it): state 0 waits for the
party leader (Map_IsLeaderShown) inside its extent; state 1 waits 32 frames; state 2 shakes it
about its place for 32 frames (floorShakes), then makes it fall (state 8, scale 1, grey 128,
its altAnim) and requests the map's sound 9
================
*/
void Map_ActorCrumblingFloor( s32 n, fldActor_t *actor )
{
    fldPlace_t      *leader;
    s32             x;
    s32             z;
    s32             dx;
    s32             dz;

    leader = mainIface->gameState->leader;
    switch ( actor->stage ) {
    case 0:
        if ( !( actor->body.flags & BODYF_IN_VIEW ) || !Map_IsLeaderShown() ) {
            return;
        }
        x = leader->body.x + leader->body.centreX;
        z = leader->body.z + leader->body.centreZ;
        dx = ABS( x - ( actor->body.x + actor->body.centreX ) );
        dz = ABS( z - ( actor->body.z + actor->body.centreZ ) );
        if ( dx <= actor->body.width / 2 && dz <= actor->body.depth / 2 ) {
            actor->timer = 1;
            actor->stage++;
            return;
        }
        break;
    case 1:
        if ( --actor->timer == 0 ) {
            actor->timer = 32;
            actor->stage++;
            actor->body.fracX = actor->body.x;
            actor->body.fracZ = actor->body.z;
            return;
        }
        break;
    case 2:
        if ( --actor->timer == 0 ) {
            actor->state = 8;
            actor->fallScaleX = 0x1000;
            actor->fallScaleY = 0x1000;
            actor->timer = 60;
            actor->anim.r = actor->anim.g = actor->anim.b = 0x80;
            actor->fallBehind = 0;
            actor->body.flags |= BODYF_FADE_OUT_BLEND | BODYF_FALLING;
            actor->anim.flags |= 0x1000;
            actor->anim.resId = actor->def->altAnim / 100 + 400;
            actor->anim.entry = actor->def->altAnim % 100;
            mainIface->requests = MAPREQ_SOUND | SND_MAP | 0x9;
            return;
        }
        actor->body.x = actor->body.fracX + floorShakes[32 - actor->timer];
        break;
    }
}

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F040);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F088);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F08C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F3CC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F3D0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F3D4);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F3D8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F3DC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F518);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8014F51C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_801500EC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_801500F0);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80150240);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152C40);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152C44);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152C48);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152C4C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152CA8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152CAC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152D28);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152D4C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152D70);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152D94);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152DB8);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152DDC);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80152E00);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_8015303C);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80153040);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80153054);

INCLUDE_RODATA("asm/cdstg120/nonmatchings/map_120_malduke", D_80153058);

/*
================
Map_ActorWalkRect

Behaviour of an actor: walks it round a rectangle, 4 a frame, for 216 / 272 / 336 frames a side
(states 1..8, then back to 1)
================
*/
void Map_ActorWalkRect( s32 n, fldActor_t *actor )
{
    fldBody_t *body;

    body = &actor->body;
    switch ( actor->stage ) {
    case 0:
        actor->workB = 216;
        actor->stage++;
        break;
    case 1:
        body->z -= 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 272;
            actor->stage++;
        }
        break;
    case 2:
        body->x -= 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 336;
            actor->stage++;
        }
        break;
    case 3:
        body->z -= 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 272;
            actor->stage++;
        }
        break;
    case 4:
        body->x += 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 336;
            actor->stage++;
        }
        break;
    case 5:
        body->z += 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 272;
            actor->stage++;
        }
        break;
    case 6:
        body->x -= 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 216;
            actor->stage++;
        }
        break;
    case 7:
        body->z += 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 272;
            actor->stage++;
        }
        break;
    case 8:
        body->x += 4;
        if ( ( actor->workB -= 4 ) == 0 ) {
            actor->workB = 216;
            actor->stage = 1;
        }
        break;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { Map_StartLeaderAnim, Map_StepLeaderAnim },
    { Map_StartKnockBack, Map_StepKnockBack },
    { Map_StartLeaderBlink, Map_StepLeaderBlink },
    { NULL, Map_ActorCrumblingFloor },
    { NULL, Map_ActorWalkRect },
};

/*
================
main

The program's entry, run by WILDARMS.EXE's Exec with argc n: n > 0 starts effect n; n = 0 steps the
effect of the record WILDARMS.EXE runs the program for; n < 0 runs behaviour -n for the actor argv
points to
================
*/
int main( int argc, char **argv )
{
    progRec_t *rec;

    if ( argc < 0 ) {
        mapHandlers[-argc - 1].step( -argc, argv );
    } else if ( argc != 0 ) {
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
Map_SetStepSound

For a script: the leader's steps sound with the map's sound 6
================
*/
void Map_SetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x6;
}

/*
================
Map_ResetStepSound

For a script: the leader's steps sound as usual again
================
*/
void Map_ResetStepSound( void )
{
    mainIface->requests = MAPREQ_STEP_SOUND;
}

/*
================
Map_SaveEncounters

For a script: keeps the encounters of the map's first 31 rectangles, for Map_RestoreEncounters
================
*/
void Map_SaveEncounters( void )
{
    mapRect_t   *tile;
    s32             i;

    for ( i = 0; i < 31; i++ ) {
        tile = &mainIface->map->rects[i];
        keptEncounters[i] = tile->encounters;
    }
}

/*
================
Map_RestoreEncounters

For a script: gives the map's first 31 rectangles their kept encounters back (Map_SaveEncounters),
or none while script variable 0 is 0
================
*/
void Map_RestoreEncounters( void )
{
    mapRect_t   *tile;
    s32             i;

    for ( i = 0; i < 31; i++ ) {
        if ( mainIface->script->vars[0].n == 0 ) {
            tile = &mainIface->map->rects[i];
            tile->encounters = 0;
        } else {
            tile = &mainIface->map->rects[i];
            tile->encounters = keptEncounters[i];
        }
    }
}

/*
================
Map_SetPartyLayer

For a script: finds the party's place (partyX, partyZ) in list script variable 0 of the layer
spots, and puts the first script variable 1 characters of the party and the player on the spot's
layer; the leader's steps then sound with the map's sound 6 on layer 0, else as usual

The script variables and the spot are read through mainIface; the interface local is taken
after them (retail copies the loaded pointer into a register of its own)
================
*/
void Map_SetPartyLayer( void )
{
    mapIface_t   *ifc;
    layerSpot_t  *spots;
    s32             count;
    s32             list;
    s32             x;
    s32             z;
    s32             i;
    s32             k;

    count = mainIface->script->vars[1].n;
    x = mainIface->gameState->partyX;
    z = mainIface->gameState->partyZ;
    list = mainIface->script->vars[0].n;
    ifc = mainIface;
    for ( i = 0; ; i++ ) {
        spots = layerSpots[list];
        if ( spots[i].layer == -1 ) {
            return;
        }
        if ( x == spots[i].x && z == spots[i].z ) {
            for ( k = 0; k < count; k++ ) {
                ifc->gameState->places[ifc->gameState->party.ids[k]].body.layer = spots[i].layer;
                ifc->gameState->player->layer = ifc->layers[spots[i].layer / 2];
            }
            if ( spots[i].layer == 0 ) {
                ifc->requests = MAPREQ_STEP_SOUND | SND_MAP | 0x6;
            } else {
                ifc->requests = MAPREQ_STEP_SOUND;
            }
            return;
        }
    }
}
