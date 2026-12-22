// map_020_curan_abbey.c -- the program of map 20, Curan Abbey; BIN\CDSTG.BIN entry 20. Boundaries
// and evidence: reports/overlays.md.
// Text at offset 0xD04C of the program, formerly D04C.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg020/map_020_curan_abbey.h"

/*
================
Map_StartSpriteField

Start handler: unless a record already runs handler 1, takes the first 15 free records for handler
n, one per place of fieldSprites (its index in workB, x and y in 16ths in workA and y, its kind
in workF), and sets up both buffers' sprite for each: a semi-transparent POLY_FT4 with the
texture area of its kind
================
*/
void Map_StartSpriteField( s32 n )
{
    progRec_t   *rec;
    POLY_FT4        *poly;
    s32             i;
    s32             count;
    s32             kind;
    s32             buf;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 ) {
            return;
        }
    }
    rec = mapRecs;
    count = 0;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( count >= 15 ) {
            break;
        }
        if ( rec->id == 0 ) {
            rec->id = n;
            rec->anim = NULL;
            rec->workB = count;
            rec->workA = fieldSprites[count].x << 4;
            rec->y = fieldSprites[count].y << 4;
            kind = fieldSprites[count].kind;
            rec->workF = kind;
            // RULE-EXCEPTION: R31, setPolyFT4 stores the length alone (sb); retail writes the
            // whole tag word, length 9 and no link, then code 0x2D
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &fieldSpritePrims[buf][count];
                poly->tag = 9 << 24;
                setcode( poly, 0x2D );
                poly->tpage = getTPage( 0, 1, 896, 0 );
                poly->clut = getClut( 0, 489 );
                setUV4( poly,
                        fieldSpriteAreas[kind].x, fieldSpriteAreas[kind].y,
                        fieldSpriteAreas[kind].x + fieldSpriteAreas[kind].w,
                        fieldSpriteAreas[kind].y,
                        fieldSpriteAreas[kind].x,
                        fieldSpriteAreas[kind].y + fieldSpriteAreas[kind].h,
                        fieldSpriteAreas[kind].x + fieldSpriteAreas[kind].w,
                        fieldSpriteAreas[kind].y + fieldSpriteAreas[kind].h );
            }
            count++;
        }
    }
}

INCLUDE_ASM("asm/cdstg020/nonmatchings/map_020_curan_abbey", Map_StepSpriteField);

#ifdef NON_MATCHING
/*
================
Map_StepSpriteField

Step handler of Map_StartSpriteField's records: the record's sprite, at its place in 16ths less
(128, 64) from the view's origin, into entry 511 of the first ordering table; unless the menu or
RUNF_ACTORS_HELD is on, the place then moves against the player's step (times 16, plus 4) and
wraps around at 0x1C00 by 0x1400. A record with a negative id ends

Parked: the constant association is solved (div - 128 + x keeps x - 128 together, workA - 4 -
step * 16 keeps step * 16 + 4; the old draft's locals and interface copy are gone); one
register choice is left: retail loads kind right after workB into the register it shifts in
place (t0, before x and y), this source later into another, which costs a delay slot (the same
in cdstg003's twin Map_StepSpriteField). Declaration orders and kind first were compiled
Lane 105: kind's register follows the evaluation order of x1, not kind's statement: retail
loads w (kind * 8) after x1's division, so the sum came first; with w first (w + ( ... )), the
draft's, GCC gives kind v1 and the load sits late. 54 term orders of x1 compiled: sum-first
spellings give kind t0 (retail's x and y registers too) but fold reassociates the sum (x - 128
no longer shared); the closest, x + ( rec->workA / 16 - 128 ) + w, is one operand order off
(not adopted: not a spelling anyone writes beside x0's). setXYWH (any x0 spelling): worse.
Permuter (control, from that state): exact only with a ( long long ) cast on x1's division
(Section F, not taken)
Lane 142: as in cdstg003's
================
*/
void Map_StepSpriteField( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    POLY_FT4    *poly;
    s32         x;
    s32         y;
    s32         kind;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( rec->id < 0 ) {
        rec->id = 0;
        return;
    }
    poly = &fieldSpritePrims[buf][rec->workB];
    kind = rec->workF;
    setXY4( poly,
            rec->workA / 16 - 128 + x, rec->y / 16 - 64 + y,
            fieldSpriteAreas[kind].w + ( rec->workA / 16 - 128 + x ), rec->y / 16 - 64 + y,
            rec->workA / 16 - 128 + x, fieldSpriteAreas[kind].h + ( rec->y / 16 - 64 + y ),
            fieldSpriteAreas[kind].w + ( rec->workA / 16 - 128 + x ),
            fieldSpriteAreas[kind].h + ( rec->y / 16 - 64 + y ) );
    addPrim( ot, poly );
    if ( mainIface->runFlags & ( RUNF_ACTORS_HELD | RUNF_MENU ) ) {
        return;
    }
    rec->workA = rec->workA - 4 - mainIface->gameState->player->stepX * 16;
    rec->y = rec->y - 4 - mainIface->gameState->player->stepZ * 16;
    if ( rec->workA > 0x1C00 ) {
        rec->workA -= 0x1C00;
    }
    if ( rec->workA < 0 ) {
        rec->workA += 0x1C00;
    }
    if ( rec->y > 0x1400 ) {
        rec->y -= 0x1400;
    }
    if ( rec->y < 0 ) {
        rec->y += 0x1400;
    }
}
#endif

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
/ 16 and the bottom ones black, into entry 1 of the fourth ordering table; for 64 frames workC
goes up by 22 a frame (cdstg002's Map_StepTopShade with another table)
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
    ot = &arg->ot[3][1];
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
    { Map_StartSpriteField, Map_StepSpriteField },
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
Map_PlaceCecilia

For a script: puts Cecilia (character 2) at a place on map 0, facing down
================
*/
void Map_PlaceCecilia( void )
{
    mainIface->gameState->charMaps[2] = 0;
    mainIface->gameState->places[2].body.x = 0x528;
    mainIface->gameState->places[2].body.z = 0x680;
    mainIface->gameState->places[2].body.dir = 0xC;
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

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F040);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F088);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F08C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F22C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F230);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F248);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F24C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F580);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F584);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F6C0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8014F6C4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_801502DC);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_801502E0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_80150438);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_801582E0);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_801582E4);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_801582E8);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_801582EC);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_80158370);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_80158374);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_80158378);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_8015838C);

INCLUDE_RODATA("asm/cdstg020/nonmatchings/map_020_curan_abbey", D_80158390);
