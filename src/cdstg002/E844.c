// E844.c -- the program of map 2, Surf Village; BIN\CDSTG.BIN entry 2; placeholder unit name
// (R7). Boundaries and evidence: reports/overlays.md.

#include "common.h"
#include <abs.h>
#include "cdstg002/E844.h"

/*
================
Map_StartSwayRisers

Start handler: takes the first eight free records for handler n, each at a random place (x
96..223, y 240..367) with a random sideways step (16..79, either way, in unk_1A) and speed
(16..47), and its own animation record (resource 400, entry 55; as cdstg000's Map_StartSwayRisers)
================
*/
void Map_StartSwayRisers( s32 n )
{
    progRec_t   *rec;
    s32             count;
    s32             i;

    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 8 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_8 = ( mainIface->rand() & 0x7F ) + 96;
            rec->unk_C = ( mainIface->rand() & 0x7F ) + 240;
            rec->unk_14 = ( mainIface->rand() & 0x3F ) + 16;
            rec->unk_1A = mainIface->rand() & 1 ? 1 : -1;
            count++;
            rec->unk_16 = ( mainIface->rand() & 0x1F ) + 16;
            rec->unk_1C = 0;
            rec->anim = &mapRecAnims[i];
            rec->anim->flags = 0x1000;
            rec->anim->depth = 2;
            rec->anim->resId = 400;
            rec->anim->entry = 55;
            rec->anim->pos.vz = 0;
        }
    }
}

/*
================
Map_StepSwayRisers

Step handler: unless the debug view, a battle, a screen or the menu is on, the record moves: below
y 240 against the game's unk_410 step first, then x by unk_14 / 16 times unk_1A (unk_14 going down
by one a frame), y by its speed unk_16 in 16ths (the fraction kept in unk_1C); its animation
follows, and the record ends above y -32 or when its id is negative
================
*/
void Map_StepSwayRisers( progRec_t *rec )
{
    if ( mainIface->runFlags & ( RUNF_DEBUG_VIEW | RUNF_BATTLE | RUNF_SCREEN | RUNF_MENU ) ) {
        return;
    }
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    if ( rec->unk_C <= 240 ) {
        rec->unk_8 -= mainIface->gameState->player->stepX;
        rec->unk_C -= mainIface->gameState->player->stepZ;
    }
    rec->unk_8 -= ( rec->unk_14 >> 4 ) * rec->unk_1A;
    rec->unk_14--;
    rec->unk_1C += rec->unk_16;
    rec->unk_C -= rec->unk_1C >> 4;
    rec->unk_1C &= 0xF;
    rec->anim->pos.vx = rec->unk_8 - 160;
    rec->anim->pos.vy = rec->unk_C - 120;
    if ( rec->unk_C < -32 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartTopShade

Start handler: takes the first free record for handler n, with unk_0, unk_14 and unk_10 cleared,
and sets up both buffers' semi-transparent quad and its draw mode (as cdstg027's
Map_StartScreenShade)
================
*/
void Map_StartTopShade( s32 n )
{
    progRec_t *rec;
    POLY_G4 *poly;
    s32 i;
    s32 buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->unk_14 = 0;
            rec->unk_10 = 0;
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &topShades[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setStgDrawMode( &topShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepTopShade

Step handler: draws Map_StartTopShade's quad over the whole screen, the top corners at grey unk_14
/ 16 and the bottom ones black, into entry 1 of the third ordering table; for 64 frames unk_14
goes up by 22 a frame
================
*/
void Map_StepTopShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    POLY_G4 *poly;
    s32     x;
    s32     y;
    s32     c;

    poly = &topShades[buf];
    ot = &arg->ot[2][1];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    c = rec->unk_14 / 16;
    setRGB0( poly, c, c, c );
    setRGB1( poly, c, c, c );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &topShadeModes[buf] );
    if ( rec->unk_10 < 64 ) {
        rec->unk_10++;
        rec->unk_14 += 22;
    }
}

/*
================
Map_StartGreyMap

Start handler: takes the first free record for handler n, without an animation and with unk_10
cleared
================
*/
void Map_StartGreyMap( s32 n )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->unk_10 = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepGreyMap

Fades the map's colour tables towards grey, a quarter of a step a frame, the record's unk_10
counting 0..60; once the effect is turned off (id < 0) it fades them back and ends
================
*/
void Map_StepGreyMap( progRec_t *rec )
{
    u16 *src;
    u16 *dst;
    s32 done;
    s32 step;
    s32 loaded;
    s32 i;
    s32 k;
    s32 n;
    s32 r;
    s32 g;
    s32 b;
    s32 grey;

    done = 0;
    if ( rec->id < 0 ) {
        if ( rec->unk_10 > 0 ) {
            rec->unk_10--;
        }
        if ( rec->unk_10 == 0 ) {
            done = 1;
            rec->id = 0;
        }
    } else {
        if ( rec->unk_10 < 60 ) {
            rec->unk_10++;
        }
        if ( rec->unk_10 == 60 ) {
            done = 1;
        }
    }
    step = rec->unk_10 >> 2;
    if ( done ) {
        return;
    }
    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( mainIface->map->images->recs[i].clut.x < 0 ) {
            continue;
        }
        n = mainIface->map->images->recs[i].clut.w * mainIface->map->images->recs[i].clut.h;
        dst = greyClut;
        src = &CDSTG_MAP_CLUTS[loaded * 256];
        for ( k = 0; k < n; k++ ) {
            r = *src & 0x1F;
            g = ( *src >> 5 ) & 0x1F;
            b = ( *src >> 10 ) & 0x1F;
            grey = ( r + g + b ) / 3;
            if ( r > grey ) {
                r -= step;
                if ( r < grey ) {
                    r = grey;
                }
            }
            if ( r < grey ) {
                r += step;
                if ( r > grey ) {
                    r = grey;
                }
            }
            if ( g > grey ) {
                g -= step;
                if ( g < grey ) {
                    g = grey;
                }
            }
            if ( g < grey ) {
                g += step;
                if ( g > grey ) {
                    g = grey;
                }
            }
            if ( b > grey ) {
                b -= step;
                if ( b < grey ) {
                    b = grey;
                }
            }
            if ( b < grey ) {
                b += step;
                if ( b > grey ) {
                    b = grey;
                }
            }
            *dst++ = r | g << 5 | b << 10 | ( *src++ & 0x8000 );
        }
        mainIface->LoadImage( &mainIface->map->images->recs[i].clut, (u_long *)greyClut );
        mainIface->DrawSync( 0 );
        loaded++;
    }
}

// the program's effects, by number (cdstg.h)
mapHandler_t mapHandlers[3] = {
    { Map_StartSwayRisers, Map_StepSwayRisers },
    { Map_StartTopShade, Map_StepTopShade },
    { Map_StartGreyMap, Map_StepGreyMap },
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
func_8015E090

Empty (splat wrote it; its parameters are not known)
================
*/
void func_8015E090( void )
{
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
Map_PlaceRudy

For a script: puts Rudy (character 0) at a place on map 0, facing down
================
*/
void Map_PlaceRudy( void )
{
    mainIface->gameState->charMaps[0] = 0;
    mainIface->gameState->places[0].body.x = 0x638;
    mainIface->gameState->places[0].body.z = 0x260;
    mainIface->gameState->places[0].body.dir = 0xC;
}

/*
================
Map_ToggleActorsHeld

For a script: lets the actors stand still, or move again (RUNF_ACTORS_HELD)
================
*/
void Map_ToggleActorsHeld( void )
{
    mainIface->requests = MAPREQ_TOGGLE_RUNF | RUNF_ACTORS_HELD;
}

/*
================
Map_GetPlayerDir

For a script: the direction the player faces
================
*/
s16 Map_GetPlayerDir( void )
{
    return mainIface->gameState->player->dir;
}

/*
================
Map_RestoreMapCluts

Loads the map's CLUTs unchanged: for each of the 18 rects of fldMap.images in use (x not
negative), the next 256-entry CLUT of the map data is copied to mapClut and loaded into it
(Map_StepGreyMap loads them faded to grey)
================
*/
void Map_RestoreMapCluts( void )
{
    s32 i;
    s32 n;
    s32 k;
    s32 loaded;
    u16 *dst;
    u16 *src;

    loaded = 0;
    for ( i = 0; i < 18; i++ ) {
        if ( mainIface->map->images->recs[i].clut.x < 0 ) {
            continue;
        }
        n = mainIface->map->images->recs[i].clut.w * mainIface->map->images->recs[i].clut.h;
        src = &CDSTG_MAP_CLUTS[loaded * 256];
        dst = mapClut;
        for ( k = 0; k < n; k++ ) {
            *dst++ = *src++;
        }
        mainIface->LoadImage( &mainIface->map->images->recs[i].clut, (u_long *)mapClut );
        mainIface->DrawSync( 0 );
        loaded++;
    }
}

/*
================
Map_SetFootprintSound

For a script: the footprints of the map sound with the map's sound 5
================
*/
void Map_SetFootprintSound( void )
{
    mainIface->requests = MAPREQ_FOOTPRINT_SOUND | SND_MAP | 0x5;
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

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F040);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F088);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F08C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F10C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F110);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F2F4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F2F8);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F41C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F420);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F944);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F948);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F9E0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156514);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156518);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8015651C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156520);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156554);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156558);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_8015655C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156574);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/E844", D_80156578);
