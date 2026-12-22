// map_126_geminis_corpse.c -- the program of map 126, Gemini's Corpse; BIN\CDSTG.BIN entry 126.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0x7E74 of the program, formerly 7E74.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg126/map_126_geminis_corpse.h"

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
Map_TakeActorItem

For a script: sets flag 0x1E0 while the leader touches an actor, and takes the item from the
definition of the first actor of kind script variable 1
================
*/
void Map_TakeActorItem( void )
{
    fldActor_t *actor;

    if ( mainIface->gameState->leader->touched != 0 ) {
        Map_SetFlag( 0x1E0 );
    }
    actor = &mainIface->actors[Map_FindActor( mainIface->script->vars[1].n )];
    actor->def->item = -1;
}

/*
================
Map_StartActorBounce

Start handler: takes the first free record for handler n at the place of the first actor of kind
script variable 0, for a bounce: x speed script variable 1, falling from 896 up (in 16ths) at -128
and gravity 4
================
*/
void Map_StartActorBounce( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x;
            rec->y = mainIface->actors[actor].body.z;
            rec->workC = 0;
            rec->workD = 0;
            rec->workE = 0x380;
            rec->workG = 0;
            rec->workH = -128;
            rec->workF = mainIface->script->vars[1].n;
            rec->workB = 0;
            return;
        }
    }
}

/*
================
Map_StepActorBounce

Step handler of Map_StartActorBounce's record: moves the actor of kind script variable 0 along the
bounce. Each landing (896) requests system sound 22 and halves the bounce; it ends once the bounce
is gone. The record keeps the start in workA / y, the way gone in workC / workD and the speeds in
workF / workG (all but the start in 16ths), the next bounce's speed in workH; workE is worked out
but never used. workB is not used either
================
*/
void Map_StepActorBounce( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    rec->workC += rec->workF;
    rec->workD += rec->workG += 4;
    if ( rec->workD > 0x380 ) {
        mainIface->requests = MAPREQ_SOUND | 0x16;
        rec->workD = 0x380;
        rec->workG = rec->workH = rec->workH / 2;
        rec->workE /= 3;
        if ( rec->workG == 0 ) {
            rec->id = 0;
        }
    }
    actor = Map_FindActor( mainIface->script->vars[0].n );
    mainIface->actors[actor].body.x = rec->workA + rec->workC / 16;
    mainIface->actors[actor].body.z = rec->y + rec->workD / 16;
}

/*
================
Map_StartActorWalkOff

Start handler: takes the first free record for handler n at the place of the first actor of kind
script variable 0, in state 0 with its frame count cleared
================
*/
void Map_StartActorWalkOff( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            actor = Map_FindActor( mainIface->script->vars[0].n );
            rec->workA = mainIface->actors[actor].body.x;
            rec->y = mainIface->actors[actor].body.z;
            rec->workB = 0;
            rec->workE = 0;
            return;
        }
    }
}

/*
================
Map_StepActorWalkOff

Step handler of Map_StartActorWalkOff's record: after 60 frames (state 0) the actor of kind script
variable 0 goes to layer 0, then (state 1) walks right by 4 until past 688, where it gets state 8
and the record ends. The state is workB, the frame count workE; the start in workA / y is not used
================
*/
void Map_StepActorWalkOff( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    actor = Map_FindActor( mainIface->script->vars[0].n );
    switch ( rec->workB ) {
    case 0:
        if ( ++rec->workE > 60 ) {
            mainIface->actors[actor].body.layer = 0;
            rec->workB = 1;
        }
        break;
    case 1:
        mainIface->actors[actor].body.x += 4;
        if ( mainIface->actors[actor].body.x > 688 ) {
            mainIface->actors[actor].state = 8;
            rec->id = 0;
        }
        break;
    }
}

/*
================
Map_StartPartyWalkOff

Puts id into the first free record of the map's 32 (id 0), without an animation
================
*/
void Map_StartPartyWalkOff( s32 id )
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
Map_StepPartyWalkOff

Step handler: walks each party character right by 4 with the layer's view (x - 160, y - 120) on
it; once one is past 672, script variable 1 goes to 1 and the record ends
================
*/
void Map_StepPartyWalkOff( progRec_t *rec )
{
    fldLayer_t      *layer;
    gameState_t     *game;
    s32             i;
    s32             id;

    layer = mainIface->layers[0];
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            game->places[id].body.x += 4;
            layer->scrollX = game->places[id].body.x - 160;
            layer->scrollY = game->places[id].body.z - 120;
            if ( game->places[id].body.x > 672 ) {
                mainIface->script->vars[1].n = 1;
                rec->id = 0;
            }
        }
    }
    layer->flags |= 3;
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

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[4] = {
    { Map_StartActorBounce, Map_StepActorBounce },
    { Map_StartActorWalkOff, Map_StepActorWalkOff },
    { Map_StartPartyWalkOff, Map_StepPartyWalkOff },
    { Map_StartKnockBack, Map_StepKnockBack },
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
Map_PutActorsBehindMap

For a script: the actors of kind 0x76 are drawn behind the whole map from now on: animation flag
0x400, which puts them into the root ordering table before the entries of the layers (Fld_RunAnim)
================
*/
void Map_PutActorsBehindMap( void )
{
    fldActor_t *actor;
    s32 n;
    s32 i;

    n = mainIface->actorCount;
    actor = mainIface->actors;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->def->kind == 0x76 ) {
            actor->anim.flags |= 0x400;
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

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F040);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F088);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F08C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F2B4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F308);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F30C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F448);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014F44C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014FD60);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8014FD64);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152118);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8015211C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152120);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152124);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152180);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152184);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_801521D4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_801521F0);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152210);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152230);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152250);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152270);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152280);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152290);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_801522AC);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_801522C8);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_801522E4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_801522F4);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152304);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152308);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_8015231C);

INCLUDE_RODATA("asm/cdstg126/nonmatchings/map_126_geminis_corpse", D_80152320);
