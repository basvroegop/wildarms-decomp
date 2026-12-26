// largemap.c -- the large map of a room: the one the party is in, on its button (minimap.c), or one chosen from all of them (maprooms.c)
//
// It shows the part of the room that has been seen, or all of it: how far the rest goes is not told either. A small room gets more dots
// for a tile, a large one fewer; one for which even the fewest are too many is moved about with the cross.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplabels.h"
#include "mapshops.h"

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

viewRoom_t LargeMap_PartOf( const viewRoom_t *room, const mapDrawing_t *how )
{
    viewRoom_t  part = { room->x1, room->z1, room->x0, room->z0 };
    int         x, z, at;

    if ( !how->seen || how->whole ) {
        return *room;
    }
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

// The first row of the map: it is in the middle of what a legend leaves.
static int TopOf( const mapPage_t *page, const mapDrawing_t *to )
{
    return ( page->h - page->below - to->h ) / 2;
}

// Beside the marks as far as the picture goes; where the map moves, as far as its margins.
static labelSpace_t LabelSpace( const mapPage_t *page, const mapDrawing_t *to, int allW, int allH, int hasLine )
{
    int             by = page->by, beside = ( MARGIN - 2 ) * by, left = ( page->w - to->w ) / 2, top = TopOf( page, to );
    labelSpace_t    space = { -beside, -beside, allW + beside, allH + beside };

    if ( allW <= to->w ) {
        space.x0 = 2 * by - left;
        space.x1 = page->w - 2 * by - left;
    }
    if ( allH <= to->h ) {
        space.z0 = ( mapCount ? MARGIN : 2 ) * by - top;
        space.z1 = ( hasLine ? MapPage_LineTop( page ) : page->h ) - page->below - 2 * by - top;
    }
    return space;
}

typedef struct {
    mapPage_t           *page;
    const mapDrawing_t  *to;
} put_t;

// Rows of the map into the middle of the page.
static void PutRows( const void *on, int who, int from, int end )
{
    const mapDrawing_t  *to = ( (const put_t *)on )->to;
    mapPage_t           *page = ( (const put_t *)on )->page;
    int                 left = ( page->w - to->w ) / 2, top = TopOf( page, to ), x, y;

    for ( y = from; y < end; y++ ) {
        unsigned        *at = &page->dots[( top + y ) * page->w + left];
        const unsigned  *dot = &to->dots[y * to->w];

        for ( x = 0; x < to->w; x++, at++, dot++ ) {
            *at = *dot >> 24 ? MapPage_Over( *dot, *at ) : NO_MAP;
        }
    }
}

// What the buttons do, where there is something to say.
static void WriteLine( mapPage_t *page, int isPartys )
{
    int by = page->by, y = MapPage_LineTop( page ), x = 8 * by;

    MapPage_Line( page );
    x = MapPage_Button( page, x, y, isPartys ? SYMBOL_TRIANGLE : SYMBOL_CIRCLE );
    x = MapPage_Write( page, x, y, "All rooms" ) + 14 * by;
    MapPage_CloseButton( page, x, y );
}

// The leader is in the middle; of a room the party is not in, its own middle is.
static void Begin( mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part, int isPartys, int allW, int allH )
{
    int x = isPartys ? ( view->leaderX - part->x0 * 16 ) * to->size / 16 : allW / 2;
    int z = isPartys ? ( view->leaderZ - part->z0 * 16 ) * to->size / 16 : allH / 2;

    to->left = LargeMap_First( x, to->w, allW );
    to->top = LargeMap_First( z, to->h, allH );
}

pageEnd_t LargeMap_ShowRoom( mapPage_t *page, const mapView_t *view, const mapDrawing_t *how, int isPartys )
{
    viewRoom_t      part = MapShops_Widen( how, view, &view->bounds, LargeMap_PartOf( &view->bounds, how ) );
    unsigned        services = MapShops_In( how, view, &part );
    int             cols = part.x1 - part.x0, rows = part.z1 - part.z0, tile = TILE_MOST, by = page->by;
    int             hasMore = !isPartys || MapRooms_HasMore( view, how ), below = MapShops_LegendLines( page, services ) * PAGE_LINE * by;
    int             mostW = page->w - 2 * MARGIN * by, mostH = page->h - 2 * MARGIN * by - below, bottom = hasMore ? MapPage_LineTop( page ) : page->h;
    int             allW, allH, isNew = 1, shownLeft = 0, shownTop = 0;
    unsigned        began = Clock_Microseconds();
    mapDrawing_t    to = *how, whole;
    labelSpace_t    space;
    pageEnd_t       end;

    if ( !dots ) {
        dots = malloc( PICTURE_DOTS * sizeof( *dots ) );
    }
    if ( !dots || cols <= 0 || rows <= 0 ) {
        return PAGE_CLOSES;
    }
    while ( tile > TILE_LEAST && ( cols * tile * by > mostW || rows * tile * by > mostH ) ) {
        tile--;
    }
    page->below = below;
    allW = cols * tile * by;
    allH = rows * tile * by;
    to.dots = dots;
    to.size = tile * by;
    to.w = allW < mostW ? allW : mostW;
    to.h = allH < mostH ? allH : mostH;
    to.mark = ( tile > 5 ? 6 : 4 ) * by;
    to.line = to.symbol = by;
    Begin( &to, view, &part, isPartys, allW, allH );
    if ( mapContents ) {
        whole = to;
        whole.left = whole.top = 0;
        space = LabelSpace( page, &to, allW, allH, hasMore );
        MapLabels_Place( &whole, view, &part, &space, by );
    }
    page->uses = BUTTON_CIRCLE | BUTTON_CROSS | ( hasMore ? BUTTON_TRIANGLE : 0 );
    do {
        if ( isNew || to.left != shownLeft || to.top != shownTop ) {        // else the page has it already
            MapDraw( &to, view, &part );
            MapPage_Clear( page );
            Rows_Do( PutRows, &(put_t){ page, &to }, to.h, 32 );
            if ( mapContents ) {
                space = (labelSpace_t){ to.left, to.top, to.left + to.w, to.top + to.h };
                MapLabels_Draw( page->dots, page->w, page->h, ( page->w - to.w ) / 2 - to.left, TopOf( page, &to ) - to.top, &space );
            }
            if ( hasMore ) {
                WriteLine( page, isPartys );
            }
            if ( below ) {
                MapShops_Legend( page, services, hasMore ? page->h - PAGE_LINE * by : page->h );
            }
            MapPage_Counters( page, MARGIN * by );
            MapPage_Arrows( page, bottom - below, to.left > 0, to.left + to.w < allW, to.top > 0,
                            to.top + to.h < allH, mapContents ? MapLabels_Covers : NULL );
            shownLeft = to.left;
            shownTop = to.top;
        }
        if ( isNew ) {
            Log_Print( LOG_SYS, "map: shows room %d, %d x %d tiles at %d dots, in %d us", view->room, cols, rows, to.size,
                       (int)( Clock_Microseconds() - began ) );
            isNew = 0;
        }
        end = MapPage_Show( page );
        if ( end == PAGE_STAYS && page->pressed & ( BUTTON_CIRCLE | BUTTON_CROSS ) ) {
            end = PAGE_BACK;
        } else if ( end == PAGE_STAYS && page->pressed & BUTTON_TRIANGLE && hasMore ) {
            end = isPartys ? PAGE_ON : PAGE_BACK;
        }
        to.left += ( !!( page->held & BUTTON_RIGHT ) - !!( page->held & BUTTON_LEFT ) ) * MOVE_BY * by;
        to.top += ( !!( page->held & BUTTON_DOWN ) - !!( page->held & BUTTON_UP ) ) * MOVE_BY * by;
        to.left = LargeMap_First( to.left + to.w / 2, to.w, allW );
        to.top = LargeMap_First( to.top + to.h / 2, to.h, allH );
    } while ( end == PAGE_STAYS );
    return end;
}

// The party's room first: it is what the player wants most often. From there it is one press to all of them.
void LargeMap_Run( const mapView_t *view, const mapDrawing_t *how )
{
    mapPage_t   page;
    pageEnd_t   end;

    if ( !MapPage_Open( &page ) ) {
        return;
    }
    do {
        end = LargeMap_ShowRoom( &page, view, how, 1 );
        if ( end != PAGE_ON ) {
            break;
        }
        end = MapRooms_Show( &page, view, how );
    } while ( end == PAGE_BACK );
    MapPage_Close( end );
}
