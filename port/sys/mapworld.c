// mapworld.c -- the map of the world, over the whole picture: in place of the game's own Magic Map when the large map is on
//
// It opens under the game's conditions: on the world map, for a party that has the Magic Map, or by the setting "Early World Map" for one
// that has none yet; the party gets nothing by that, and the rules below are the same. The game's own one shows a small picture with a dot
// for each town that the party has been in. This one is drawn from the world's own tiles, as the maps of the rooms are, and can be moved
// and made larger. In the game the first world, Filgaia, goes round at its edges; the map is one sheet and stops there. Triangle brings
// it back to the party.
//
// The names are those that the game shows when the leader stands in a place. A place is known when the game's own map would show it,
// or when the party has been on a map of that name (seen.c). The others are there only with "Minimap locations" on whole, in grey.
//
// Cross opens the legend (maplegend.c), and with it comes how many of the treasures of each place the party has, beside its name, by the rules of
// the counter on the other maps and when those are marked at all. What the maps of the places have comes off the disc while the page is open, some of them in
// each frame (port/game/mapplaces.c); so the first time legend and numbers come a moment after the names. Places with treasures that have no
// mark on any world are on a line of their own at the bottom, and so is what lies about in the world itself.
//
// The land is all there, or with "Locations on map" on explored only what the party has been near (seen.c keeps it, as for the rooms). That is
// noted with either choice. What the party has crossed before the port noted it is not known; but where a known place is, it has been.
//
// Nothing is drawn again as long as nothing changes. The names find their places once for each size.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "maplabels.h"
#include "maplegend.h"
#include "mappage.h"
#include "mapshops.h"
#include "seen.h"

#define TILE            16                      // dots of the game
#define SIZES           4
#define TOWNS           96
#define NEAR            ( 12 * TILE )           // two places of one name that are no farther apart are one: the gates of a town
#define MOVE_BY         3                       // of the console's dots, in a frame
#define FARTHEST        48                      // a name from its place,
#define FARTHEST_ALONE  72                      // and the only one there is, on the whole of Filgaia
#define MARK            5
#define BEYOND          0x101018                // the world's edge
#define UNMARKED        8
#define READING         4000                    // microseconds in a frame for the maps of the disc: the sound is waiting
#define READING_FIRST   8000                    // before the first picture: enough for what has to be read again each time, so that is complete
#define NAME_BYTES      32
#define NEAR_COLS       10                      // tiles from the party to the sides of the console's picture,
#define NEAR_ROWS       8                       // and to its top and bottom

static const viewRoom_t *world;                 // its tiles
static const seenMap_t  *explored;              // those the party has been near
static int              cols, rows;
static viewTown_t       towns[TOWNS];
static int              townCount;

static int              sizes[SIZES], sizeCount;        // dots of the screen for a tile, the smallest one first
static int              at;                             // the one that is shown
static int              middleX, middleZ;               // the world's place in the middle of the picture, in dots of the game

static viewCount_t      counts[TOWNS];                  // of the towns' treasures
static viewTreasure_t   unmarked[UNMARKED];
static int              unmarkedCount;
static viewCount_t      loose;                          // what lies about in the world itself, not in a place of it
static int              isCounted;                      // all of the maps have been read
static int              isWaiting;                      // the page has no names yet: with the numbers and symbols they would get other places
static unsigned         services[TOWNS];                // what the towns have to offer, a bit for each service_t

/* ===== The places ===== */

static int HasName( int map, const char *name )
{
    return !strcmp( MapView_PlaceName( map ), name );
}

// The game's map does not have the caves and towers that the party has been in, seen.c does.
static int IsKnown( int map )
{
    const char  *name = MapView_PlaceName( map );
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

// The Isolated Guilds are four places, and only two maps: what has been seen of a map does not tell where the party went in. Nor does the
// name. So of such a place it has to have been near in the world as well.
static int HasTwin( const viewTown_t *town, const viewTown_t *all, int count )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        if ( !IsSamePlace( town, &all[i] ) && HasName( town->map, MapView_PlaceName( all[i].map ) )
             && ( all[i].leadsTo != town->leadsTo || ( all[i].toX == town->toX && all[i].toZ == town->toZ ) ) ) {
            return 1;
        }
    }
    return 0;
}

static int IsTownKnown( const viewTown_t *town, const viewTown_t *all, int count )
{
    int at = town->z / TILE * explored->cols + town->x / TILE;

    if ( town->part ) {                                 // an Elw Pyramid
        return Seen_HasSeen( town->leadsTo, town->toX / TILE, town->toZ / TILE );
    }
    if ( HasTwin( town, all, count ) ) {
        return Seen_HasBeenOn( town->leadsTo ) && explored->tiles[at >> 3] >> ( at & 7 ) & 1;
    }
    return IsKnown( town->map );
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
    static viewTown_t   all[TOWNS];
    int                 found = MapView_ReadTowns( all, TOWNS ), known = 0, i, j;

    townCount = 0;
    for ( i = 0; i < found; i++ ) {
        viewTown_t town = all[i];

        for ( j = 0; j < townCount && !IsSamePlace( &town, &towns[j] ); j++ ) {
        }
        town.isKnown = IsTownKnown( &town, all, found );
        if ( j == townCount && ( town.isKnown || mapRooms ) ) {
            towns[townCount++] = town;
            known += town.isKnown;
        }
    }
    qsort( towns, townCount, sizeof( *towns ), CompareTowns );
    Log_Print( LOG_SYS, "map: the world, %d of its %d places, %d known", townCount, found, known );
}

/* ===== What has been explored ===== */

// The tiles around a place, in dots of the game. The first world goes round at its edges, the other one ends there.
static void ExploreAround( seenMap_t *to, int placeX, int placeZ, int wide )
{
    int middleCol = placeX / TILE, middleRow = placeZ / TILE, goesRound = to->cols == VIEW_TILES, x, z;

    for ( z = middleRow - NEAR_ROWS; z <= middleRow + NEAR_ROWS; z++ ) {
        for ( x = middleCol - NEAR_COLS - wide; x <= middleCol + NEAR_COLS + wide; x++ ) {
            int col = goesRound ? ( x + to->cols ) % to->cols : x, row = goesRound ? ( z + to->rows ) % to->rows : z;

            if ( col >= 0 && col < to->cols && row >= 0 && row < to->rows ) {
                to->tiles[( row * to->cols + col ) >> 3] |= 1 << ( ( row * to->cols + col ) & 7 );
            }
        }
    }
}

void MapWorld_Explore( const mapView_t *view, seenMap_t *to )
{
    ExploreAround( to, view->leaderX, view->leaderZ, wideBy / TILE );
}

// The maps of the disc, one in a frame while the party walks in the world: the page then has all it needs when it opens. Once in a program, for what is
// read is kept; some of it hangs on the story and is read again by the page, which takes a few milliseconds.
void MapWorld_ReadAhead( void )
{
    static int  isDone, withShops = -1;

    if ( !largeMap || mapSlow || ( mapChests == MAPCHESTS_OFF && mapShops == MAPSHOPS_OFF ) ) {
        return;
    }
    if ( withShops != ( mapShops != MAPSHOPS_OFF ) ) {
        withShops = mapShops != MAPSHOPS_OFF;
        MapView_BeginPlaces( withShops );
        isDone = 0;
    }
    if ( !isDone ) {
        isDone = MapView_ReadPlaces();
    }
}

static void ExploreKnownPlaces( seenMap_t *to )
{
    int i;

    for ( i = 0; i < townCount; i++ ) {
        if ( towns[i].isKnown ) {
            ExploreAround( to, towns[i].x, towns[i].z, 0 );
        }
    }
}

/* ===== The treasures ===== */

static int IsReading( void )
{
    return !isCounted && ( mapChests != MAPCHESTS_OFF || mapShops != MAPSHOPS_OFF );
}

// Not before it is known what the legend has to say: it would grow a moment after it has come.
static int IsLegendShown( void )
{
    return MapLegend_IsOpen() && !IsReading();
}

// The names leave room for the numbers also while those are not shown: so none of them moves when the legend opens.
static int HasCounts( void )
{
    return mapChests != MAPCHESTS_OFF && mapPlaces && isCounted;
}

static int ShowsCounts( void )
{
    return HasCounts() && IsLegendShown();
}

// What is marked on the maps, in one number.
static viewCount_t Sum( const viewCount_t *chests, const viewCount_t *hidden )
{
    int withHidden = mapChests == MAPCHESTS_HIDDEN;

    return (viewCount_t){ chests->all + withHidden * hidden->all, chests->found + withHidden * hidden->found };
}

/* ===== What the towns have to offer ===== */

// With "Shops and inns" on visited only those whose keeper the party has seen. Places to save are nearly everywhere, and are left out.
static void ReadServices( void )
{
    static viewService_t    of[VIEW_SERVICES];
    int                     i, k, count;

    for ( i = 0; i < townCount; i++ ) {
        count = mapShops == MAPSHOPS_OFF ? 0 : MapView_ReadTownServices( &towns[i], of, VIEW_SERVICES );
        services[i] = 0;
        for ( k = 0; k < count; k++ ) {
            if ( of[k].service != SERVICE_SAVE
                 && ( mapShops == MAPSHOPS_ALL || Seen_HasSeen( of[k].map, of[k].x / TILE, of[k].z / TILE ) ) ) {
                services[i] |= 1u << of[k].service;
            }
        }
        if ( services[i] ) {
            Log_Print( LOG_SYS, "map: %s has services 0x%02X", MapView_PlaceName( towns[i].map ), services[i] );
        }
    }
}

// The merchants out in the world are people as in a town: the drawing that has their symbols on it. They go by the rule of the names, also with
// "Shops and inns" on all: only where the party has been near, or everywhere with "Minimap locations" on whole. A town has its own by being known.
static mapDrawing_t ShopsOn( const mapDrawing_t *to )
{
    mapDrawing_t how = *to;

    how.shops = mapShops == MAPSHOPS_ALL && !mapRooms ? MAPSHOPS_VISITED : mapShops;
    how.seen = explored->tiles;
    how.seenCols = explored->cols;
    return how;
}

// What the legend has to say. At each size the same, or it would have another height at one of them.
static unsigned Signs( const mapView_t *view )
{
    static const mapDrawing_t   none;
    mapDrawing_t                how = ShopsOn( &none );
    unsigned                    all = 1u << SIGN_PARTY | 1u << SIGN_MORE | MapShops_In( &how, view, world ) << SIGN_SHOPS;
    int                         i;

    if ( mapTrail && Trail_Get()->count ) {
        all |= 1u << SIGN_TRAIL;
    }
    if ( ShowsCounts() && loose.all ) {
        all |= 1u << SIGN_LOOSE;
    }
    for ( i = 0; i < townCount; i++ ) {
        all |= 1u << ( towns[i].isKnown ? SIGN_KNOWN : SIGN_UNKNOWN ) | ( isCounted ? services[i] : 0 ) << SIGN_SHOPS;
        if ( ShowsCounts() && counts[i].all && counts[i].found == counts[i].all ) {
            all |= 1u << SIGN_DONE;
        }
    }
    return all;
}

// Reads some more of the maps; 1 at the moment when all of them are there and have been counted.
static int Count( unsigned atMost )
{
    static unsigned took, frames;
    unsigned        began = Clock_Microseconds();
    viewTreasure_t  of;
    int             all, i;
    char            part[8];
    viewCount_t     chests, hidden;

    if ( !IsReading() ) {
        return 0;
    }
    do {
        isCounted = MapView_ReadPlaces();
    } while ( !isCounted && !mapSlow && Clock_Microseconds() - began < atMost );
    took += Clock_Microseconds() - began;
    frames++;
    if ( !isCounted ) {
        return 0;
    }
    Log_Print( LOG_SYS, "map: the maps of all places read in %u us, over %u frames", took, frames );
    took = frames = 0;
    ReadServices();
    for ( i = 0; i < townCount; i++ ) {
        MapView_CountPlace( &towns[i], &of );
        counts[i] = Sum( &of.chests, &of.hidden );
        snprintf( part, sizeof( part ), " %d", towns[i].part );
        part[0] = towns[i].part ? ' ' : 0;
        Log_Print( LOG_SYS, "map: %s%s has %d of %d chests, %d of %d hidden", MapView_PlaceName( towns[i].map ), part, of.chests.found,
                   of.chests.all, of.hidden.found, of.hidden.all );
    }
    MapView_Count( &chests, &hidden );
    loose = Sum( &chests, &hidden );
    all = MapView_CountUnmarked( unmarked, UNMARKED );
    unmarkedCount = 0;
    for ( i = 0; i < all; i++ ) {
        viewTreasure_t *place = &unmarked[i];

        Log_Print( LOG_SYS, "map: %s, without a mark, has %d of %d chests, %d of %d hidden", MapView_PlaceName( place->map ),
                   place->chests.found, place->chests.all, place->hidden.found, place->hidden.all );
        if ( ( mapRooms || IsKnown( place->map ) ) && Sum( &place->chests, &place->hidden ).all ) {
            unmarked[unmarkedCount++] = *place;
            Log_Print( LOG_SYS, "map: %s is told at the bottom", MapView_PlaceName( place->map ) );
        }
    }
    return 1;
}

// A place's name, with its count when there is anything; the colour for that.
static int NameOf( int map, viewCount_t count, char *text )
{
    if ( !HasCounts() || !count.all ) {
        snprintf( text, NAME_BYTES, "%s", MapView_PlaceName( map ) );
        return LETTERS_WHITE;
    }
    snprintf( text, NAME_BYTES, "%s %d/%d", MapView_PlaceName( map ), count.found, count.all );
    return count.found == count.all ? LETTERS_DONE : LETTERS_WHITE;
}

static int HasCountLine( void )
{
    return ShowsCounts() && ( unmarkedCount || loose.all );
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
// so the party is still in the middle after a look at the whole of it. The legend takes taken of the dots that are shown; the world stays where
// it is when that opens, and only what lies under it is no longer there. It can be moved so much further instead.
static int FirstDot( int middle, int shown, int taken, int all )
{
    int first = DotOf( middle ) - shown / 2, least = all < shown ? ( all - shown ) / 2 : 0, most = all - shown + taken;

    if ( all <= shown - taken ) {               // all of it is there, in the middle if the legend lets it
        return least < most ? most : least;
    }
    return first > most ? most : first < least ? least : first;
}

// The middle a step further, but not past the last place that shows more of the world.
static int MoveMiddle( int middle, int step, int shown, int taken, int all )
{
    int first = shown / 2 * TILE / sizes[at], last = ( all - shown + taken + shown / 2 ) * TILE / sizes[at];

    if ( !step || all <= shown - taken ) {
        return middle;
    }
    middle += step;
    return middle < first ? first : middle > last ? last : middle;
}

static void PlaceNames( const mapView_t *view, int by )
{
    int             allW = cols * sizes[at], allH = rows * sizes[at], i, letters;
    char            text[NAME_BYTES];
    labelSpace_t    space = { 0, 0, allW, allH };

    MapLabels_Begin( by, MARK * by, by, FARTHEST );
    MapLabels_Avoid( DotOf( view->leaderX ), DotOf( view->leaderZ ), 6 * by );
    for ( i = 0; i < view->serviceCount; i++ ) {
        MapLabels_Avoid( DotOf( view->services[i].x ), DotOf( view->services[i].z ), ( SHOP_SYMBOL + 1 ) / 2 * by );
    }
    for ( i = 0; i < townCount; i++ ) {
        letters = NameOf( towns[i].map, counts[i], text );
        MapLabels_AddIn( text, DotOf( towns[i].x ), DotOf( towns[i].z ), KindOf( &towns[i] ), letters );
        MapLabels_Name( strlen( MapView_PlaceName( towns[i].map ) ) );
        MapLabels_Services( isCounted ? services[i] : 0 );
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
    int             nearest = 0, least = 0, i, letters;
    char            text[NAME_BYTES];

    MapLabels_Begin( by, MARK * by, by, FARTHEST_ALONE );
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
        letters = NameOf( towns[nearest].map, counts[nearest], text );
        MapLabels_AddIn( text, DotOf( towns[nearest].x ) - to->left, DotOf( towns[nearest].z ) - to->top, KindOf( &towns[nearest] ),
                         letters );
        MapLabels_Name( strlen( MapView_PlaceName( towns[nearest].map ) ) );
        MapLabels_Services( isCounted ? services[nearest] : 0 );
        MapLabels_ShowNumbers( ShowsCounts() );
        MapLabels_Arrange( &all );
        MapLabels_Draw( to->dots, to->w, to->h, 0, 0, &all );
    }
}

static void DrawSigns( const mapView_t *view, mapDrawing_t *to, int by )
{
    const trail_t   *trail = Trail_Get();
    labelSpace_t    all = { 0, 0, cols * to->size, rows * to->size };
    mapDrawing_t    shops;
    int             i;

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
    shops = ShopsOn( to );
    MapShops_Draw( &shops, view, world );
    if ( isWaiting ) {
        // no names yet
    } else if ( HasRoomForAll() ) {
        MapLabels_ShowNumbers( ShowsCounts() );
        MapLabels_Draw( to->dots, to->w, to->h, -to->left, -to->top, &all );
    } else {
        DrawNearestName( view, to, by );
    }
    if ( !to->apart ) {
        MapDraw_Leader( to, DotOf( view->leaderX ) - to->left, DotOf( view->leaderZ ) - to->top, view->direction );
    }
}

static void Draw( const mapView_t *view, mapDrawing_t *to, int by )
{
    int i;

    MapDraw( to, view, world );                 // its mark is 0: the leader comes last, over the names
    for ( i = 0; i < to->w * to->h; i++ ) {
        if ( !( to->dots[i] >> 24 ) ) {
            to->dots[i] = BEYOND;
        }
    }
    DrawSigns( view, to, by );
}

// The dots that the map has when the legend is closed, and how many of them that takes with the line above the buttons.
static int MostH( const mapPage_t *page )
{
    return page->h - PAGE_LINE * page->by;
}

static int Taken( const mapPage_t *page )
{
    return page->below + ( HasCountLine() ? PAGE_LINE * page->by : 0 );
}

static int IsCovered( int x0, int y0, int x1, int y1 )
{
    return MapLabels_Covers( x0, y0, x1, y1 ) || MapShops_Covers( x0, y0, x1, y1 );
}

static void WriteCountLine( mapPage_t *page )
{
    int         by = page->by, y = MapPage_LineTop( page ) - PAGE_LINE * by, x = 8 * by, i, letters;
    char        text[NAME_BYTES];

    for ( i = page->w * ( page->h - 2 * PAGE_LINE * by ); i < page->w * ( page->h - PAGE_LINE * by ); i++ ) {
        page->dots[i] = page->dots[i] >> 2 & 0x3F3F3F;
    }
    if ( loose.all ) {                            // as the counters of the other maps
        MapDraw_Mark( page->dots, page->w, page->h, MARK_HIDDEN, x, y + 3 * by, 7 * by, by );
        snprintf( text, sizeof( text ), "%d/%d", loose.found, loose.all );
        x = MapPage_Write( page, x + 11 * by, y, text ) + 8 * by;
    }
    for ( i = 0; i < unmarkedCount; i++ ) {
        letters = NameOf( unmarked[i].map, Sum( &unmarked[i].chests, &unmarked[i].hidden ), text );
        SetMenu_WriteIn( page->dots, page->w, page->h, x, y, by, letters, text );
        x += ( (int)strlen( text ) * MENU_LETTER_STEP + 8 ) * by;
    }
}

static void WriteLine( mapPage_t *page )
{
    int by = page->by, y = MapPage_LineTop( page ), x = 8 * by;

    MapPage_Line( page );
    x = MapPage_Button( page, x, y, SYMBOL_L1 );
    x = MapPage_Button( page, x, y, SYMBOL_R1 );
    x = MapPage_Write( page, x, y, "Zoom" ) + 6 * by;
    x = MapPage_Button( page, x, y, SYMBOL_TRIANGLE );
    x = MapPage_Write( page, x, y, "Party" ) + 6 * by;
    x = MapLegend_Button( page, x, y ) + 6 * by;
    MapPage_CloseButton( page, x, y );
}

/* ===== On the second screen (lower.c) ===== */

// The names of the places and what else is marked, over a picture that has the ground: only names, without the counts and the symbols that the page
// reads off the disc, and without the leader. isNew: the party has just come here, or to is of another size.
void MapWorld_Signs( const mapView_t *view, seenMap_t *seen, const mapDrawing_t *to, int by, int isNew )
{
    static int      number = -1;                // of the labels: a page may have placed others since
    mapDrawing_t    on = *to;

    world = &view->bounds;
    explored = seen;
    cols = world->x1 - world->x0;
    rows = world->z1 - world->z0;
    at = sizeCount = 1;                         // there is room for all names
    isWaiting = 0;
    sizes[0] = sizes[1] = to->size;
    if ( isNew || number != MapLabels_Number() ) {
        isCounted = 0;
        ReadTowns();
        ExploreKnownPlaces( seen );
        PlaceNames( view, by );
        number = MapLabels_Number();
    }
    DrawSigns( view, &on, by );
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
    int x = !!( page->held & BUTTON_RIGHT ) - !!( page->held & BUTTON_LEFT );
    int z = !!( page->held & BUTTON_DOWN ) - !!( page->held & BUTTON_UP ), step = MOVE_BY * page->by * TILE / sizes[at];

    if ( page->pressed & BUTTON_R1 && at < sizeCount - 1 ) {
        at++;
    }
    if ( page->pressed & BUTTON_L1 && at > 0 ) {
        at--;
    }
    middleX = MoveMiddle( middleX, x * step, page->w, 0, cols * sizes[at] );
    middleZ = MoveMiddle( middleZ, z * step, MostH( page ), Taken( page ), rows * sizes[at] );
    if ( page->pressed & BUTTON_TRIANGLE ) {
        middleX = view->leaderX;
        middleZ = view->leaderZ;
    }
}

// The picture of now, when it is not the one that is shown already. isNew: the legend has opened or closed; isCountNew: the names have numbers now.
static void Update( const mapView_t *view, mapPage_t *page, int isNew, int isCountNew )
{
    static mapDrawing_t shown;
    mapDrawing_t        to = { .look = LOOK_TILES, .plain = 1, .dots = page->dots, .size = sizes[at], .line = page->by, .symbol = page->by,
                                .seen = mapWorldSeen ? explored->tiles : NULL, .seenCols = explored->cols };
    unsigned            began = Clock_Microseconds(), signs = Signs( view );

    page->below = IsLegendShown() ? MapLegend_Height( page, signs ) : 0;
    to.w = page->w;
    to.h = MostH( page ) - Taken( page );
    to.left = FirstDot( middleX, to.w, 0, cols * to.size );
    to.top = FirstDot( middleZ, MostH( page ), Taken( page ), rows * to.size );
    if ( page->frames && !isNew && !isCountNew && to.size == shown.size && to.left == shown.left && to.top == shown.top ) {
        return;
    }
    MapPage_Clear( page );
    if ( ( !page->frames || isCountNew || to.size != shown.size ) && HasRoomForAll() ) {
        PlaceNames( view, page->by );
    }
    shown = to;
    isWaiting = IsReading();
    Draw( view, &to, page->by );
    WriteLine( page );
    if ( HasCountLine() ) {
        WriteCountLine( page );
    }
    if ( page->below ) {
        MapLegend_Draw( page, signs, to.h + page->below );
    }
    MapPage_Arrows( page, to.h, to.left > 0, to.left + to.w < cols * to.size, to.top > 0, to.top + to.h < rows * to.size,
                    IsCovered );
    Log_Print( LOG_SYS, "map: the world at %d dots, from %d %d, in %d us", to.size, to.left, to.top, (int)( Clock_Microseconds() - began ) );
}

void MapWorld_Run( const mapView_t *view, seenMap_t *to )
{
    mapPage_t   page;
    pageEnd_t   end;
    int         isNew = 0, isCountNew;

    world = &view->bounds;
    explored = to;
    cols = world->x1 - world->x0;
    rows = world->z1 - world->z0;
    if ( cols <= 0 || rows <= 0 || !MapPage_Open( &page ) ) {
        return;
    }
    ReadTowns();
    ExploreKnownPlaces( to );
    MapView_BeginPlaces( mapShops != MAPSHOPS_OFF );
    isCounted = 0;
    FindSizes( &page );
    at = sizes[0] * 2 < page.by * 3;            // the whole of it when that is not too small
    middleX = view->leaderX;
    middleZ = view->leaderZ;
    page.uses = BUTTON_CIRCLE | BUTTON_CROSS | BUTTON_TRIANGLE | BUTTON_L1 | BUTTON_R1;
    do {
        isCountNew = Count( page.frames ? READING : READING_FIRST );
        Update( view, &page, isNew, isCountNew );
        end = MapPage_Show( &page );
        if ( page.pressed & BUTTON_CIRCLE && end == PAGE_STAYS ) {
            end = PAGE_CLOSES;
        }
        isNew = MapLegend_Look( &page );
        Move( view, &page );
    } while ( end == PAGE_STAYS );
    MapPage_Close( end );
}
