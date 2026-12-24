// largemap.c -- the large map of the room the party is in, on Select (minimap.c)
//
// It shows the part of the room that has been seen, or all of it: how far the rest goes is not told either. A small room gets more dots
// for a tile, a large one fewer; one for which even the fewest are too many is moved about with the cross.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplabels.h"
#include "mappage.h"

#define MARGIN          16                      // of the console's dots, on every side
#define TILE_MOST       8                       // for a small room; a larger one gets fewer, but no less than
#define TILE_LEAST      3                       // these: then the map moves
#define MOVE_BY         3                       // in a frame
#define NO_MAP          0x101018                // where the room has nothing, or it has not been seen

static unsigned     *dots;                      // of the map, PICTURE_DOTS

int LargeMap_First( int middle, int size, int all )
{
    int first = middle - size / 2;

    return first > all - size ? all - size : first < 0 ? 0 : first;
}

static viewRoom_t SeenPart( const mapView_t *view, const mapDrawing_t *how )
{
    const viewRoom_t    *room = &view->bounds;
    viewRoom_t          part = { room->x1, room->z1, room->x0, room->z0 };
    int                 x, z, at;

    for ( z = room->z0; z < room->z1; z++ ) {
        for ( x = room->x0; x < room->x1; x++ ) {
            at = z * how->seenCols + x;
            if ( how->seen[at >> 3] >> ( at & 7 ) & 1 ) {
                part.x0 = x < part.x0 ? x : part.x0;
                part.z0 = z < part.z0 ? z : part.z0;
                part.x1 = x >= part.x1 ? x + 1 : part.x1;
                part.z1 = z >= part.z1 ? z + 1 : part.z1;
            }
        }
    }
    return part;
}

// Beside the marks as far as the picture goes; where the map moves, as far as its margins.
static labelSpace_t LabelSpace( const mapPage_t *page, const mapDrawing_t *to, int allW, int allH )
{
    int             by = page->by, beside = ( MARGIN - 2 ) * by, left = ( page->w - to->w ) / 2, top = ( page->h - to->h ) / 2;
    labelSpace_t    space = { -beside, -beside, allW + beside, allH + beside };

    if ( allW <= to->w ) {
        space.x0 = 2 * by - left;
        space.x1 = page->w - 2 * by - left;
    }
    if ( allH <= to->h ) {
        space.z0 = ( mapCount ? MARGIN : 2 ) * by - top;
        space.z1 = page->h - 2 * by - top;
    }
    return space;
}

// The map into the middle of the page.
static void PutMap( mapPage_t *page, const mapDrawing_t *to )
{
    int left = ( page->w - to->w ) / 2, top = ( page->h - to->h ) / 2, x, y;

    for ( y = 0; y < to->h; y++ ) {
        unsigned        *at = &page->dots[( top + y ) * page->w + left];
        const unsigned  *dot = &to->dots[y * to->w];

        for ( x = 0; x < to->w; x++, at++, dot++ ) {
            *at = *dot >> 24 ? MapPage_Over( *dot, *at ) : NO_MAP;
        }
    }
}

void LargeMap_Run( const mapView_t *view, const mapDrawing_t *how )
{
    viewRoom_t      part = how->seen && !how->whole ? SeenPart( view, how ) : view->bounds;
    int             cols = part.x1 - part.x0, rows = part.z1 - part.z0, tile = TILE_MOST;
    int             allW, allH, mostW, mostH, by;
    mapPage_t       page;
    mapDrawing_t    to = *how, whole;
    labelSpace_t    space;
    pageEnd_t       end;

    if ( !dots ) {
        dots = malloc( PICTURE_DOTS * sizeof( *dots ) );
    }
    if ( !dots || cols <= 0 || rows <= 0 || !MapPage_Open( &page ) ) {
        return;
    }
    by = page.by;
    mostW = page.w - 2 * MARGIN * by;
    mostH = page.h - 2 * MARGIN * by;
    while ( tile > TILE_LEAST && ( cols * tile * by > mostW || rows * tile * by > mostH ) ) {
        tile--;
    }
    allW = cols * tile * by;
    allH = rows * tile * by;
    to.dots = dots;
    to.size = tile * by;
    to.w = allW < mostW ? allW : mostW;
    to.h = allH < mostH ? allH : mostH;
    to.mark = ( tile > 5 ? 6 : 4 ) * by;
    to.line = by;
    to.left = LargeMap_First( ( view->leaderX - part.x0 * 16 ) * to.size / 16, to.w, allW );
    to.top = LargeMap_First( ( view->leaderZ - part.z0 * 16 ) * to.size / 16, to.h, allH );
    if ( mapContents ) {
        whole = to;
        whole.left = whole.top = 0;
        space = LabelSpace( &page, &to, allW, allH );
        MapLabels_Place( &whole, view, &part, &space, by );
    }
    do {
        MapDraw( &to, view, &part );
        MapPage_Clear( &page );
        PutMap( &page, &to );
        if ( mapContents ) {
            space = (labelSpace_t){ to.left, to.top, to.left + to.w, to.top + to.h };
            MapLabels_Draw( page.dots, page.w, page.h, ( page.w - to.w ) / 2 - to.left, ( page.h - to.h ) / 2 - to.top, &space );
        }
        MapPage_Counters( &page, MARGIN * by );
        MapPage_Arrows( &page, page.h, to.left > 0, to.left + to.w < allW, to.top > 0, to.top + to.h < allH );
        end = MapPage_Show( &page );
        if ( page.pressed & ( BUTTON_CIRCLE | BUTTON_CROSS ) && end == PAGE_STAYS ) {
            end = PAGE_CLOSES;
        }
        to.left += ( !!( page.held & BUTTON_RIGHT ) - !!( page.held & BUTTON_LEFT ) ) * MOVE_BY * by;
        to.top += ( !!( page.held & BUTTON_DOWN ) - !!( page.held & BUTTON_UP ) ) * MOVE_BY * by;
        to.left = LargeMap_First( to.left + to.w / 2, to.w, allW );
        to.top = LargeMap_First( to.top + to.h / 2, to.h, allH );
    } while ( end == PAGE_STAYS );
    MapPage_Close( end );
}
