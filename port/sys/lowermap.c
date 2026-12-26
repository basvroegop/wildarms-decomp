// lowermap.c -- the second screen while the party is on a map: the map of the room or of the world, as large as it fits, with the name of the place above it and
// the party below
//
// It is drawn as the maps above are (mapdraw.c, mapworld.c) and by the same settings: what has not been seen, the chests, the people, the shops. Of the
// world without the Magic Map there is only what the party has been near. Where it is dark and the maps are off in the dark, there is none here either.
//
// The ground is what takes time, so it is made in strips, one in each frame, and kept. It does not follow each step of the party: a map that does not fit moves
// only when they come near its edge. On top of it come the marks and the leader, which are cheap.
//
// The ground is read from the game, and that is only there while the party walks about. In a talk, a scene, a menu or a shop the last map stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "lowerpage.h"
#include "maplabels.h"

#define TILE            16                      // dots of the game
#define HEAD            17                      // of the console's dots: the line with the name,
#define FOOT            34                      // and the party
#define SIZE_LEAST      16                      // dots of the screen for a tile: a room for which they are too many moves
#define SIZE_MOST       48
#define STRIPS          8
#define FLAT_STRIPS     2                       // LOOK_FLAT works out for each strip where the ground is
#define MISSING_FOR     ( 1000 * 1000u )        // microseconds that the party is elsewhere before their old map goes
#define STRIP_COLOUR    0x181828

typedef struct {
    mapView_t       view;
    mapDrawing_t    how;                        // for all of the map's place, its dots still NULL
    int             place;                      // the map it is of; -1: there is none
    unsigned        sum;                        // what the ground depends on
    unsigned        *dots;                      // how.w x how.h
    int             room;                       // of them, that is
} ground_t;

static ground_t         grounds[2] = { { .place = -1 }, { .place = -1 } };
static ground_t         *have = &grounds[0], *coming = &grounds[1];

static const mapView_t  *sawView;               // of this frame
static seenMap_t        *sawSeen;
static mapDrawing_t     sawHow;
static int              isFresh;                // it can be read now
static int              seenLast;               // it could when the key was made

static lowerMember_t    party[PARTY_MOST];
static int              partyCount;
static counter_t        counters[2];
static int              counterCount;
static int              placeMap = -1;          // where the party is
static int              isMenu, hasMap;
static int              partyX, partyZ;
static unsigned         elsewhereAt;            // since when they are not on the map that is shown
static int              isElsewhere;

static int              step, strips;           // of the picture being made; 0 strips: the ground is as it was
static int              isNewWorld;             // the names of its places have to be worked out

// From minimap.c, while the party walks about and the game's map can be read.
void Lower_SeeMap( const mapView_t *view, seenMap_t *seen, const mapDrawing_t *how )
{
    sawView = view;
    sawSeen = seen;
    sawHow = *how;
    isFresh = 1;
}

void LowerMap_EndFrame( void )
{
    isFresh = 0;
}

/* ===== Which part of the map there is, and how large ===== */

static int MapTop( const lowerSheet_t *to )
{
    return HEAD * to->by;
}

static int MapHeight( const lowerSheet_t *to )
{
    return to->h - ( HEAD + FOOT ) * to->by;
}

static int SizeFor( const lowerSheet_t *to, const mapView_t *view )
{
    int across = to->w / ( view->bounds.x1 - view->bounds.x0 ), down = MapHeight( to ) / ( view->bounds.z1 - view->bounds.z0 );
    int size = across < down ? across : down;

    if ( view->world ) {
        return 2 * to->by;
    }
    size = size > SIZE_MOST ? SIZE_MOST : size - size % 8;      // so that the game's dots are nearly equal ones
    return size < SIZE_LEAST ? SIZE_LEAST : size;
}

// The first dot of the map that is shown, first being that of the last picture: it stays as long as the party is not near the edge.
static int FirstDot( int first, int isSame, int leader, int shown, int all )
{
    if ( all <= shown ) {
        return ( all - shown ) / 2;
    }
    if ( isSame && ( leader - first > shown / 4 || first == 0 ) && ( leader - first < shown * 3 / 4 || first == all - shown ) ) {
        return first;
    }
    return LargeMap_First( leader, shown, all );
}

static int IsSeenOnly( void )
{
    return mapWorldSeen || !( worldMapEarly || MapView_HasMagicMap() );
}

// How the map of this frame is to be drawn; on: what was drawn last.
static mapDrawing_t HowFor( const lowerSheet_t *to, const ground_t *on )
{
    const mapView_t *view = sawView;
    mapDrawing_t    how = sawHow;
    int             isSame;

    how.dots = NULL;
    how.apart = 1;
    how.w = to->w;
    how.h = MapHeight( to );
    how.size = SizeFor( to, view );
    how.mark = 0;
    how.line = to->by / 2 + 1;
    how.symbol = to->by > 1 ? to->by - 1 : 1;
    if ( view->world ) {
        how.look = LOOK_TILES;
        how.whole = 0;
        how.seen = mapAll || !IsSeenOnly() ? NULL : sawSeen->tiles;
    }
    isSame = on->place == view->map && on->view.room == view->room && on->how.size == how.size && on->how.w == how.w && on->how.h == how.h;
    how.left = FirstDot( on->how.left, isSame, ( view->leaderX - view->bounds.x0 * TILE ) * how.size / TILE, how.w,
                         ( view->bounds.x1 - view->bounds.x0 ) * how.size );
    how.top = FirstDot( on->how.top, isSame, ( view->leaderZ - view->bounds.z0 * TILE ) * how.size / TILE, how.h,
                        ( view->bounds.z1 - view->bounds.z0 ) * how.size );
    return how;
}

/* ===== What it depends on ===== */

// The tiles that are shown: which pictures they have, and whether they have been seen.
static unsigned SumOfTiles( unsigned sum, const mapView_t *view, const mapDrawing_t *how )
{
    int x0 = view->bounds.x0 + ( how->left > 0 ? how->left / how->size : 0 ), z0 = view->bounds.z0 + ( how->top > 0 ? how->top / how->size : 0 );
    int x1 = x0 + how->w / how->size + 2, z1 = z0 + how->h / how->size + 2, x, z, i;

    x1 = x1 < view->bounds.x1 ? x1 : view->bounds.x1;
    z1 = z1 < view->bounds.z1 ? z1 : view->bounds.z1;
    for ( z = z0; z < z1; z++ ) {
        for ( x = x0; x < x1; x++ ) {
            unsigned tile = 0;

            for ( i = 0; i < 2; i++ ) {
                const viewLayer_t *layer = &view->layers[i];

                if ( layer->isDrawn && !layer->moves && layer->cells ) {
                    tile = tile << 15 ^ layer->cells[( z + layer->shiftZ ) % layer->rows * layer->cols + ( x + layer->shiftX ) % layer->cols];
                }
            }
            if ( how->seen ) {
                int at = z * how->seenCols + x;

                tile = tile << 1 | ( how->seen[at >> 3] >> ( at & 7 ) & 1 );
            }
            sum = ( sum ^ tile ) * 16777619u;
        }
    }
    return sum;
}

static unsigned SumOfGround( const mapView_t *view, const mapDrawing_t *how )
{
    int all[] = { view->map, view->room, view->bounds.x0, view->bounds.z0, view->bounds.x1, view->bounds.z1, how->w, how->h, how->size, how->left, how->top,
                  how->look, how->whole, how->seen != NULL, how->look == LOOK_FLAT ? how->startCount : 0 };

    return SumOfTiles( Lower_Sum( LOWER_SUM, all, sizeof( all ) ), view, how );
}

// What is marked on it: the party, the people, the chests and the rest.
static unsigned SumOfSigns( unsigned sum, const mapView_t *view, const mapDrawing_t *how )
{
    int all[] = { view->leaderX, view->leaderZ, view->direction, view->doorCount, how->chests, how->hidden, how->people, how->shops, how->trail != NULL };

    sum = Lower_Sum( sum, all, sizeof( all ) );
    sum = Lower_Sum( sum, view->marks, view->markCount * sizeof( *view->marks ) );
    return Lower_Sum( sum, view->services, view->serviceCount * sizeof( *view->services ) );
}

static unsigned Key( const lowerSheet_t *to )
{
    static unsigned sum;                        // of the map as it was when it could last be read
    unsigned        now = Clock_Microseconds();
    viewPlace_t     place;
    int             all[6] = { 0 };

    seenLast = isFresh;
    isMenu = Lower_Scene() == LOWER_MENU;
    memset( counters, 0, sizeof( counters ) );
    counterCount = 0;
    if ( MapView_ReadPlace( &place ) ) {
        placeMap = place.map;
        if ( !seenLast && place.map == have->place && place.room == ( have->view.world ? -1 : have->view.room ) ) {
            have->view.leaderX = all[4] = place.x;      // they may have walked on before the talk began, or walk in a scene
            have->view.leaderZ = all[5] = place.z;
        }
        partyX = place.x;
        partyZ = place.z;
    }
    if ( seenLast ) {
        mapDrawing_t how = HowFor( to, have );

        sum = SumOfSigns( SumOfGround( sawView, &how ), sawView, &how );
        isElsewhere = 0;
    } else if ( placeMap == have->place && !( MapView_IsDark() && !mapDark ) ) {
        isElsewhere = 0;
    } else if ( !isElsewhere ) {
        isElsewhere = 1;
        elsewhereAt = now;
    }
    hasMap = seenLast || ( have->place >= 0 && !( isElsewhere && now - elsewhereAt > MISSING_FOR ) );
    if ( hasMap && !( seenLast ? sawView->world : have->view.world ) ) {
        counterCount = MapPage_ReadCounters( counters );
    }
    partyCount = Lower_ReadParty( party );
    all[0] = hasMap ? sum : 0;
    all[1] = isMenu;
    all[2] = hasMap;
    all[3] = placeMap;
    return Lower_Sum( Lower_Sum( Lower_Sum( LOWER_SUM, all, sizeof( all ) ), counters, sizeof( counters ) ), party, partyCount * sizeof( *party ) );
}

static unsigned Stir( void )
{
    int all[] = { isMenu, placeMap, partyX, partyZ };

    return Lower_Sum( Lower_Sum( LOWER_SUM, all, sizeof( all ) ), party, partyCount * sizeof( *party ) );
}

/* ===== The picture ===== */

static void Begin( const lowerSheet_t *to )
{
    step = strips = 0;
    if ( !seenLast ) {
        return;
    }
    coming->view = *sawView;
    coming->how = HowFor( to, have );
    coming->sum = SumOfGround( sawView, &coming->how );
    if ( coming->room < coming->how.w * coming->how.h ) {
        free( coming->dots );
        coming->dots = malloc( coming->how.w * coming->how.h * sizeof( *coming->dots ) );
        coming->room = coming->dots ? coming->how.w * coming->how.h : 0;
    }
    if ( coming->sum == have->sum && have->place == sawView->map ) {
        have->view = coming->view;              // only the marks are others
        have->how = coming->how;
    } else if ( coming->dots ) {
        strips = coming->how.look == LOOK_FLAT ? FLAT_STRIPS : STRIPS;
    }
}

static void DrawStrip( int which )
{
    mapDrawing_t    how = coming->how;
    int             first = how.h * which / strips, end = how.h * ( which + 1 ) / strips;

    how.dots = &coming->dots[first * how.w];
    how.top += first;
    how.h = end - first;
    MapDraw_Ground( &how, &coming->view, &coming->view.bounds );
}

static void TakeGround( void )
{
    ground_t *old = have;

    coming->place = coming->view.map;
    isNewWorld = coming->view.world && ( old->place != coming->place || old->how.size != coming->how.size );
    have = coming;
    coming = old;
    strips = 0;
}

static void GroundShare( const void *on, int who, int row, int end )
{
    const lowerSheet_t  *to = on;
    int                 top = MapTop( to ), x;

    (void)who;
    for ( ; row < end; row++ ) {
        unsigned        *line = &to->dots[row * to->w];
        const unsigned  *from = &have->dots[( row - top ) * have->how.w];

        if ( row < top || row >= top + have->how.h || !hasMap ) {
            for ( x = 0; x < to->w; x++ ) {
                line[x] = LOWER_BACK;
            }
            continue;
        }
        for ( x = 0; x < to->w; x++ ) {
            line[x] = MapPage_Over( from[x], LOWER_BACK );
        }
    }
}

static void DrawSigns( const lowerSheet_t *to )
{
    mapDrawing_t how = have->how;

    how.dots = &to->dots[MapTop( to ) * to->w];
    if ( have->view.world ) {
        if ( sawSeen ) {
            MapWorld_Signs( &have->view, sawSeen, &how, to->by > 2 ? to->by - 1 : to->by, isNewWorld );
            isNewWorld = 0;
        }
        return;
    }
    how.mark = ( how.size >= 32 ? 7 : 5 ) * to->by;
    MapDraw_Signs( &how, &have->view, &have->view.bounds );
}

static void Darken( const lowerSheet_t *to )
{
    int at, end = ( MapTop( to ) + MapHeight( to ) ) * to->w;

    for ( at = MapTop( to ) * to->w; at < end; at++ ) {
        to->dots[at] = ( to->dots[at] >> 1 & 0x7F7F7F ) + ( to->dots[at] >> 3 & 0x1F1F1F );
    }
}

static void DrawHead( const lowerSheet_t *to )
{
    int by = to->by, right = to->w - 4 * by, i;

    Lower_Fill( to, 0, 0, to->w, MapTop( to ), STRIP_COLOUR );
    if ( placeMap >= 0 ) {
        Lower_Write( to, 5 * by, 3 * by, LETTERS_WHITE, MapView_PlaceName( placeMap ) );
    }
    for ( i = counterCount - 1; i >= 0; i-- ) {
        right -= (int)strlen( counters[i].text ) * MENU_LETTER_STEP * by;
        Lower_Write( to, right, 3 * by, LETTERS_WHITE, counters[i].text );
        right -= 11 * by;
        MapDraw_Mark( to->dots, to->w, to->h, counters[i].kind, right, 5 * by, 7 * by, by );
        right -= 10 * by;
    }
}

static void DrawParty( const lowerSheet_t *to )
{
    int by = to->by, top = to->h - FOOT * by, i;

    Lower_Fill( to, 0, top, to->w, FOOT * by, STRIP_COLOUR );
    for ( i = 0; i < partyCount; i++ ) {
        const lowerMember_t *who = &party[i];
        int                 left = to->w * i / PARTY_MOST + 5 * by, right = to->w * ( i + 1 ) / PARTY_MOST - 5 * by;

        Lower_Write( to, left, top + 3 * by, LETTERS_WHITE, who->name );
        Lower_States( to, left + ( (int)strlen( who->name ) * MENU_LETTER_STEP + 3 ) * by, top + 5 * by, who->states, 4 );
        Lower_WriteHp( to, right, top + 15 * by, who->hp, who->maxHp );
        Lower_Bar( to, left, top + 27 * by, right - left, 5 * by, who->maxHp > 0 ? (float)who->hp / who->maxHp : 0 );
    }
}

static lowerStep_t Step( const lowerSheet_t *to )
{
    if ( strips && step < strips ) {
        if ( !isFresh ) {
            return STEP_GIVEN_UP;               // the game's map may be gone. The old one is still whole
        }
        DrawStrip( step++ );
        if ( step == strips ) {
            TakeGround();
            step = 0;
        }
        return STEP_MORE;
    }
    if ( step == 0 ) {
        step = 1;
        Rows_Do( GroundShare, to, to->h, 64 );
        return STEP_MORE;
    }
    if ( hasMap ) {
        DrawSigns( to );
        if ( isMenu ) {
            Darken( to );
        }
    }
    DrawHead( to );
    DrawParty( to );
    return STEP_DONE;
}

const lowerPage_t lowerFieldPage = { Key, Stir, Begin, Step, 100000 };

void LowerMap_Forget( void )
{
    int i;

    for ( i = 0; i < 2; i++ ) {
        free( grounds[i].dots );
        grounds[i].dots = NULL;
        grounds[i].room = 0;
        grounds[i].place = -1;
        grounds[i].sum = 0;
    }
    sawSeen = NULL;
    isFresh = 0;
    placeMap = -1;
    strips = 0;
}
