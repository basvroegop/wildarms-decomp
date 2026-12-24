// mapworld.c -- the map of the world, over the whole picture: in place of the game's own Magic Map when the large map is on
//
// It opens under the game's conditions: on the world map, for a party that has the Magic Map. That one shows a small picture with a dot
// for each town that the party has been in. This one is drawn from the world's own tiles, as the maps of the rooms are, and can be moved
// and made larger. In the game the first world, Filgaia, goes round at its edges; the map is one sheet and stops there. Triangle brings
// it back to the party.
//
// The names are those that the game shows when the leader stands in a place. A place is known when the game's own map would show it,
// or when the party has been on a map of that name (seen.c). The others are there only with "Rooms on maps" on whole, in grey.
//
// Nothing is drawn again as long as nothing changes. The names find their places once for each size.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplabels.h"
#include "mappage.h"
#include "seen.h"

#define TILE            16                      // dots of the game
#define SIZES           4
#define TOWNS           96
#define NEAR            ( 12 * TILE )           // two places of one name that are no farther apart are one: the gates of a town
#define MOVE_BY         3                       // of the console's dots, in a frame
#define MOVE_FAST       8                       // once the button has been held for
#define FAST_AFTER      20                      // frames
#define FARTHEST        36                      // a name from its place
#define MARK            5
#define BEYOND          0x101018                // the world's edge

static const viewRoom_t *world;                 // its tiles
static int              cols, rows;
static viewTown_t       towns[TOWNS];
static int              townCount;

static int              sizes[SIZES], sizeCount;        // dots of the screen for a tile, the smallest one first
static int              at;                             // the one that is shown
static int              middleX, middleZ;               // the world's place in the middle of the picture, in dots of the game

/* ===== The places ===== */

static int HasName( int map, const char *name )
{
    return !strcmp( MapView_PlaceName( map ), name );
}

// The game's map does not have the caves and towers that the party has been in, seen.c does.
static int IsKnown( const viewTown_t *town )
{
    const char  *name = MapView_PlaceName( town->map );
    int         known[32], count = MapView_ReadKnown( known, 32 ), i;

    for ( i = 0; i < count; i++ ) {
        if ( HasName( known[i], name ) ) {
            return 1;
        }
    }
    for ( i = 0; i < 128; i++ ) {
        if ( Seen_HasBeenOn( i ) && HasName( i, name ) ) {
            return 1;
        }
    }
    return 0;
}

static int IsSamePlace( const viewTown_t *a, const viewTown_t *b )
{
    return abs( a->x - b->x ) < NEAR && abs( a->z - b->z ) < NEAR && HasName( a->map, MapView_PlaceName( b->map ) );
}

// The known ones come first: they are the first to get their names.
static int CompareTowns( const void *a, const void *b )
{
    const viewTown_t *first = a, *second = b;

    return first->isKnown != second->isKnown ? second->isKnown - first->isKnown : first->z != second->z ? first->z - second->z
           : first->x - second->x;
}

static void ReadTowns( void )
{
    int all = MapView_ReadTowns( towns, TOWNS ), known = 0, i, j;

    townCount = 0;
    for ( i = 0; i < all; i++ ) {
        viewTown_t town = towns[i];

        for ( j = 0; j < townCount && !IsSamePlace( &town, &towns[j] ); j++ ) {
        }
        town.isKnown = IsKnown( &town );
        if ( j == townCount && ( town.isKnown || mapRooms ) ) {
            towns[townCount++] = town;
            known += town.isKnown;
        }
    }
    qsort( towns, townCount, sizeof( *towns ), CompareTowns );
    Log_Print( LOG_SYS, "map: the world, %d of its %d places, %d known", townCount, all, known );
}

/* ===== What is shown of it ===== */

static int DotOf( int place )
{
    return place * sizes[at] / TILE;
}

static markKind_t KindOf( const viewTown_t *town )
{
    return town->isKnown ? MARK_TOWN : MARK_UNKNOWN_TOWN;
}

// The picture's first dot on one side of the world, all dots long. It stops at the world's edges, where the middle can be nearer to them:
// so the party is still in the middle after a look at the whole of it.
static int FirstDot( int middle, int shown, int all )
{
    int first = DotOf( middle ) - shown / 2;

    return all <= shown ? ( all - shown ) / 2 : first < 0 ? 0 : first > all - shown ? all - shown : first;
}

// The middle a step further, but not past the last place that shows more of the world.
static int MoveMiddle( int middle, int step, int shown, int all )
{
    int first = shown / 2 * TILE / sizes[at], last = ( all - shown + shown / 2 ) * TILE / sizes[at];

    if ( !step || all <= shown ) {
        return middle;
    }
    middle += step;
    return middle < first ? first : middle > last ? last : middle;
}

static void PlaceNames( const mapView_t *view, int by )
{
    int             allW = cols * sizes[at], allH = rows * sizes[at], i;
    labelSpace_t    space = { 0, 0, allW, allH };

    MapLabels_Begin( by, MARK * by, by, FARTHEST );
    MapLabels_Avoid( DotOf( view->leaderX ), DotOf( view->leaderZ ), 6 * by );
    for ( i = 0; i < townCount; i++ ) {
        MapLabels_Add( MapView_PlaceName( towns[i].map ), DotOf( towns[i].x ), DotOf( towns[i].z ), KindOf( &towns[i] ) );
    }
    MapLabels_Arrange( &space );
}

// There is no room for all names on the whole of Filgaia: only for the one that is nearest to the party.
static int HasRoomForAll( void )
{
    return cols < VIEW_TILES || at > 0;
}

static void DrawNearestName( const mapView_t *view, const mapDrawing_t *to, int by )
{
    labelSpace_t    all = { 0, 0, to->w, to->h };
    int             nearest = 0, least = 0, i;

    MapLabels_Begin( by, MARK * by, by, FARTHEST );
    MapLabels_Avoid( DotOf( view->leaderX ) - to->left, DotOf( view->leaderZ ) - to->top, 6 * by );
    for ( i = 0; i < townCount; i++ ) {
        int x = towns[i].x - view->leaderX, z = towns[i].z - view->leaderZ, far = x * x + z * z;

        MapLabels_Avoid( DotOf( towns[i].x ) - to->left, DotOf( towns[i].z ) - to->top, MARK * by / 2 + by );
        if ( !i || far < least ) {
            nearest = i;
            least = far;
        }
    }
    if ( townCount ) {
        MapLabels_Add( MapView_PlaceName( towns[nearest].map ), DotOf( towns[nearest].x ) - to->left,
                       DotOf( towns[nearest].z ) - to->top, KindOf( &towns[nearest] ) );
        MapLabels_Arrange( &all );
        MapLabels_Draw( to->dots, to->w, to->h, 0, 0, &all );
    }
}

static void Draw( const mapView_t *view, mapDrawing_t *to, int by )
{
    const trail_t   *trail = Trail_Get();
    labelSpace_t    all = { 0, 0, cols * to->size, rows * to->size };
    int             i;

    MapDraw( to, view, world );                 // its mark is 0: the leader comes last, over the names
    for ( i = 0; i < to->w * to->h; i++ ) {
        if ( !( to->dots[i] >> 24 ) ) {
            to->dots[i] = BEYOND;
        }
    }
    to->mark = MARK * by;
    for ( i = 0; i < trail->count && mapTrail; i++ ) {
        const trailStep_t *step = &trail->steps[i];

        if ( step->isMain || HasRoomForAll() ) {
            MapDraw_Step( to, DotOf( step->x ) - to->left, DotOf( step->z ) - to->top, 2 * by, trail->last - step->number );
        }
    }
    for ( i = 0; i < townCount; i++ ) {
        MapDraw_Mark( to->dots, to->w, to->h, KindOf( &towns[i] ), DotOf( towns[i].x ) - to->left - to->mark / 2,
                      DotOf( towns[i].z ) - to->top - to->mark / 2, to->mark, by );
    }
    if ( HasRoomForAll() ) {
        MapLabels_Draw( to->dots, to->w, to->h, -to->left, -to->top, &all );
    } else {
        DrawNearestName( view, to, by );
    }
    MapDraw_Leader( to, DotOf( view->leaderX ) - to->left, DotOf( view->leaderZ ) - to->top, view->direction );
}

static void WriteLine( mapPage_t *page )
{
    int by = page->by, y = MapPage_LineTop( page ), x = 8 * by;

    MapPage_Line( page );
    x = MapPage_Button( page, x, y, SYMBOL_L1 );
    x = MapPage_Button( page, x, y, SYMBOL_R1 );
    x = MapPage_Write( page, x, y, "Zoom" ) + 10 * by;
    x = MapPage_Button( page, x, y, SYMBOL_TRIANGLE );
    x = MapPage_Write( page, x, y, "Party" ) + 10 * by;
    MapPage_CloseButton( page, x, y );
}

/* ===== The page ===== */

static void FindSizes( const mapPage_t *page )
{
    static const int    larger[] = { 2, 4, 8 };
    int                 whole = ( page->h - PAGE_LINE * page->by ) / rows, i;

    sizeCount = 0;
    sizes[sizeCount++] = whole > 0 ? whole : 1;
    for ( i = 0; i < 3; i++ ) {
        if ( larger[i] * page->by * 2 > sizes[0] * 3 ) {        // else it is hardly another one
            sizes[sizeCount++] = larger[i] * page->by;
        }
    }
}

static void Move( const mapView_t *view, const mapPage_t *page )
{
    static int  held;
    int         x = !!( page->held & BUTTON_RIGHT ) - !!( page->held & BUTTON_LEFT );
    int         z = !!( page->held & BUTTON_DOWN ) - !!( page->held & BUTTON_UP ), step;

    if ( page->pressed & BUTTON_R1 && at < sizeCount - 1 ) {
        at++;
    }
    if ( page->pressed & BUTTON_L1 && at > 0 ) {
        at--;
    }
    held = x || z ? held + 1 : 0;
    step = ( held > FAST_AFTER ? MOVE_FAST : MOVE_BY ) * page->by * TILE / sizes[at];
    middleX = MoveMiddle( middleX, x * step, page->w, cols * sizes[at] );
    middleZ = MoveMiddle( middleZ, z * step, page->h - PAGE_LINE * page->by, rows * sizes[at] );
    if ( page->pressed & BUTTON_TRIANGLE ) {
        middleX = view->leaderX;
        middleZ = view->leaderZ;
    }
}

// The picture of now, when it is not the one that is shown already.
static void Update( const mapView_t *view, mapPage_t *page )
{
    static mapDrawing_t shown;
    mapDrawing_t        to = { .look = LOOK_TILES, .plain = 1, .dots = page->dots, .size = sizes[at], .line = page->by };
    unsigned            began = Clock_Microseconds();

    to.w = page->w;
    to.h = page->h - PAGE_LINE * page->by;
    to.left = FirstDot( middleX, to.w, cols * to.size );
    to.top = FirstDot( middleZ, to.h, rows * to.size );
    if ( page->frames && to.size == shown.size && to.left == shown.left && to.top == shown.top ) {
        return;
    }
    MapPage_Clear( page );
    if ( ( !page->frames || to.size != shown.size ) && HasRoomForAll() ) {
        PlaceNames( view, page->by );
    }
    shown = to;
    Draw( view, &to, page->by );
    WriteLine( page );
    MapPage_Arrows( page, to.h, to.left > 0, to.left + to.w < cols * to.size, to.top > 0, to.top + to.h < rows * to.size );
    Log_Print( LOG_SYS, "map: the world at %d dots, from %d %d, in %d us", to.size, to.left, to.top, (int)( Clock_Microseconds() - began ) );
}

void MapWorld_Run( const mapView_t *view )
{
    mapPage_t   page;
    pageEnd_t   end;

    world = &view->bounds;
    cols = world->x1 - world->x0;
    rows = world->z1 - world->z0;
    if ( cols <= 0 || rows <= 0 || !MapPage_Open( &page ) ) {
        return;
    }
    ReadTowns();
    FindSizes( &page );
    at = sizes[0] * 2 < page.by * 3;            // the whole of it when that is not too small
    middleX = view->leaderX;
    middleZ = view->leaderZ;
    page.uses = BUTTON_CIRCLE | BUTTON_CROSS | BUTTON_TRIANGLE | BUTTON_L1 | BUTTON_R1;
    do {
        Update( view, &page );
        end = MapPage_Show( &page );
        if ( page.pressed & ( BUTTON_CIRCLE | BUTTON_CROSS ) && end == PAGE_STAYS ) {
            end = PAGE_CLOSES;
        }
        Move( view, &page );
    } while ( end == PAGE_STAYS );
    MapPage_Close( end );
}
