// map_119_lolithias_tomb.c -- the program of map 119, Lolithia's Tomb; BIN\CDSTG.BIN entry 119.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC110 of the program, formerly C110.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg119/map_119_lolithias_tomb.h"

/*
================
Map_GetJumpState

For a script: the player's jump (fldPlayer_t.jump), 0 while there is none
================
*/
s32 Map_GetJumpState( void )
{
    return mainIface->gameState->player->jump;
}

/*
================
Map_GetLeaderArea

The part of the map the party leader is in: 0 at x 0x610 and on, 1 below x 0x5F1, else 2 below
z 0x6E1 and 3 from there (as cdstg005's Map_GetChickenColumn)
================
*/
s32 Map_GetLeaderArea( void )
{
    s32 x;
    s32 z;
    s32 area;

    x = mainIface->gameState->leader->body.x;
    z = mainIface->gameState->leader->body.z;
    if ( x >= 0x610 ) {
        area = 0;
    } else if ( x < 0x5F1 ) {
        area = 1;
    } else if ( z < 0x6E1 ) {
        area = 2;
    } else {
        area = 3;
    }
    return area;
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
Map_FlattenActors

For a script: gives the n actors (variable 0) from kind variable 1 on the flags variable 3 << 16 |
variable 2, and draws them flat again (animation flag 2 off; see Map_ProjectActors)
================
*/
void Map_FlattenActors( void )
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
        mainIface->actors[id].anim.flags &= ~2;
    }
}

/*
================
Map_GetLeaderSpot

Which of three areas the party leader stands in (1..3), 0 for none
================
*/
s32 Map_GetLeaderSpot( void )
{
    fldPlace_t *leader;
    s32 x;
    s32 z;
    s32 area;

    leader = mainIface->gameState->leader;
    x = leader->body.x;
    z = leader->body.z;
    area = 0;
    if ( x >= 0x849 && x <= 0x867 && z >= 0x3F1 && z <= 0x41F ) {
        area = 1;
    } else if ( x >= 0x899 && x <= 0x8B7 && z >= 0x3F1 && z <= 0x41F ) {
        area = 2;
    } else if ( x >= 0x861 && x <= 0x89F && z >= 0x419 && z <= 0x437 ) {
        area = 3;
    }
    return area;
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
Map_StartLightBeams

Start handler: takes the first free record for handler n, with its counters cleared, and sets up
both buffers' six semi-transparent quads (three pairs, each lit at a different corner) and their
draw mode

Each pair's quads are counted by one index (quad): retail computes the second's address afresh
from it, which GCC does for a local set twice in the loop, not for k * 2 + 1
================
*/
void Map_StartLightBeams( s32 n )
{
    progRec_t   *rec;
    POLY_G4         *poly;
    s32             i;
    s32             buf;
    s32             k;
    s32             quad;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workF = 0;
            rec->workG = 0;
            rec->workE = 0;
            rec->workH = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( k = 0; k < 3; k++ ) {
                    quad = k * 2;
                    poly = &lightBeams[buf][quad];
                    poly->tag = 8 << 24;
                    setcode( poly, 0x3A );
                    setRGB0( poly, 1, 0, 0 );
                    setRGB1( poly, 0x78, 0x68, 1 );
                    setRGB2( poly, 1, 0, 0 );
                    setRGB3( poly, 1, 0, 0 );
                    quad++;
                    poly = &lightBeams[buf][quad];
                    poly->tag = 8 << 24;
                    setcode( poly, 0x3A );
                    setRGB0( poly, 0x78, 0x68, 1 );
                    setRGB1( poly, 1, 0, 0 );
                    setRGB2( poly, 1, 0, 0 );
                    setRGB3( poly, 1, 0, 0 );
                }
                setStgDrawMode( &lightBeamModes[buf], 0, 1, getTPage( 0, 1, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepLightBeams

Step handler of Map_StartLightBeams' record: unless a battle is on (a record turned off is freed),
places the six quads at their corners of lightBeamCorners about the view's origin and adds them
and their draw mode to entry 1 of the fourth ordering table. The record's counters workE .. workH
are cleared but not used
================
*/
void Map_StepLightBeams( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    s32     x;
    s32     y;
    s32     k;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    for ( k = 0; k < 6; k++ ) {
        setXY4( &lightBeams[buf][k],
                lightBeamCorners[k][0] + x, lightBeamCorners[k][1] + y, lightBeamCorners[k][2] + x,
                lightBeamCorners[k][3] + y, lightBeamCorners[k][4] + x, lightBeamCorners[k][5] + y,
                lightBeamCorners[k][6] + x, lightBeamCorners[k][7] + y );
        addPrim( ot, &lightBeams[buf][k] );
    }
    addPrim( ot, &lightBeamModes[buf] );
}

/*
================
Map_SetPartyLayer

For a script: finds the party's place (partyX, partyZ) in list script variable 0 of the layer
spots, and puts the first script variable 1 characters of the party and the player on the spot's
layer (cdstg067's Map_SetPartyLayer without the sound)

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
            return;
        }
    }
}

/*
================
Map_IsLeaderNorth

For a script: 1 while the party is above z 0x29D of the map, else 0
================
*/
s32 Map_IsLeaderNorth( void )
{
    return mainIface->gameState->partyZ < 0x29D;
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
mapHandler_t mapHandlers[2] = {
    { Map_StartLightBeams, Map_StepLightBeams },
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
func_8015BA30

Returns 0; no caller found
================
*/
s32 func_8015BA30( void )
{
    return 0;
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
Map_ReleaseActors

Every actor of kind 0x47: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x47 ) {
            mainIface->actors[i].held = 0;
        }
    }
}

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F040);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F088);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F08C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F2AC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F2B0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F2BC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F2C0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F78C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F790);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F8BC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8014F8C0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801506C0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801506C4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80150A70);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80150A74);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156410);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156414);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156418);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8015641C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156488);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8015648C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801564DC);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801564E8);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801564F4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156518);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156528);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156534);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156540);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8015654C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156558);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156568);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156574);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_80156580);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_8015658C);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801565A0);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801565A4);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801565B8);

INCLUDE_RODATA("asm/cdstg119/nonmatchings/map_119_lolithias_tomb", D_801565BC);
