// map_002_surf_village.c -- the program of map 2, Surf Village; BIN\CDSTG.BIN entry 2. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xE844 of the program, formerly E844.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg002/map_002_surf_village.h"

/*
================
Map_StartSwayRisers

Start handler: takes the first eight free records for handler n, each at a random place (x
96..223, y 240..367) with a random sideways step (16..79, either way, in workF) and speed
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
            rec->workA = ( mainIface->rand() & 0x7F ) + 96;
            rec->y = ( mainIface->rand() & 0x7F ) + 240;
            rec->workC = ( mainIface->rand() & 0x3F ) + 16;
            rec->workF = mainIface->rand() & 1 ? 1 : -1;
            count++;
            rec->workD = ( mainIface->rand() & 0x1F ) + 16;
            rec->workG = 0;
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
y 240 against the player's step first, then x by workC / 16 times workF (workC going down by one a
frame), y by its speed workD in 16ths (the fraction kept in workG); its animation follows, and the
record ends above y -32 or when its id is negative. The place is workA / y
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
    if ( rec->y <= 240 ) {
        rec->workA -= mainIface->gameState->player->stepX;
        rec->y -= mainIface->gameState->player->stepZ;
    }
    rec->workA -= ( rec->workC >> 4 ) * rec->workF;
    rec->workC--;
    rec->workG += rec->workD;
    rec->y -= rec->workG >> 4;
    rec->workG &= 0xF;
    rec->anim->pos.vx = rec->workA - 160;
    rec->anim->pos.vy = rec->y - 120;
    if ( rec->y < -32 ) {
        rec->id = 0;
    }
}

/*
================
Map_StartTopShade

Start handler: takes the first free record for handler n, with unk_0, workC and workB cleared,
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
            rec->workC = 0;
            rec->workB = 0;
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

Step handler: draws Map_StartTopShade's quad over the whole screen, the top corners at grey workC
/ 16 and the bottom ones black, into entry 1 of the third ordering table; for 64 frames workC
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
    c = rec->workC / 16;
    setRGB0( poly, c, c, c );
    setRGB1( poly, c, c, c );
    setRGB2( poly, 0, 0, 0 );
    setRGB3( poly, 0, 0, 0 );
    setXY4( poly, x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( ot, poly );
    addPrim( ot, &topShadeModes[buf] );
    if ( rec->workB < 64 ) {
        rec->workB++;
        rec->workC += 22;
    }
}

/*
================
Map_StartGreyMap

Start handler: takes the first free record for handler n, without an animation and with workB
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
            rec->workB = 0;
            rec->anim = NULL;
            return;
        }
    }
}

/*
================
Map_StepGreyMap

Fades the map's colour tables towards grey, a quarter of a step a frame, the record's workB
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
        if ( rec->workB > 0 ) {
            rec->workB--;
        }
        if ( rec->workB == 0 ) {
            done = 1;
            rec->id = 0;
        }
    } else {
        if ( rec->workB < 60 ) {
            rec->workB++;
        }
        if ( rec->workB == 60 ) {
            done = 1;
        }
    }
    step = rec->workB >> 2;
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

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F040);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F088);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F08C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F0C0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F0C4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F10C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F110);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F2F4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F2F8);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F41C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F420);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F944);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F948);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F9E0);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8014F9E4);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156514);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156518);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8015651C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156520);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156554);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156558);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_8015655C);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156574);

INCLUDE_RODATA("asm/cdstg002/nonmatchings/map_002_surf_village", D_80156578);
