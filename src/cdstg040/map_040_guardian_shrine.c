// map_040_guardian_shrine.c -- the program of map 40, Guardian Shrine; BIN\CDSTG.BIN entry 40.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xEB6C of the program, formerly EB6C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg040/map_040_guardian_shrine.h"

/*
================
Map_PlaceParty

For a script: puts the three characters at places of their own on this map (charMaps, places)
================
*/
void Map_PlaceParty( void )
{
    mainIface->gameState->charMaps[0] = 0x28;
    mainIface->gameState->places[0].body.x = 0xAA0;
    mainIface->gameState->places[0].body.z = 0x388;
    mainIface->gameState->places[0].body.dir = 0;
    mainIface->gameState->charMaps[1] = 0x28;
    mainIface->gameState->places[1].body.x = 0xBE0;
    mainIface->gameState->places[1].body.z = 0x688;
    mainIface->gameState->places[1].body.dir = 0;
    mainIface->gameState->charMaps[2] = 0x28;
    mainIface->gameState->places[2].body.x = 0xD20;
    mainIface->gameState->places[2].body.z = 0x588;
    mainIface->gameState->places[2].body.dir = 0;
}

/*
================
Map_PlaceChosenParty

For a script: puts the characters whose script variable 22, 23 or 24 is 1 at places of their own
on this map
================
*/
void Map_PlaceChosenParty( void )
{
    if ( mainIface->script->mapVars[2] == 1 ) {
        mainIface->gameState->charMaps[0] = 0x28;
        mainIface->gameState->places[0].body.x = 0x1E0;
        mainIface->gameState->places[0].body.z = 0x55C;
        mainIface->gameState->places[0].body.dir = 0;
    }
    if ( mainIface->script->mapVars[3] == 1 ) {
        mainIface->gameState->charMaps[1] = 0x28;
        mainIface->gameState->places[1].body.x = 0x1C8;
        mainIface->gameState->places[1].body.z = 0x57C;
        mainIface->gameState->places[1].body.dir = 0;
    }
    if ( mainIface->script->mapVars[4] == 1 ) {
        mainIface->gameState->charMaps[2] = 0x28;
        mainIface->gameState->places[2].body.x = 0x1F8;
        mainIface->gameState->places[2].body.z = 0x57C;
        mainIface->gameState->places[2].body.dir = 0;
    }
}

/*
================
Map_PutActorsBehindMap

The actors of 12 kinds are drawn behind the whole map from now on: animation flag 0x400, which
puts them into the root ordering table before the entries of the layers (Fld_RunAnim). No caller
================
*/
void Map_PutActorsBehindMap( void )
{
    fldActor_t *actor;
    s32 n;
    s32 i;
    u8 kind;

    n = mainIface->actorCount;
    actor = mainIface->actors;
    for ( i = 0; i < n; i++, actor++ ) {
        kind = actor->def->kind;
        if ( kind == 0x7E || kind == 0x7F || kind == 0x80 || kind == 0x81 || kind == 0x82
             || kind == 0x83 || kind == 0x84 || kind == 0x85 || kind == 0x86 || kind == 0x97
             || kind == 0x9B || kind == 0x9C ) {
            actor->anim.flags |= 0x400;
        }
    }
}

/*
================
Map_ClearActorDir

For a script: the first actor of kind script variable 18 gets no direction and no facing (-1)
================
*/
void Map_ClearActorDir( void )
{
    fldActor_t          *actor;
    s32                 n;
    s32                 i;

    n = mainIface->actorCount;
    actor = mainIface->actors;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->def->kind == mainIface->script->vars[18].n ) {
            actor->body.dir = -1;
            actor->body.facing = -1;
            return;
        }
    }
}

/*
================
Map_TurnActorDown

For a script: turns the first actor of kind script variable 18 to face down
================
*/
void Map_TurnActorDown( void )
{
    fldActor_t          *actor;
    s32                 n;
    s32                 i;

    n = mainIface->actorCount;
    actor = mainIface->actors;
    for ( i = 0; i < n; i++, actor++ ) {
        if ( actor->def->kind == mainIface->script->vars[18].n ) {
            actor->body.dir = 12;
            actor->body.facing = 12;
            return;
        }
    }
}

/*
================
Map_TeachSummonForce

For a script: gives the three characters the second Force command ("Summon Guardian Force
acquired")
================
*/
void Map_TeachSummonForce( void )
{
    s32 i;

    for ( i = 0; i < 3; i++ ) {
        mainIface->gameState->forces[i].known |= 2;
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
Map_ProjectActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and lets the GTE project them (animation flag 2)
================
*/
void Map_ProjectActors( void )
{
    s32 n;
    s32 kind;
    s32 lo;
    s32 hi;
    s32 i;
    s32 id;

    n = mainIface->script->vars[0].n;
    kind = mainIface->script->vars[1].n;
    lo = mainIface->script->vars[2].n;
    hi = mainIface->script->vars[3].n;
    for ( i = 0; i < n; i++ ) {
        id = Map_FindActor( kind + i );
        mainIface->actors[id].flags = hi << 16 | lo;
        mainIface->actors[id].anim.flags |= 2;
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
Map_StartColourBackdrop

Start handler: takes the first free record for handler n, with workA and the three colour phases
cleared, and sets up both buffers' screen quad and its draw mode (as cdstg098's
Map_StartColourBackdrop)
================
*/
void Map_StartColourBackdrop( s32 n )
{
    progRec_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workA = 0;
            colourPhase1 = 0;
            colourPhase2 = 0;
            colourPhase3 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 stores the length alone (sb); retail writes the
            // whole tag word, length 8 and no link, then code 0x38
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &colourBackdrops[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x38 );
                setStgDrawMode( &colourBackdropModes[buf], 0, 1, getTPage( 0, 1, 320, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepColourBackdrop

Step handler of Map_StartColourBackdrop's record: unless a battle is on, adds the buffer's screen
quad and its draw mode to ordering table 0 (entry 511): its corners' green and blue swing with the
three colour phases, scaled by the record's fade-in workA (up by 8 a frame to 0x400); the phases
move by script variable 0 (the first) and 1 (the other two). cdstg058's Map_StepColourBackdrop
with other colours and speeds
================
*/
void Map_StepColourBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    POLY_G4     *poly;
    u_long      *ot;
    s32         x;
    s32         y;
    s32         fade;
    s32         green;
    s32         blue0;
    s32         blue1;

    ot = arg->ot[0];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    poly = &colourBackdrops[buf];
    fade = rec->workA;
    green = mainIface->rsin( fade ) * 100 / 4096 * mainIface->rsin( colourPhase1 ) / 4096;
    blue0 = mainIface->rsin( fade ) * 70 / 4096 * mainIface->rsin( colourPhase2 ) / 4096;
    blue1 = mainIface->rsin( fade ) * 45 / 4096 * mainIface->rsin( colourPhase3 ) / 4096;
    setRGB0( poly, 0, green, blue0 );
    setRGB1( poly, 0, green, blue1 );
    setRGB2( poly, 0, green, blue1 );
    setRGB3( poly, 0, green, blue0 );
    colourPhase1 = ( colourPhase1 + mainIface->script->vars[0].n ) & 0x7FF;
    colourPhase2 = ( colourPhase2 + mainIface->script->vars[1].n ) & 0x7FF;
    colourPhase3 = ( colourPhase3 + mainIface->script->vars[1].n ) & 0x7FF;
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( &ot[511], poly );
    addPrim( &ot[511], &colourBackdropModes[buf] );
    if ( rec->workA != 0x400 ) {
        rec->workA += 8;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartColourBackdrop, Map_StepColourBackdrop },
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

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F040);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F088);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F08C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F330);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F334);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F3A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F3A4);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F538);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F53C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F670);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8014F674);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8015039C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_801503A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80154F78);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80154F7C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80154F80);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80154F84);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155010);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155014);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155078);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_8015508C);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_801550A0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_801550B0);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_801550C4);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_801550E8);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_801550FC);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155110);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155224);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155228);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155244);

INCLUDE_RODATA("asm/cdstg040/nonmatchings/map_040_guardian_shrine", D_80155248);
