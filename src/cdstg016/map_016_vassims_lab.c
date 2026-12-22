// map_016_vassims_lab.c -- the program of map 16, Vassim's Lab; BIN\CDSTG.BIN entry 16. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xAC48 of the program, formerly AC48.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg016/map_016_vassims_lab.h"

/*
================
Map_TeachForce

For a script: teaches the party Rudy's "Fury Shot" (forceRecord_t.known)
================
*/
void Map_TeachForce( void )
{
    mainIface->gameState->forces[0].known |= 8;
}

/*
================
Map_StartScreenTexture

Start handler: unless a record already runs handler 1, takes the first free record for handler n
and sets up both buffers' quad: semi-transparent (mode 2), the whole 256 x 256 texture
================
*/
void Map_StartScreenTexture( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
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
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2F
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &screenTextures[buf];
                poly->tag = 9 << 24;
                setcode( poly, 0x2F );
                poly->tpage = getTPage( 0, 2, 960, 0 );
                poly->clut = getClut( 0, 490 );
                setUV4( poly, 0, 0, 255, 0, 0, 255, 255, 255 );
            }
            return;
        }
    }
}

/*
================
Map_StepScreenTexture

Step handler of Map_StartScreenTexture's record: unless a battle or a screen is on, the buffer's
quad over the screen and 32 past each edge, into entry 1 of the fourth ordering table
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
    setXY4( poly, x - 32, y - 32, x + 352, y - 32, x - 32, y + 288, x + 352, y + 288 );
    addPrim( ot, poly );
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[1] = {
    { Map_StartScreenTexture, Map_StepScreenTexture },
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
Map_ReleaseActors

Every actor of kind script variable 18: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == mainIface->script->vars[18].n ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
Map_PlaceRudy

For a script: puts Rudy (character 0) at a place on map 16, facing down
================
*/
void Map_PlaceRudy( void )
{
    mainIface->gameState->charMaps[0] = 0x10;
    mainIface->gameState->places[0].body.x = 0x230;
    mainIface->gameState->places[0].body.z = 0x64;
    mainIface->gameState->places[0].body.dir = 0xC;
}

/*
================
Map_PlaceJack

For a script: puts Jack (character 1) at a place on map 16, facing up
================
*/
void Map_PlaceJack( void )
{
    mainIface->gameState->charMaps[1] = 0x10;
    mainIface->gameState->places[1].body.x = 0xA0;
    mainIface->gameState->places[1].body.z = 0x1DC;
    mainIface->gameState->places[1].body.dir = 0;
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

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F040);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F088);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F08C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F0D8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F0DC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F0F4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F0F8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F21C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F220);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F34C);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F350);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F514);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_8014F518);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151EDC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151EE0);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151EE4);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151EE8);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151EFC);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151F00);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151F04);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151F20);

INCLUDE_RODATA("asm/cdstg016/nonmatchings/map_016_vassims_lab", D_80151F24);
