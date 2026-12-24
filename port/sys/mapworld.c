// mapworld.c -- the map of the world, over the whole picture: in place of the game's own Magic Map when the large map is on
//
// It opens under the game's conditions: on the world map, for a party that has the Magic Map. That one shows a small picture with a dot
// for each town that the party has been in. This one is drawn from the world's own tiles, as the maps of the rooms are, and can be moved
// and made larger. The world goes round at its edges, so there is no edge to stop at; the second one, Elw, does not.
//
// The names are those that the game shows when the leader stands in a place. A place is known when the game's own map would show it,
// or when the party has been on a map of that name (seen.c). The others are there only with "Rooms on maps" on whole, in grey.
//
// Nothing is drawn again as long as nothing changes. The names find their places once for each size.
#include <stdint.h>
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
#define BEYOND          0x101018                // of a world that does not go round

static const viewRoom_t *world;                 // its tiles
static int              cols, rows, isRound;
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

// The picture's first dot on one side of the world, all dots long.
static int FirstDot( int *middle, int shown, int all )
{
    if ( isRound ) {
        *middle = ( *middle + cols * TILE ) % ( cols * TILE );
        return DotOf( *middle ) - shown / 2;
    }
    if ( all <= shown ) {
        *middle = all / 2 * TILE / sizes[at];
        return ( all - shown ) / 2;
    }
    shown /= 2;
    if ( DotOf( *middle ) < shown ) {
        *middle = shown * TILE / sizes[at];
    } else if ( DotOf( *middle ) > all - shown ) {
        *middle = ( all - shown ) * TILE / sizes[at];
    }
    return DotOf( *middle ) - shown;
}

// Of a place that is in the picture more than once, or beyond the world's edge: the dot that is nearest to the middle.
static int NearestDot( int place, int first, int shown, int all )
{
    int dot = DotOf( place ) - first;

    while ( isRound && dot - shown / 2 > all / 2 ) {
        dot -= all;
    }
    while ( isRound && dot - shown / 2 < -all / 2 ) {
        dot += all;
    }
    return dot;
}

static void PlaceNames( const mapView_t *view, int by )
{
    int             allW = cols * sizes[at], allH = rows * sizes[at], beyond = isRound ? 40 * by : 0, i;
    labelSpace_t    space = { -beyond, -beyond, allW + beyond, allH + beyond };

    MapLabels_Begin( by, MARK * by, by, FARTHEST );
    if ( isRound ) {
        MapLabels_GoRound( allW, allH );
    }
    MapLabels_Avoid( DotOf( view->leaderX ), DotOf( view->leaderZ ), 6 * by );
    for ( i = 0; i < townCount; i++ ) {
        MapLabels_Add( MapView_PlaceName( towns[i].map ), DotOf( towns[i].x ), DotOf( towns[i].z ), KindOf( &towns[i] ) );
    }
    MapLabels_Arrange( &space );
}

// There is no room for all names on the whole of Filgaia: only for the one that is nearest to the middle, to which the player moves it.
static int HasRoomForAll( void )
{
    return !isRound || at > 0;
}

static void DrawNearestName( const mapDrawing_t *to, int by )
{
    labelSpace_t    all = { 0, 0, to->w, to->h };
    int             nearest = -1, least = 0, bestX = 0, bestZ = 0, i;

    for ( i = 0; i < townCount; i++ ) {
        int x = NearestDot( towns[i].x, to->left, to->w, cols * to->size ), z = NearestDot( towns[i].z, to->top, to->h, rows * to->size );
        int far = ( x - to->w / 2 ) * ( x - to->w / 2 ) + ( z - to->h / 2 ) * ( z - to->h / 2 );

        if ( nearest < 0 || far < least ) {
            nearest = i;
            least = far;
            bestX = x;
            bestZ = z;
        }
    }
    if ( nearest >= 0 ) {
        MapLabels_Begin( by, MARK * by, by, FARTHEST );
        MapLabels_Avoid( to->w / 2, to->h / 2, 6 * by );
        MapLabels_Add( MapView_PlaceName( towns[nearest].map ), bestX, bestZ, KindOf( &towns[nearest] ) );
        MapLabels_Arrange( &all );
        MapLabels_Draw( to->dots, to->w, to->h, 0, 0, &all );
    }
}

// The names of a world that goes round: each where the world is the nearest to the middle.
static void DrawNames( const mapDrawing_t *to )
{
    int             allW = cols * to->size, allH = rows * to->size, x, z;
    int             x0 = isRound ? to->left + to->w / 2 - allW / 2 : 0, z0 = isRound ? to->top + to->h / 2 - allH / 2 : 0;
    labelSpace_t    shown;

    for ( z = -isRound; z <= isRound; z++ ) {
        for ( x = -isRound; x <= isRound; x++ ) {
            shown = (labelSpace_t){ x0 - x * allW, z0 - z * allH, x0 - x * allW + allW, z0 - z * allH + allH };
            MapLabels_Draw( to->dots, to->w, to->h, x * allW - to->left, z * allH - to->top, &shown );
        }
    }
}

// Where the world is there for a second time it is dark, and has no names.
static void Darken( mapDrawing_t *to, int allW, int allH )
{
    int x, z;

    for ( z = 0; z < to->h; z++ ) {
        unsigned *dots = &to->dots[z * to->w];
        int      isBeyond = isRound && abs( z - to->h / 2 ) > allH / 2;

        for ( x = 0; x < to->w; x++ ) {
            if ( !( dots[x] >> 24 ) ) {
                dots[x] = BEYOND;
            } else if ( isBeyond || ( isRound && abs( x - to->w / 2 ) > allW / 2 ) ) {
                dots[x] = MapPage_Half( MapPage_Half( dots[x], BEYOND ), BEYOND );
            }
        }
    }
}

static void Draw( const mapView_t *view, mapDrawing_t *to, int by )
{
    const trail_t   *trail = Trail_Get();
    int             allW = cols * to->size, allH = rows * to->size, i;

    MapDraw( to, view, world );                 // its mark is 0: MapDraw does not know that the leader can be in the picture twice
    Darken( to, allW, allH );
    to->mark = MARK * by;
    for ( i = 0; i < trail->count && mapTrail; i++ ) {
        const trailStep_t *step = &trail->steps[i];

        if ( step->isMain || HasRoomForAll() ) {
            MapDraw_Step( to, NearestDot( step->x, to->left, to->w, allW ), NearestDot( step->z, to->top, to->h, allH ), 2 * by,
                          trail->last - step->number );
        }
    }
    for ( i = 0; i < townCount; i++ ) {
        MapDraw_Mark( to->dots, to->w, to->h, KindOf( &towns[i] ), NearestDot( towns[i].x, to->left, to->w, allW ) - to->mark / 2,
                      NearestDot( towns[i].z, to->top, to->h, allH ) - to->mark / 2, to->mark, by );
    }
    if ( HasRoomForAll() ) {
        DrawNames( to );
    } else {
        DrawNearestName( to, by );
    }
    MapDraw_Leader( to, NearestDot( view->leaderX, to->left, to->w, allW ), NearestDot( view->leaderZ, to->top, to->h, allH ),
                    view->direction );
}

static void WriteLine( mapPage_t *page )
{
    int by = page->by, y = MapPage_LineTop( page ), x = 8 * by;

    MapPage_Line( page );
    x = MapPage_Button( page, x, y, SYMBOL_L1 );
    x = MapPage_Button( page, x, y, SYMBOL_R1 );
    x = MapPage_Write( page, x, y, "Zoom" ) + 14 * by;
    x = MapPage_Button( page, x, y, SYMBOL_SELECT );
    MapPage_Write( page, x, y, "Close" );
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

static void Move( const mapPage_t *page )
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
    middleX += x * step;
    middleZ += z * step;
}

// The picture of now, when it is not the one that is shown already.
static void Update( const mapView_t *view, mapPage_t *page )
{
    static mapDrawing_t shown;
    mapDrawing_t        to = { .look = LOOK_TILES, .plain = 1, .dots = page->dots, .size = sizes[at], .line = page->by, .round = isRound };
    int64_t             began = Clock_Microseconds();

    to.w = page->w;
    to.h = page->h - PAGE_LINE * page->by;
    to.left = FirstDot( &middleX, to.w, cols * to.size );
    to.top = FirstDot( &middleZ, to.h, rows * to.size );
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
    if ( !isRound ) {
        MapPage_Arrows( page, to.h, to.left > 0, to.left + to.w < cols * to.size, to.top > 0, to.top + to.h < rows * to.size );
    }
    Log_Print( LOG_SYS, "map: the world at %d dots, from %d %d, in %d us", to.size, to.left, to.top, (int)( Clock_Microseconds() - began ) );
}

void MapWorld_Run( const mapView_t *view )
{
    mapPage_t   page;
    pageEnd_t   end;

    world = &view->bounds;
    cols = world->x1 - world->x0;
    rows = world->z1 - world->z0;
    isRound = cols == VIEW_TILES && rows == VIEW_TILES;
    if ( cols <= 0 || rows <= 0 || !MapPage_Open( &page ) ) {
        return;
    }
    ReadTowns();
    FindSizes( &page );
    at = sizes[0] * 2 < page.by * 3;            // the whole of it when that is not too small
    middleX = view->leaderX;
    middleZ = view->leaderZ;
    do {
        Update( view, &page );
        end = MapPage_Show( &page );
        if ( page.pressed & ( BUTTON_CIRCLE | BUTTON_CROSS ) && end == PAGE_STAYS ) {
            end = PAGE_CLOSES;
        }
        Move( &page );
    } while ( end == PAGE_STAYS );
    MapPage_Close( end );
}
