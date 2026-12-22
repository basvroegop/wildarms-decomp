// map_123_arctica_castle.c -- the program of map 123, Arctica Castle; BIN\CDSTG.BIN entry 123.
// Boundaries and evidence: reports/overlays.md.
// Text at offset 0xC158 of the program, formerly C158.c; the file name is invented (R7).

#include "common.h"
#include <abs.h>
#include "cdstg123/map_123_arctica_castle.h"

// the map data (main reads it through the descriptor at its start); the literals of the C
// functions follow it in .rodata

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F040);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F088);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F08C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F0A0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F0A4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F314);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F318);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F31C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F3C0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F3C4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F500);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014F504);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014FC0C);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014FC10);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_8014FCD8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801527B8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801527BC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801527C0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801527C4);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_80152820);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_80152824);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_80152884);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_80152894);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801528B0);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801528CC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801528DC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801528EC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801529D8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801529DC);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801529F8);

INCLUDE_RODATA("asm/cdstg123/nonmatchings/map_123_arctica_castle", D_801529FC);


/*
================
Map_ReleaseActors

Every actor of kind 0x42: is let go (held 0)
================
*/
void Map_ReleaseActors( void )
{
    s32 i;

    for ( i = 0; i < mainIface->actorCount; i++ ) {
        if ( mainIface->actors[i].def->kind == 0x42 ) {
            mainIface->actors[i].held = 0;
        }
    }
}

/*
================
Map_StartColumnScroll

Start handler: unless a record already runs handler 1, takes the first free record for handler n
(y 0x200, workA and workB cleared, workF 2), and sets up both buffers' 20 sprites (32 x 160,
each with the texture area and window of its kind, by column % 10: columnKinds), their draw mode,
and a texture window of the whole page after them
================
*/
void Map_StartColumnScroll( s32 n )
{
    RECT            tw[7] = { { 0, 0, 256, 32 }, { 0, 0, 256, 32 }, { 0, 32, 256, 32 },
                              { 0, 32, 256, 32 }, { 0, 0, 256, 32 }, { 0, 0, 256, 32 },
                              { 0, 0, 256, 256 } };
    progRec_t   *rec;
    SPRT            *sprt;
    s32             i;
    s32             buf;
    s32             j;
    s32             kind;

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
            rec->y = 0x200;
            rec->workA = 0;
            rec->workB = 0;
            rec->workF = 2;
            // RULE-EXCEPTION: R31, setSprt and setSemiTrans( sprt, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 4 and no link,
            // and code 0x65 once
            for ( buf = 0; buf < 2; buf++ ) {
                for ( j = 0; j < 20; j++ ) {
                    sprt = &columnSprites[buf][j];
                    sprt->tag = 4 << 24;
                    setcode( sprt, 0x65 );
                    sprt->clut = getClut( 0, 486 );
                    kind = columnKinds[j % 10];
                    setUV0( sprt, columnKindAreas[kind].x, columnKindAreas[kind].y );
                    setWH( sprt, 32, 160 );
                    setStgTexWindow( &columnWindows[buf][j], &tw[kind] );
                }
                setStgDrawMode( &columnModes[buf], 0, 1, getTPage( 1, 1, 704, 0 ) );
                setStgTexWindow( &columnPages[buf], &tw[6] );
            }
            return;
        }
    }
}

/*
================
Map_RunColumnScroll

For a script: sets the running Map_StartColumnScroll effect off (workF 1: it speeds up, runs and
slows down again)
================
*/
void Map_RunColumnScroll( void )
{
    progRec_t   *rec;
    s32             i;

    rec = mapRecs;
    for ( i = 0; i < 32; i++, rec++ ) {
        if ( rec->id == 1 || rec->id == 2 ) {
            rec->workF = 1;
            return;
        }
    }
}

/*
================
Map_StepColumnScroll

Step handler of Map_StartColumnScroll's record: unless a battle or a screen is on, adds to
ordering table 0 (entry 511) the buffer's page window, then the 20 sprites with their texture
windows (two rows of ten, 32 apart, the rows 160 apart from y / 16 - 32 up, moved with the
screen offset and the view's shake), and the draw mode. y scrolls by the speed workA (down
while the id is 1, else up) and wraps in 0..0x200. With workF 1 the speed goes up by one every 4
frames to 32, then workF goes to 0 with workB -300; with workF 0, once workB is past 0, it
goes down by one every 8 frames
================
*/
void Map_StepColumnScroll( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long      *ot;
    SPRT        *sprt;
    s32         x;
    s32         y;
    s32         shakex;
    s32         shakey;
    s32         top;
    s32         j;

    ot = &arg->ot[0][511];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    shakex = mainIface->motion->offsets[mainIface->motion->shakeX.half.step];
    shakey = mainIface->motion->offsets[mainIface->motion->shakeY.half.step];
    top = rec->y / 16;
    addPrim( ot, &columnPages[buf] );
    for ( j = 0; j < 20; j++ ) {
        sprt = &columnSprites[buf][j];
        setXY0( sprt, j % 10 * 32 + x + shakex, top + ( j / 10 * 160 - 32 ) + y + shakey );
        addPrim( ot, sprt );
        addPrim( ot, &columnWindows[buf][j] );
    }
    addPrim( ot, &columnModes[buf] );
    if ( rec->id == 1 ) {
        rec->y -= rec->workA;
        if ( rec->y / 16 <= 0 ) {
            rec->y += 0x200;
        }
    } else {
        rec->y += rec->workA;
        if ( rec->y / 16 >= 32 ) {
            rec->y -= 0x200;
        }
    }
    if ( rec->workF == 0 ) {
        if ( rec->workA == 0 ) {
            return;
        }
        if ( ++rec->workB < 0 ) {
            return;
        }
        if ( rec->workB & 7 ) {
            return;
        }
        rec->workA--;
    } else if ( rec->workF == 1 ) {
        if ( rec->workA != 32 ) {
            if ( ( ++rec->workB & 3 ) == 0 ) {
                rec->workA++;
            }
        } else {
            rec->workF = 0;
            rec->workB = -300;
        }
    }
}

/*
================
Map_StartBottomShade

Start handler: takes the first free record for handler n and sets up both buffers' screen quad
(semi-transparent, black at the top to grey 56 at the bottom) and its draw mode
================
*/
void Map_StartBottomShade( s32 n )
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
            // RULE-EXCEPTION: R31, setPolyG4 and setSemiTrans( poly, 1 ) store the length alone
            // (sb) and the code twice; retail writes the whole tag word, length 8 and no link,
            // and code 0x3A once
            for ( buf = 0; buf < 2; buf++ ) {
                poly = &bottomShades[buf];
                poly->tag = 8 << 24;
                setcode( poly, 0x3A );
                setRGB0( poly, 0, 0, 0 );
                setRGB1( poly, 0, 0, 0 );
                setRGB2( poly, 56, 56, 56 );
                setRGB3( poly, 56, 56, 56 );
                setStgDrawMode( &bottomShadeModes[buf], 0, 1, getTPage( 0, 2, 0, 0 ) );
            }
            return;
        }
    }
}

/*
================
Map_StepBottomShade

Step handler of Map_StartBottomShade's record: unless a battle or a screen is on, adds the screen
quad and its draw mode to entry 1 of the fourth ordering table
================
*/
void Map_StepBottomShade( progRec_t *rec, mapOts_t *arg, s32 buf )
{
    u_long  *ot;
    s32     x;
    s32     y;

    ot = arg->ot[3];
    x = mainIface->settings->screenX;
    y = mainIface->settings->screenY;
    if ( mainIface->runFlags & ( RUNF_BATTLE | RUNF_SCREEN ) ) {
        return;
    }
    setXY4( &bottomShades[buf], x, y, x + 320, y, x, y + 240, x + 320, y + 240 );
    addPrim( &ot[1], &bottomShades[buf] );
    addPrim( &ot[1], &bottomShadeModes[buf] );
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
mapHandler_t mapHandlers[4] = {
    { Map_StartColumnScroll, Map_StepColumnScroll },
    { Map_StartColumnScroll, Map_StepColumnScroll },
    { Map_StartBottomShade, Map_StepBottomShade },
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
