// largemap.c -- the large map of a room: the one the party is in, on its button (minimap.c), or one chosen from all of them (maprooms.c)
//
// It shows the part of the room that has been seen, or all of it: how far the rest goes is not told either. A small room gets more dots
// for a tile, a large one fewer; one for which even the fewest are too many is moved about with the cross.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplabels.h"
#include "maplegend.h"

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

// The first row of the map: it is in the middle, or as far above that as the legend needs.
static int TopOf( const mapPage_t *page, const mapDrawing_t *to )
{
    int middle = ( page->h - to->h ) / 2, most = page->h - MARGIN * page->by - page->below - to->h;

    return middle < most ? middle : most;
}

// Beside the marks as far as the picture goes; where the map moves, as far as its margins.
static labelSpace_t LabelSpace( const mapPage_t *page, const mapDrawing_t *to, int allW, int allH )
{
    int             by = page->by, beside = ( MARGIN - 2 ) * by, left = ( page->w - to->w ) / 2, top = TopOf( page, to );
    labelSpace_t    space = { -beside, -beside, allW + beside, allH + beside };

    if ( allW <= to->w ) {
        space.x0 = 2 * by - left;
        space.x1 = page->w - 2 * by - left;
    }
    if ( allH <= to->h ) {
        space.z0 = ( mapCount ? MARGIN : 2 ) * by - top;
        space.z1 = MapPage_LineTop( page ) - page->below - 2 * by - top;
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

static int symbolsLeft, symbolsTop;             // where the map lies on the page: its symbols know only their places on it

static int IsCovered( int x0, int y0, int x1, int y1 )
{
    return ( mapContents && MapLabels_Covers( x0, y0, x1, y1 ) )
           || ( mapShops != MAPSHOPS_OFF && MapShops_Covers( x0 - symbolsLeft, y0 - symbolsTop, x1 - symbolsLeft, y1 - symbolsTop ) );
}

static void WriteLine( mapPage_t *page, int isPartys, int hasMore )
{
    int by = page->by, y = MapPage_LineTop( page ), x = 8 * by;

    MapPage_Line( page );
    if ( hasMore ) {
        x = MapPage_Button( page, x, y, isPartys ? SYMBOL_TRIANGLE : SYMBOL_CIRCLE );
        x = MapPage_Write( page, x, y, "All rooms" ) + 10 * by;
    }
    x = MapLegend_Button( page, x, y ) + 10 * by;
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

// How large the map gets, in the middle of what the margins leave of the page; while the legend is open it takes its part of that. How far it
// has to move, too: a sign for that is in the legend only when the map moves with it open.
static void Fit( mapPage_t *page, const viewRoom_t *part, mapDrawing_t *to, unsigned *signs )
{
    int cols = part->x1 - part->x0, rows = part->z1 - part->z0, by = page->by, mostW = page->w - 2 * MARGIN * by, mostH, tile, i;

    *signs |= 1u << SIGN_MORE;
    for ( i = 0; i < 2; i++ ) {
        page->below = MapLegend_Height( page, *signs );
        mostH = page->h - 2 * MARGIN * by - page->below;
        for ( tile = TILE_MOST; tile > TILE_LEAST && ( cols * tile * by > mostW || rows * tile * by > mostH ); tile-- ) {
        }
        if ( cols * tile * by > mostW || rows * tile * by > mostH ) {
            break;
        }
        *signs &= ~( 1u << SIGN_MORE );
    }
    to->size = tile * by;
    to->w = cols * to->size < mostW ? cols * to->size : mostW;
    to->h = rows * to->size < mostH ? rows * to->size : mostH;
    to->mark = ( tile > 5 ? 6 : 4 ) * by;
}

// The map stays where it is when the legend opens, and what lies under that is no longer there. If that is the leader, how far it has to go up,
// most at last; when the legend closes it comes down again.
static int HiddenBy( const mapDrawing_t *to, const mapView_t *view, const viewRoom_t *part, int most )
{
    int z = ( view->leaderZ - part->z0 * 16 ) * to->size / 16 + 2 * to->mark, up = z - ( to->top + to->h );

    up = up > most - to->top ? most - to->top : up;
    return z - 2 * to->mark < to->top || up < 0 ? 0 : up;
}

pageEnd_t LargeMap_ShowRoom( mapPage_t *page, const mapView_t *view, const mapDrawing_t *how, int isPartys )
{
    viewRoom_t      part = MapShops_Widen( how, view, &view->bounds, LargeMap_PartOf( &view->bounds, how ) );
    unsigned        signs = MapLegend_Of( how, view, &part ) | MapLegend_OfCounters() | (unsigned)MapDraw_HasUnseen( how, &part ) << SIGN_FAINT;
    int             cols = part.x1 - part.x0, rows = part.z1 - part.z0, by = page->by, hasMore = !isPartys || MapRooms_HasMore( view, how );
    int             allW = 0, allH = 0, isNew = 1, lifted = 0, shownLeft = 0, shownTop = 0, line = MapPage_LineTop( page );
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
    to.dots = dots;
    to.size = 0;
    to.line = to.symbol = by;
    page->uses = BUTTON_CIRCLE | BUTTON_CROSS | ( hasMore ? BUTTON_TRIANGLE : 0 );
    do {
        if ( isNew ) {                          // it has just opened, or the legend has opened or closed
            int before = to.size, h;

            Fit( page, &part, &to, &signs );
            allW = cols * to.size;
            allH = rows * to.size;
            if ( to.size != before ) {
                h = to.h;                       // as with the legend closed; what it leaves of that comes next
                to.h = allH < page->h - 2 * MARGIN * by ? allH : page->h - 2 * MARGIN * by;
                Begin( &to, view, &part, isPartys, allW, allH );
                to.h = h;
                lifted = 0;
            }
            to.top -= lifted;
            lifted = isPartys && page->below ? HiddenBy( &to, view, &part, allH - to.h ) : 0;
            to.top += lifted;
            to.top = to.top > allH - to.h ? allH - to.h : to.top < 0 ? 0 : to.top;
            if ( mapContents ) {
                whole = to;
                whole.left = whole.top = 0;
                space = LabelSpace( page, &to, allW, allH );
                MapLabels_Place( &whole, view, &part, &space, by );
            }
        }
        if ( isNew || to.left != shownLeft || to.top != shownTop ) {        // else the page has it already
            MapDraw( &to, view, &part );
            MapPage_Clear( page );
            Rows_Do( PutRows, &(put_t){ page, &to }, to.h, 32 );
            if ( mapContents ) {
                space = (labelSpace_t){ to.left, to.top, to.left + to.w, to.top + to.h };
                MapLabels_Draw( page->dots, page->w, page->h, ( page->w - to.w ) / 2 - to.left, TopOf( page, &to ) - to.top, &space );
            }
            WriteLine( page, isPartys, hasMore );
            MapLegend_Draw( page, signs, page->h - PAGE_LINE * by );
            MapPage_Counters( page, MARGIN * by );
            symbolsLeft = ( page->w - to.w ) / 2;
            symbolsTop = TopOf( page, &to );
            MapPage_Arrows( page, line - page->below, to.left > 0, to.left + to.w < allW, to.top > 0,
                            to.top + to.h < allH, IsCovered );
            shownLeft = to.left;
            shownTop = to.top;
        }
        if ( isNew ) {
            Log_Print( LOG_SYS, "map: shows room %d, %d x %d tiles at %d dots, in %d us", view->room, cols, rows, to.size,
                       (int)( Clock_Microseconds() - began ) );
        }
        end = MapPage_Show( page );
        began = Clock_Microseconds();
        isNew = MapLegend_Look( page );
        if ( end == PAGE_STAYS && page->pressed & BUTTON_CIRCLE ) {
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
