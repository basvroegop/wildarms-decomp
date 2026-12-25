// strips.c -- the strips above and below the field: the rows of tiles that the game does not draw there (option "Black strips")
//
// The game's picture has 240 rows, and the game draws the field into 224 of them: 14 rows of tiles, one more while it stands
// between two. What lies above and below was hidden by a television and is black. Figures and effects are drawn there
// too and only cut off (port/psyq/wide.c no longer does), so nothing but the tiles is missing. They are made here, by the game's
// own functions, which can be told where in the map to begin and how many rows to draw.
//
// A row of tiles must lie under the figures and over other tiles just as its neighbours do, so it goes into the game's own list, at the
// places where Fld_AddLayers and Fld_AddQuadLists put theirs. The console's picture never has them (Strips_Has), and once the
// list is drawn they are taken out again: the game's memory is what it is without them.
//
// Every room is at least 240 dots high, so there is always something to draw; sides.c says which rows of the room are seen.
#include "common.h"
#include "main/main.h"
#include <inline_c.h>
#include "../psyq/wide.h"
#include "sides.h"

#define LAST_GRID_COLS  27              // of the largest grid, a flight's
#define MORE_ROWS       4               // on each side, at most: the picture may have been moved by "Screen" and may shake
#define FLIGHT_ROWS     24
#define MOST            1200            // tiles: of a flight, or of the rows of two layers for a picture and its two sides
#define PLACES          64

extern int      sidesRunning;           // port/sys/stage.c

static POLY_FT4 stripTiles[MOST];
static struct {
    u8  table;                          // of main()'s five
    s16 entry;
} spots[MOST];
static s32      tileCount, linked;      // those before "linked" are in a list

static u_long   *places[PLACES];        // entries of the game's own list that have some
static s32      inPlace[PLACES];        // how many
static s32      placeCount;

static DVECTOR  points[( FLIGHT_ROWS + 2 ) * LAST_GRID_COLS];

/* ===== Taking over what the game has drawn ===== */

static void Take( const POLY_FT4 *prim, s32 table, s32 entry, s32 size )
{
    POLY_FT4 *to;

    if ( tileCount == MOST || entry < 0 || entry >= 0x200 ) {
        return;
    }
    to = &stripTiles[tileCount];
    *to = *prim;
    if ( size == 15 ) {                 // the edge of a tile in a view that is turned or nearer (Fld_DrawLayer)
        to->u1 = to->u3 = to->u0 + 15;
        to->v2 = to->v3 = to->v0 + 15;
    }
    spots[tileCount].table = table;
    spots[tileCount++].entry = entry;
}

// The tiles that layer n of the pools has for picture buf, from quad "first" on, to the places that Fld_AddLayers and
// Fld_AddQuadLists give them. Rows for a window of the field have a depth that is "over" larger.
static void TakeAll( const fldLayer_t *rec, s32 i, s32 n, s32 buf, s32 first, s32 over, s32 size )
{
    s32 j, table = rec->otPair * 2;

    for ( j = 0; j < layerTileCounts[n][buf]; j++ ) {
        Take( &layerTilePrims[buf][0][layerTileStarts[n][buf] + j],
              table + ( layerTileFlags[buf][0][layerTileStarts[n][buf] + j] != 0 ), 0x1F9, size );
    }
    for ( j = 0; j < layerGlowCounts[n][buf]; j++ ) {
        Take( &layerGlowPrims[buf][0][layerGlowStarts[n][buf] + j],
              table + ( layerGlowFlags[buf][0][layerGlowStarts[n][buf] + j] != 0 ), 1, size );
    }
    for ( j = 0; j < layerUpperCounts[n][buf]; j++ ) {
        s32 flag = layerUpperFlags[buf][0][layerUpperStarts[n][buf] + j];

        Take( &layerUpperPrims[buf][0][layerUpperStarts[n][buf] + j], table + ( ( flag & 0x7F ) != 0 ), flag & 0x80 ? 0x1F8 : 2, size );
    }
    for ( j = first; j < layerQuadCounts[n][buf]; j++ ) {
        const POLY_FT4  *prim = &quadLists[n].quads[j].poly[buf];
        s32             isFlipped = quadLists[n].depths[j] - over != 0x1C0 - prim->y2;

        Take( prim, i * 2 + isFlipped, 0x1C0 - prim->y2, size );
    }
}

// All the quads of a list, to the places that Fld_AddQuadLists gives them. None is in a window of the field.
void Strips_TakeQuads( s32 n, s32 buf )
{
    s32 j;

    for ( j = 0; j < quadLists[n].count; j++ ) {
        const POLY_FT4  *prim = &quadLists[n].quads[j].poly[buf];
        s32             depth = quadLists[n].depths[j];

        if ( depth >= 0 ) {
            Take( prim, n * 2 + ( depth >= 0x200 ), depth & 0x1FF, 16 );
        } else if ( depth == -2 ) {
            Take( prim, 4, 3, 16 );
        } else if ( depth == -3 || depth == -4 ) {
            Take( prim, 4, 12 + depth, 16 );
        }
    }
}

/* ===== Drawing rows ===== */

// The screen points of the grid's lines from "line" on, which may be before its first or behind its last (Fld_ProjectLayer).
static void Project( const fldLayer_t *rec, s32 line, s32 lines )
{
    DVECTOR *to = points;
    SVECTOR v;
    s32     row, col;

    v.vz = 0;
    for ( row = line; row < line + lines; row++ ) {
        v.vy = -viewH / 2 - rec->fineY + row * 16;
        v.vx = -viewW / 2 - rec->fineX;
        for ( col = 0; col < gridCols; col++, to++, v.vx += 16 ) {
            gte_ldv0( &v );
            gte_rtps();
            gte_stsxy( to );
        }
    }
}

// How far up (side -1) or down the line reaches least: a tile beyond it may still be seen when this is within the picture.
static s32 Reach( const fldLayer_t *rec, s32 line, s32 side )
{
    s32 least, most;

    Project( rec, line, 1 );
    least = points[0].vy < points[gridCols - 1].vy ? points[0].vy : points[gridCols - 1].vy;
    most = points[0].vy > points[gridCols - 1].vy ? points[0].vy : points[gridCols - 1].vy;
    return side < 0 ? most : least;
}

static s32 Repeats( const fldLayer_t *rec )
{
    return rec != gameState.player->layer && rec->wrapY;
}

// Rows "row" to row + rows - 1 of the layer, counted from the first one the game draws.
static void DrawRows( fldLayer_t *rec, s32 i, s32 buf, s32 row, s32 rows )
{
    fldLayer_t  usual = *rec;
    fldWindow_t window = fldWindows[0];
    s32         spare = !buf, n = worldMode ? i : 1, first = layerQuadCounts[n][buf], usualRows = gridRows;

    Project( rec, row, rows + 1 );
    rec->gridXY = points;
    // into the pools of the other picture, which is not being made now
    layerTileStarts[n][spare] = layerUpperStarts[n][spare] = layerGlowStarts[n][spare] = 0;
    layerTileCounts[n][spare] = layerUpperCounts[n][spare] = layerGlowCounts[n][spare] = 0;
    layerQuadCounts[n][spare] = first;
    if ( worldMode ) {
        rec->tileY = ( rec->tileY + row ) & 0xFF;
        gridRows = rows;
        Fld_DrawWorldLayer( rec, spare, i );
        gridRows = usualRows;
        TakeAll( rec, i, n, spare, first, 0, 16 );
    } else {
        s32 isGlowing = areaGlow != 0, start = ( scrollBounds[1] + rec->srcY ) / 16;

        // as a window of the field that is as wide as the picture: these can have any number of rows
        rec->flags = ( rec->flags & ~LAYERF_WINDOWS ) | LAYERF_WINDOW0;
        fldWindows[0].tileX = rec->tileX;
        fldWindows[0].tileZ = rec->tileY + row;
        if ( Repeats( rec ) && fldWindows[0].tileZ < start ) {
            fldWindows[0].tileZ += rec->wrapY - start;
        }
        fldWindows[0].w = drawCols;
        fldWindows[0].h = rows;
        if ( isGlowing ) {
            Fld_DrawLayerGlow( rec, spare, 1 );
        } else {
            Fld_DrawLayer( rec, spare, 1 );
        }
        fldWindows[0] = window;
        TakeAll( rec, i, n, spare, first, isGlowing ? 0x400 : 0x800, Gfx_IsViewMoved( rec->view ) ? 15 : 16 );
    }
    *rec = usual;
}

// Whether the map has that row for the layer: those of the room, of which a layer that repeats has all.
static s32 HasRow( const fldLayer_t *rec, s32 row )
{
    s32 y = rec->tileY + row;

    return worldMode || Repeats( rec )
           || ( y >= ( scrollBounds[1] + rec->srcY ) >> 4 && y < ( scrollBounds[3] + rec->srcY ) >> 4 );
}

// The tiles of a flight that the game leaves out and that touch the strips. It has a list of those in its picture.
static void DrawFlight( fldLayer_t *rec, s32 i, s32 buf, s32 rise )
{
    static u8       mask[FLIGHT_ROWS * LAST_GRID_COLS];
    const u8        *usual = fldMap.flightMask;
    const DVECTOR   *p = rec->gridXY;
    s32             row, col, k, spare = !buf, first = layerQuadCounts[i][buf];

    for ( row = 0; row < gridRows && row < FLIGHT_ROWS; row++ ) {
        for ( col = 0; col < drawCols; col++ ) {
            s32 least = 0x7FFF, most = -0x8000, x0 = 0x7FFF, x1 = -0x8000;

            for ( k = 0; k < 4; k++ ) {
                const DVECTOR *q = &p[( row + k / 2 ) * gridCols + col + k % 2];

                least = q->vy < least ? q->vy : least;
                most = q->vy > most ? q->vy : most;
                x0 = q->vx < x0 ? q->vx : x0;
                x1 = q->vx > x1 ? q->vx : x1;
            }
            mask[row * drawCols + col] = !usual[row * drawCols + col] && x1 >= 0 && x0 < PICTURE_W && most >= rise && least < rise + PICTURE_H;
        }
    }
    layerTileStarts[i][spare] = layerUpperStarts[i][spare] = layerGlowStarts[i][spare] = 0;
    layerTileCounts[i][spare] = layerUpperCounts[i][spare] = layerGlowCounts[i][spare] = 0;
    layerQuadCounts[i][spare] = first;
    fldMap.flightMask = mask;
    Fld_DrawWorldLayer( rec, spare, i );
    fldMap.flightMask = (u8 *)usual;
    TakeAll( rec, i, i, spare, first, 0, 16 );
}

// For a layer that has just been drawn, with its view still set: what its rows leave free of the picture's, rise to rise + 239 as the
// console counts them. It writes into the game's memory, which the caller puts back.
void Strips_DrawLayer( fldLayer_t *rec, s32 i, s32 buf, s32 rise )
{
    s32 drawn = worldMode ? gridRows : rec->fineY ? FLD_VIEW_ROWS + 1 : FLD_VIEW_ROWS, above, below;

    if ( worldMode & WORLDF_FLYING ) {
        if ( fldMap.flightMask != NULL && !sidesRunning ) {
            DrawFlight( rec, i, buf, rise );
        }
        return;
    }
    for ( above = 0; above < MORE_ROWS && HasRow( rec, -above - 1 ) && Reach( rec, -above, -1 ) > rise; above++ ) {
    }
    for ( below = 0; below < MORE_ROWS && HasRow( rec, drawn + below ) && Reach( rec, drawn + below, 1 ) < rise + PICTURE_H; below++ ) {
    }
    if ( above > 0 ) {
        DrawRows( rec, i, buf, -above, above );
    }
    if ( below > 0 ) {
        DrawRows( rec, i, buf, drawn, below );
    }
}

/* ===== In the list ===== */

static s32 LinkAt( u_long *place, POLY_FT4 *prim, s32 isGames )
{
    s32 i;

    if ( isGames ) {
        for ( i = placeCount - 1; i >= 0 && places[i] != place; i-- ) {
        }
        if ( i < 0 ) {
            if ( placeCount == PLACES ) {
                return 0;
            }
            i = placeCount++;
            places[i] = place;
            inPlace[i] = 0;
        }
        inPlace[i]++;
    }
    addPrim( place, prim );
    return 1;
}

// Into the tables ot, which are the game's own (isGames) or a strip's at the side.
void Strips_Link( u_long **ot, s32 isGames )
{
    for ( ; linked < tileCount; linked++ ) {
        LinkAt( &ot[spots[linked].table][spots[linked].entry], &stripTiles[linked], isGames );
    }
}

void *Strips_New( u_long *entry )
{
    if ( tileCount == MOST || !LinkAt( entry, &stripTiles[tileCount], 1 ) ) {
        return NULL;
    }
    linked = ++tileCount;
    return &stripTiles[tileCount - 1];
}

int Strips_Has( const unsigned long *word )
{
    return word >= (const unsigned long *)stripTiles && word < (const unsigned long *)( stripTiles + MOST );
}

// Once the list is drawn. Among those of such a place may be primitives of the game's.
void Strips_TakeOut( void )
{
    s32 i;

    for ( i = 0; i < placeCount; i++ ) {
        u_long *tag = places[i];

        while ( inPlace[i] > 0 && ( *tag & 0xFFFFFF ) != 0xFFFFFF ) {
            u_long next = *tag & 0xFFFFFF;

            if ( Strips_Has( (u_long *)next ) ) {
                *tag = ( *tag & 0xFF000000 ) | ( *(u_long *)next & 0xFFFFFF );
                inPlace[i]--;
            } else {
                tag = (u_long *)( next < 0x200000 ? next | 0x80000000 : next );
            }
        }
    }
    placeCount = tileCount = linked = 0;
}

// The list is gone, and another one is in its place (port/sys/state.c).
void Strips_Forget( void )
{
    placeCount = tileCount = linked = 0;
}
