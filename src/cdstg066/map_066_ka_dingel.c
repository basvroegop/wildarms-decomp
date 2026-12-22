// map_066_ka_dingel.c -- the program of map 66, Ka Dingel; BIN\CDSTG.BIN entry 66. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0xAAD0 of the program, formerly AAD0.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg066/map_066_ka_dingel.h"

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
Map_TeachForce

For a script: teaches the party Jack's "Double Attack" (forceRecord_t.known)
================
*/
void Map_TeachForce( void )
{
    mainIface->gameState->forces[1].known |= 8;
}

/*
================
Map_StartCornerShade

A purple shade over the screen, brighter in two corners (subtracted). Start handler: unless a
record already runs handler 1, takes the first free record for handler n and sets up both buffers'
two semi-transparent shaded triangles (one corner 0xA0 0x88 0xB8, the others 0x20 0 0x20) and
their draw mode
================
*/
void Map_StartCornerShade( s32 n )
{
    progRec_t   *rec;
    POLY_G3         *poly;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setPolyG3 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 6 and no link,
            // and code 0x32 once
            for ( buf = 0; buf < 2; buf++ ) {
                // RULE-EXCEPTION: R30, retail counts the triangles in the record loop's
                // register (i is dead here: the loop returns after it)
                for ( i = 0; i < 2; i++ ) {
                    poly = &cornerShades[buf][i];
                    poly->tag = 6 << 24;
                    setcode( poly, 0x32 );
                    setRGB0( poly, 0xA0, 0x88, 0xB8 );
                    setRGB1( poly, 0x20, 0, 0x20 );
                    setRGB2( poly, 0x20, 0, 0x20 );
                }
                setStgDrawMode( &cornerShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepCornerShade

Step handler of Map_StartCornerShade's record: unless a battle or a screen is on, the buffer's two
triangles over the screen (the bright corners top left and bottom right) and their draw mode, into
entry 1 of the fourth ordering table
================
*/
void Map_StepCornerShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G3 *poly;
    s32     x;
    s32     y;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    poly = &cornerShades[buf][0];
    setXY3( poly, x, y, x + 320, y, x, y + 240 );
    addPrim( ot, poly );
    poly = &cornerShades[buf][1];
    setXY3( poly, x + 320, y + 240, x, y + 240, x + 320, y );
    addPrim( ot, poly );
    addPrim( ot, &cornerShadeModes[buf] );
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
Map_ClearFlag

Clears flag n of the game (gameFlags)
================
*/
void Map_ClearFlag( s32 n )
{
    mainIface->gameFlags[n / 32] &= ~( 1 << ( n % 32 ) );
}

/*
================
Map_TestFlag

Flag n of the game (gameFlags): -1 if set, else 0
================
*/
s32 Map_TestFlag( s32 n )
{
    u32 flag;

    flag = mainIface->gameFlags[n / 32] & ( 1 << ( n % 32 ) );
    return flag ? -1 : 0;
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
Map_StartFallWatch

Start handler: takes the first free record for Map_StepFallWatch
================
*/
void Map_StartFallWatch( s32 id )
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
Map_StepFallWatch

Step handler: once the first actor of kind 0x73 falls (BODYF_FALLING) it goes to state 8, one time
(flag 0x271)
================
*/
void Map_StepFallWatch( void )
{
    s32 id;

    id = Map_FindActor( 0x73 );
    if ( Map_TestFlag( 0x271 ) == 0 && ( mainIface->actors[id].body.flags & BODYF_FALLING ) ) {
        mainIface->actors[id].state = 8;
        Map_SetFlag( 0x271 );
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartCornerShade, Map_StepCornerShade },
    { Map_StartFallWatch, Map_StepFallWatch },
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
Map_IsLeaderAtSpot

For a script: 1 while the party leader is inside x 664..696, z 2557..2587, else 0
================
*/
s32 Map_IsLeaderAtSpot( void )
{
    s32 x;
    s32 z;

    x = mainIface->gameState->leader->body.x;
    z = mainIface->gameState->leader->body.z;
    return x >= 664 && x <= 696 && z >= 2557 && z <= 2587;
}

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F040);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F088);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F08C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F44C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F450);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F454);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F4D8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F4DC);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F620);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8014F624);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80150274);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80150278);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8015320C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153210);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153214);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153218);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153264);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153268);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801532F8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153310);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153328);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153338);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153348);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153358);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153368);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153378);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153388);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153398);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801533A8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801533B8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801533C8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801533D8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801533F0);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153400);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153410);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153420);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153438);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153448);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153458);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153470);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153480);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153490);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801534A0);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801534B8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801534C8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801534D8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801534FC);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153514);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8015352C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153544);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8015355C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153574);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_8015358C);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_80153590);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801535A8);

INCLUDE_RODATA("asm/cdstg066/nonmatchings/map_066_ka_dingel", D_801535AC);
