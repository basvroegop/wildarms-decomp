// map_033_adlehyde.c -- the program of map 33, Adlehyde; BIN\CDSTG.BIN entry 33. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xED7C of the program, formerly ED7C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg033/map_033_adlehyde.h"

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
Map_PlaceRudyOffMap

For a script: puts Rudy (character 0) on map 30, but outside of it (x and z -16)
================
*/
void Map_PlaceRudyOffMap( void )
{
    mainIface->gameState->charMaps[0] = 0x1E;
    mainIface->gameState->places[0].body.x = 0xFFF0;
    mainIface->gameState->places[0].body.z = 0xFFF0;
    mainIface->gameState->places[0].body.dir = 0xC;
}

/*
================
Map_ReleaseActors

Every actor of kind 0x3A, 0x7C: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind == 0x3A || kind == 0x7C ) {
            mainIface->actors[i].held = 0;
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
Map_StartActorPulse

Start handler: takes the first free record for handler n, brightness 128 rising by 1, and gives
the first actor of kind script variable 9 its colour (animation flag 8) at grey 128
================
*/
void Map_StartActorPulse( s32 n )
{
    progRec_t   *rec;
    s32             i;
    s32             actor;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 128;
            rec->workA = 1;
            actor = Map_FindActor( mainIface->script->vars[9].n );
            mainIface->actors[actor].anim.flags |= 8;
            mainIface->actors[actor].anim.r = mainIface->actors[actor].anim.g =
                mainIface->actors[actor].anim.b = 128;
            return;
        }
    }
}

/*
================
Map_StepActorPulse

Step handler of Map_StartActorPulse's record: the actor's grey pulses between 96 and 192 by 1 a
frame; a record turned off (id < 0) ends once it is back at 128. The brightness is workB, its step
workA
================
*/
void Map_StepActorPulse( progRec_t *rec )
{
    s32 actor;

    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    rec->workB += rec->workA;
    if ( rec->workB == 192 ) {
        rec->workA = -1;
    }
    if ( rec->workB == 96 ) {
        rec->workA = 1;
    }
    actor = Map_FindActor( mainIface->script->vars[9].n );
    mainIface->actors[actor].anim.r = mainIface->actors[actor].anim.g =
        mainIface->actors[actor].anim.b = rec->workB;
    if ( rec->id < 0 && rec->workB == 128 ) {
        rec->id = 0;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartActorPulse, Map_StepActorPulse },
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

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F040);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F088);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F08C);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F1CC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F1D0);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F3C8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F4F4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014F4F8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014FEE4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8014FEE8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_80150008);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_8015000C);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589B4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589B8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589BC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589C0);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589F4);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589F8);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_801589FC);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_80158A10);

INCLUDE_RODATA("asm/cdstg033/nonmatchings/map_033_adlehyde", D_80158A14);
