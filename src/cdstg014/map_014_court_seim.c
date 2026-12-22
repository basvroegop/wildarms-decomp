// map_014_court_seim.c -- the program of map 14, Court Seim; BIN\CDSTG.BIN entry 14. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xC528 of the program, formerly C528.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg014/map_014_court_seim.h"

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
Map_TeachForce

For a script: teaches the party Rudy's "Protector" (forceRecord_t.known)
================
*/
void Map_TeachForce( void )
{
    mainIface->gameState->forces[0].known |= 4;
}

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 1
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0x1;
}

/*
================
Map_HealParty

For a script: gives every character of the party its HP (unless it has Disease) and MP back
================
*/
void Map_HealParty( void )
{
    gameState_t *game;
    s32 i;
    s32 id;

    game = mainIface->gameState;
    for ( i = 0; i < 3; i++ ) {
        id = game->party.ids[i];
        if ( id >= 0 ) {
            if ( !( game->chars[id].states & 0x40 ) ) {
                game->chars[id].hp = game->chars[id].maxHp;
            }
            game->chars[id].mp = game->chars[id].maxMp;
        }
    }
}

/*
================
Map_SetActorExtents

For a script: every actor of kind 0x2F and up gets an extent of 16 x 16 about a point 4 above its
feet
================
*/
void Map_SetActorExtents( void )
{
    s32 i;
    s32 kind;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        kind = mainIface->actors[i].def->kind;
        if ( kind >= 0x2F ) {
            mainIface->actors[i].body.centreX = 0;
            mainIface->actors[i].body.centreZ = -4;
            mainIface->actors[i].body.width = 16;
            mainIface->actors[i].body.depth = 16;
        }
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

Plays the map's sound 10 now and then (one chance in 256 a frame), until the effect is turned off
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
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0xA;
    }
}

/*
================
Map_StartRandomSoundB

Takes the first free record for effect n, without an animation, with workC cleared
================
*/
void Map_StartRandomSoundB( s32 id )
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
Map_StepRandomSoundB

Plays the map's sound 11 now and then (one chance in 256 a frame), until the effect is turned off
(id < 0)
================
*/
void Map_StepRandomSoundB( progRec_t *rec )
{
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( !( mainIface->rand() & 0xFF ) ) {
        mainIface->requests = MAPREQ_SOUND | SND_MAP | 0xB;
    }
}

/*
================
Map_StartDawn

The dawn: the map goes from dark blue to its full colours. Start handler: takes the first free
record for handler n, at brightness 0x200 (workC) with workE cleared and no animation, and
starts the map's tint (mapTint) from dark (32, 32, 128)
================
*/
void Map_StartDawn( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->workC = 0x200;
            rec->workE = 0;
            mainIface->tint->on = 1;
            mainIface->tint->frames = 0x7FFF;
            mainIface->tint->r = mainIface->tint->rTo = 32;
            mainIface->tint->g = mainIface->tint->gTo = 32;
            mainIface->tint->b = mainIface->tint->bTo = 128;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepDawn

Step handler of Map_StartDawn's record: unless the debug view, a battle, a screen or the menu is
on, the brightness workC goes up by 3 a frame, and the first two components of the map's tint
(mapTint) follow it (/ 16); at 0x600 requests the stop of the map's sound 8 once (workE). At
0x800 the record ends and the fade stops at grey 128. Layer record 0 gets flags 0x3
================
*/
void Map_StepDawn( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->workC >= 0x800 ) {
        rec->id = 0;
        mainIface->tint->on = 0;
        mainIface->tint->frames = 0;
        mainIface->tint->r = mainIface->tint->rTo = 128;
        mainIface->tint->g = mainIface->tint->gTo = 128;
        mainIface->tint->b = mainIface->tint->bTo = 128;
        mainIface->layers[0]->flags |= 3;
        return;
    }
    rec->workC += 3;
    if ( rec->workC >= 0x600 && rec->workE == 0 ) {
        rec->workE = 1;
        mainIface->requests = MAPREQ_SOUND | SND_MAP | SND_STOP | 0x8;
    }
    mainIface->tint->frames = 0x7FFF;
    mainIface->tint->r = mainIface->tint->rTo = mainIface->tint->g =
        mainIface->tint->gTo = rec->workC / 16;
    mainIface->layers[0]->flags |= 3;
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[3] = {
    { Map_StartRandomSound, Map_StepRandomSound },
    { Map_StartRandomSoundB, Map_StepRandomSoundB },
    { Map_StartDawn, Map_StepDawn },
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

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F040);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F088);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F08C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F160);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F164);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F318);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F31C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F450);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F454);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8014F9E8);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8015591C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_80155920);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_80155924);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_80155928);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_8015598C);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_80155990);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_80155994);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_801559AC);

INCLUDE_RODATA("asm/cdstg014/nonmatchings/map_014_court_seim", D_801559B0);
