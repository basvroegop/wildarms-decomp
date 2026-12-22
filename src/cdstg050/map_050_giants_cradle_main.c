// map_050_giants_cradle_main.c -- unit 2 of 2 of the program of map 50, Giant's Cradle;
// BIN\CDSTG.BIN entry 50. Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC988 of the program, formerly C988.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg050/map_050_giants_cradle.h"
#include "cdstg050/map_050_giants_cradle_main.h"

/*
================
Map_StartScreenFrame

Start handler: takes the first free record for handler n with its brightness workB at 0, and sets
up both buffers' three semi-transparent sprites (one 256 x 240, two 32 x 240, all from v 8), their
draw mode and two texture windows (a 16-wide strip and the whole page)
================
*/
void Map_StartScreenFrame( s32 n )
{
    RECT            tw[2] = { { 0, 0, 16, 256 }, { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = 0;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x66
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &frameWides[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 256, 240 );
                setUV0( sprt, 0, 8 );
                setRGB0( sprt, 0xC0, 0xC0, 0xC0 );
                sprt = &frameLefts[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                setRGB0( sprt, 0xC0, 0xC0, 0xC0 );
                sprt = &frameRights[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x66 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                setRGB0( sprt, 0xC0, 0xC0, 0xC0 );
                setStgDrawMode( &frameModes[buf], 0, 1, getTPage( 0, 2, 896, 0 ) );
                setStgTexWindow( &frameWindows[buf][0], &tw[0] );
                setStgTexWindow( &frameWindows[buf][1], &tw[1] );
            }
            return;
        }
    }
}

/*
================
Map_StepScreenFrame

Step handler of Map_StartScreenFrame's record: unless a battle is on, the brightness goes up by 2
to 0xC0 while script variable 0 is 0, else down by 2 (the record is freed once it is below 0);
then adds to entry 1 of ordering table 3 the wide sprite at the screen offset + 32 inside the
strip window, the two narrow ones at 0 and 288 inside the page window, and the draw mode, all at
the brightness of the frame before
================
*/
void Map_StepScreenFrame( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         x;
    s32         y;
    s32         bright;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    if ( mainIface->script->vars[0].n == 0 ) {
        bright = rec->workB;
        if ( bright < 0xC0 ) {
            rec->workB = bright + 2;
        }
    } else {
        if ( rec->workB < 0 ) {
            rec->id = 0;
            return;
        }
        bright = rec->workB;
        rec->workB -= 2;
    }
    sprt = &frameWides[buf];
    setXY0( sprt, x + 32, y );
    setRGB0( sprt, bright, bright, bright );
    addPrim( ot, sprt );
    addPrim( ot, &frameWindows[buf][1] );
    sprt = &frameLefts[buf];
    setXY0( sprt, x, y );
    setRGB0( sprt, bright, bright, bright );
    addPrim( ot, sprt );
    sprt = &frameRights[buf];
    setXY0( sprt, x + 288, y );
    setRGB0( sprt, bright, bright, bright );
    addPrim( ot, sprt );
    addPrim( ot, &frameWindows[buf][0] );
    addPrim( ot, &frameModes[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[5] = {
    { NULL, Map_ActorFloorTrap },
    { NULL, Map_ActorLungeDown },
    { NULL, Map_ActorLungeRight },
    { NULL, Map_ActorLungeLeft },
    { Map_StartScreenFrame, Map_StepScreenFrame },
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

