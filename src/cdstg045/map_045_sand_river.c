// map_045_sand_river.c -- the program of map 45, Sand River; BIN\CDSTG.BIN entry 45. Boundaries and
// evidence: reports/overlays.md.
// Text at offset 0x7CF0 of the program, formerly 7CF0.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg045/map_045_sand_river.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata
INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F040);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F088);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F08C);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F1A8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F1AC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F1B0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F1B4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F1B8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F2EC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F2F0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F6E0);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F6E4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_8014F754);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_801509F8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_801509FC);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150A00);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150A04);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150A38);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150A3C);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150A64);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150AE8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150AF4);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150AF8);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150B10);

INCLUDE_RODATA("asm/cdstg045/nonmatchings/map_045_sand_river", D_80150B14);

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
Map_StartScreenTexture

Start handler: unless a record already runs handler 1, takes the first free record for handler n
and sets up both buffers' quad: semi-transparent (mode 2), texels 48..208 of the page
================
*/
void Map_StartScreenTexture( s32 n )
{
    s32             i;
    s32             buf;
    progRec_t   *rec;
    POLY_FT4        *poly;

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
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &screenTextures[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 896, 0 );
                poly->clut = getClut( 0, 489 );
                setUV4( poly, 48, 48, 208, 48, 48, 208, 208, 208 );
            }
            return;
        }
    }
}

/*
================
Map_StepScreenTexture

Step handler of Map_StartScreenTexture's record: unless a battle or a screen is on, the buffer's
quad over the screen, into entry 1 of the fourth ordering table
================
*/
void Map_StepScreenTexture( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    poly = &screenTextures[buf];
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
}

/*
================
Map_StartScreenFrame

Start handler: unless a record already runs handler 2, takes the first free record for handler n
and sets up both buffers' three semi-transparent sprites (one 256 x 240, two 32 x 240, all from v
8), their draw mode and two texture windows (a 16-wide strip and the whole page)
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
        if ( rec->id == 2 ) {
            return;
        }
    }
    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans store the length alone (sb) and the
            // code twice; retail writes the whole tag word, length 4 and no link, then code 0x67
            for ( buf = 0; buf < 2; buf++ ) {
                sprt = &frameWides[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 256, 240 );
                setUV0( sprt, 0, 8 );
                sprt = &frameLefts[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
                sprt = &frameRights[buf];
                sprt->tag = 4 << 24;
                setcode( sprt, 0x67 );
                sprt->clut = getClut( 0, 489 );
                setWH( sprt, 32, 240 );
                setUV0( sprt, 0, 8 );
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

Step handler of Map_StartScreenFrame's record: unless a battle is on, adds to entry 1 of ordering
table 3 the wide sprite at the screen offset + 32 inside the strip window, the two narrow ones at
0 and 288 inside the page window, and the draw mode
================
*/
void Map_StepScreenFrame( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         x;
    s32         y;

    ot = &arg->ot[3][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & RUNF_BATTLE ) {
        return;
    }
    sprt = &frameWides[buf];
    setXY0( sprt, x + 32, y );
    addPrim( ot, sprt );
    addPrim( ot, &frameWindows[buf][1] );
    sprt = &frameLefts[buf];
    setXY0( sprt, x, y );
    addPrim( ot, sprt );
    sprt = &frameRights[buf];
    setXY0( sprt, x + 288, y );
    addPrim( ot, sprt );
    addPrim( ot, &frameWindows[buf][0] );
    addPrim( ot, &frameModes[buf] );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[2] = {
    { Map_StartScreenTexture, Map_StepScreenTexture },
    { Map_StartScreenFrame, Map_StepScreenFrame },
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
Map_SetPushSound

For a script: a pushing floor sounds with the map's sound 2
================
*/
void Map_SetPushSound( void )
{
    mainIface->requests = MAPREQ_PUSH_SOUND | SND_MAP | 0x2;
}

/*
================
Map_ClearPushSound

For a script: a pushing floor makes no sound any more
================
*/
void Map_ClearPushSound( void )
{
    mainIface->requests = MAPREQ_PUSH_SOUND;
}
