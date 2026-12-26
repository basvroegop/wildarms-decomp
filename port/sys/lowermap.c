// lowermap.c -- the second screen while the party is on a map: the map of the room or of the world, as large as it fits, with the name of the place above it and
// the party below
//
// It is drawn as the maps above are (mapdraw.c, mapworld.c) and by the same settings: what has not been seen, the chests, the people, the shops. Of the
// world without the Magic Map there is only what the party has been near. Where it is dark and the maps are off in the dark, there is none here either.
//
// The ground is what takes time, so it is made in strips, one in each frame, and kept: all of the room when that is not too large, else the party's part of it,
// larger than what is shown. On a copy of it come the marks, the way that they came and the names (drawn_t). That is made anew up to ten times a second, when
// there is something new on it.
//
// Whoever walks about, the leader and the people, is not on it. They are put into each picture by themselves, at the place they have in that frame, between
// two dots of the screen if need be; so they glide. In a picture that has the same map nothing is drawn but the spots where they were and are. A map that does not fit
// goes along under the leader when he comes too far from its middle, and then the whole of the picture is copied: that is all the more that it takes.
//
// The ground is read from the game, and that is only there while the party walks about. In a talk, a scene, a menu or a shop the last map stays. The leader is
// seen walking in a scene too; the people are not.
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "lowertouch.h"
#include "maplabels.h"

#define TILE            16                      // dots of the game
#define HEAD            17                      // of the console's dots: the line with the name,
#define FOOT            34                      // and the party
#define SIZE_LEAST      16                      // dots of the screen for a tile: a room for which they are too many moves
#define SIZE_MOST       48
#define STRIP_DOTS      ( 1240 * 110 )          // of the ground in one frame,
#define FLAT_DOTS       ( 1240 * 440 )          // and by LOOK_FLAT, which works out for each strip where the ground is
#define SPARE           400                     // so much more of the ground there is on each side of what is shown,
#define SPARE_LEAST     200                     // and another part is made when there is less
#define MISSING_FOR     ( 1000 * 1000u )        // microseconds that the party is elsewhere before their old map goes
#define STRIP_COLOUR    0x181828
#define STILL_FOR       3                       // frames
#define FINE            4096                    // parts of one of the game's dots
#define NOWHERE         INT_MIN
#define WORLD_MARK      5

typedef struct {
    mapView_t       view;
    mapDrawing_t    how;                        // of the part of the map that there is, its dots still NULL
    int             place;                      // the map it is of; -1: there is none
    unsigned        sum;                        // what the ground depends on
    unsigned        *dots;                      // how.w x how.h
    int             room;                       // of them, that is
} ground_t;

static ground_t         grounds[2] = { { .place = -1 }, { .place = -1 } };
static ground_t         *have = &grounds[0], *coming = &grounds[1];

// The ground with all that stands still on it, and the two strips above and below the map; as it is shown, or being made.
typedef struct {
    int             hasMap, isMenu;
    int             place, room, isWorld;
    viewRoom_t      bounds;
    mapDrawing_t    how;                        // its dots: how.w x how.h, all of them covered
    int             space;                      // of them, that is
    unsigned        *rim;                       // the strips, the upper one first
    int             rimSpace;
} drawn_t;

static drawn_t          drawns[2];
static drawn_t          *shown = &drawns[0], *making = &drawns[1];
static unsigned         number;                 // of what is shown, 0: nothing

// Somebody who walks about, on the map of the screen.
typedef struct {
    float           x, z;                       // in dots of the screen, from the corner of the whole room
    int             isLeader, direction;
} mover_t;

static mover_t          movers[LOWER_MOVERS];
static int              moverCount;
static int              lookX, lookZ;           // the first dot of the room that is shown
static int              leaderX, leaderZ, fineX, fineZ, stillX, stillZ;        // where he was in the last frame, and for how long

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
static int              hasOpeners;             // "Menu" and "Tools"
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

static int Between( int value, int least, int most )
{
    return value < least ? least : value > most ? most : value;
}

// The first dot of the room that is shown, first being that of the last picture: it stays as long as the party is not too far from the middle.
static int FirstShown( int first, int leader, int size, int all )
{
    return all <= size ? ( all - size ) / 2 : Between( Between( first, leader - size * 5 / 8, leader - size * 3 / 8 ), 0, all - size );
}

// The same of the part of the ground that there is, part dots long, which stays as long as there is some to spare on both sides.
static int FirstOfPart( int first, int isSame, int leader, int size, int part, int all )
{
    int from = leader - size / 2 - SPARE_LEAST, to = leader + size / 2 + SPARE_LEAST;

    if ( all <= size ) {
        return ( all - size ) / 2;
    }
    if ( isSame && ( first <= from || first == 0 ) && ( first + part >= to || first + part == all ) ) {
        return first;
    }
    return LargeMap_First( leader, part, all );
}

static int PartOf( int size, int all )
{
    return all <= size ? size : all < size + 2 * SPARE ? all : size + 2 * SPARE;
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
    int             isSame, allW, allH;

    how.dots = NULL;
    how.apart = 1;
    how.size = SizeFor( to, view );
    allW = ( view->bounds.x1 - view->bounds.x0 ) * how.size;
    allH = ( view->bounds.z1 - view->bounds.z0 ) * how.size;
    how.w = PartOf( to->w, allW );
    how.h = PartOf( MapHeight( to ), allH );
    how.mark = 0;
    how.line = to->by / 2 + 1;
    how.symbol = to->by > 1 ? to->by - 1 : 1;
    if ( view->world ) {
        how.look = LOOK_TILES;
        how.whole = 0;
        how.seen = mapAll || !IsSeenOnly() ? NULL : sawSeen->tiles;
    }
    isSame = on->place == view->map && on->view.room == view->room && on->how.size == how.size && on->how.w == how.w && on->how.h == how.h;
    how.left = FirstOfPart( on->how.left, isSame, ( view->leaderX - view->bounds.x0 * TILE ) * how.size / TILE, to->w, how.w, allW );
    how.top = FirstOfPart( on->how.top, isSame, ( view->leaderZ - view->bounds.z0 * TILE ) * how.size / TILE, MapHeight( to ), how.h, allH );
    return how;
}

/* ===== What it depends on ===== */

// The tiles that there are: which pictures they have, and whether they have been seen.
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

// What is marked on it: the chests, the last steps and the rest, but nobody who walks about.
static unsigned SumOfSigns( unsigned sum, const mapView_t *view, const mapDrawing_t *how )
{
    int all[] = { view->doorCount, how->chests, how->hidden, how->shops, how->trail ? how->trail->last : -1, how->trail ? how->trail->count : 0 }, i;

    sum = Lower_Sum( sum, all, sizeof( all ) );
    for ( i = 0; i < view->markCount; i++ ) {
        if ( view->marks[i].kind != MARK_PERSON ) {
            sum = Lower_Sum( sum, &view->marks[i], sizeof( *view->marks ) );
        }
    }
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
    hasOpeners = !isMenu && secondButtons && ( lowerTakes & TAKES_MENU );
    memset( counters, 0, sizeof( counters ) );
    counterCount = 0;
    if ( MapView_ReadPlace( &place ) ) {
        placeMap = place.map;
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
    all[4] = LowerTouch_Key();
    all[5] = hasOpeners;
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
        strips = coming->how.w * coming->how.h / ( coming->how.look == LOOK_FLAT ? FLAT_DOTS : STRIP_DOTS ) + 1;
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

static int MakeRoom( unsigned **dots, int *space, int wanted )
{
    if ( *space < wanted ) {
        free( *dots );
        *dots = malloc( wanted * sizeof( **dots ) );
        *space = *dots ? wanted : 0;
    }
    return *space != 0;
}

static void GroundShare( const void *unused, int who, int row, int end )
{
    int at;

    (void)unused;
    (void)who;
    for ( at = row * have->how.w; at < end * have->how.w; at++ ) {
        making->how.dots[at] = MapPage_Over( have->dots[at], LOWER_BACK );
    }
}

static int TakeCopy( void )
{
    unsigned *dots = making->how.dots;

    if ( !MakeRoom( &dots, &making->space, have->how.w * have->how.h ) ) {
        making->how.dots = NULL;
        return 0;
    }
    making->how = have->how;
    making->how.dots = dots;
    making->place = have->place;
    making->room = have->view.world ? -1 : have->view.room;
    making->isWorld = have->view.world;
    making->bounds = have->view.bounds;
    Rows_Do( GroundShare, NULL, have->how.h, 64 );
    return 1;
}

static void DrawSigns( const lowerSheet_t *to )
{
    mapDrawing_t *how = &making->how;

    if ( making->isWorld ) {
        int by = to->by > 2 ? to->by - 1 : to->by;

        if ( sawSeen ) {
            MapWorld_Signs( &have->view, sawSeen, how, by, isNewWorld );
            isNewWorld = 0;
        }
        how->mark = WORLD_MARK * by;
        return;
    }
    how->mark = ( how->size >= 32 ? 7 : 5 ) * to->by;
    MapDraw_Signs( how, &have->view, &have->view.bounds );
}

// The buttons for a finger, at the right end of the line. "Quick" goes when there is no room for it.
#define BUTTONS         3
#define BUTTON_GAP      2                       // of the console's dots
#define BELOW           9                       // and so much below the line they still take a finger: it is only 4 mm high

static int PutButtons( const lowerSheet_t *to, lowerButton_t buttons[BUTTONS] )
{
    static const lowerOn_t  what[BUTTONS] = { ON_QUICK, ON_STATES, ON_SPEED };
    int                     by = to->by, right = to->w - 3 * by, needed = placeMap < 0 ? 0 : (int)strlen( MapView_PlaceName( placeMap ) ) * MENU_LETTER_STEP + 8, i, first, count = 0;

    if ( !secondButtons ) {
        return 0;
    }
    for ( i = 0; i < counterCount; i++ ) {
        needed += (int)strlen( counters[i].text ) * MENU_LETTER_STEP + 21;
    }
    for ( i = 0; i < BUTTONS; i++ ) {
        needed += LowerTouch_WidthOf( what[i] ) + BUTTON_GAP;
    }
    first = needed * by > to->w;
    for ( i = first; i < BUTTONS; i++ ) {
        int             w = LowerTouch_WidthOf( what[i] ) * by;
        lowerButton_t   button = { what[i], right - w, by, w, ( HEAD - 2 ) * by };

        buttons[count++] = button;
        right -= w + BUTTON_GAP * by;
    }
    return count;
}

static void DrawHead( const lowerSheet_t *to )
{
    lowerButton_t   buttons[BUTTONS];
    int             by = to->by, right, i, count = PutButtons( to, buttons );

    Lower_Fill( to, 0, 0, to->w, to->h, STRIP_COLOUR );
    for ( i = 0; i < count; i++ ) {
        LowerTouch_DrawButton( to, &buttons[i], 1 );
    }
    right = count ? buttons[count - 1].x - 6 * by : to->w - 3 * by;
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

// Two more at the ends of the party's strip, large ones: they open the main menu and the tools, while that menu is below as well.
#define OPENERS         2
#define OPENER_W        46

static int PutOpeners( const lowerSheet_t *to, int top, lowerButton_t buttons[OPENERS] )
{
    int             by = to->by, w = OPENER_W * by;
    lowerButton_t   menu = { ON_MENU, 2 * by, top + 2 * by, w, ( FOOT - 4 ) * by }, tools = { ON_PARTY, to->w - w - 2 * by, top + 2 * by, w, ( FOOT - 4 ) * by };

    buttons[0] = menu;
    buttons[1] = tools;
    return hasOpeners ? OPENERS : 0;
}

static void DrawParty( const lowerSheet_t *to )
{
    lowerButton_t   buttons[OPENERS];
    int             by = to->by, i, count = PutOpeners( to, 0, buttons ), first = count ? ( OPENER_W + 1 ) * by : 0, wide = to->w - 2 * first;

    Lower_Fill( to, 0, 0, to->w, to->h, STRIP_COLOUR );
    for ( i = 0; i < count; i++ ) {
        LowerTouch_DrawButton( to, &buttons[i], 0 );
    }
    for ( i = 0; i < partyCount; i++ ) {
        const lowerMember_t *who = &party[i];
        int                 left = first + wide * i / PARTY_MOST + 5 * by, right = first + wide * ( i + 1 ) / PARTY_MOST - 5 * by;

        Lower_Write( to, left, 3 * by, LETTERS_WHITE, who->name );
        Lower_States( to, left + ( (int)strlen( who->name ) * MENU_LETTER_STEP + 3 ) * by, 5 * by, who->states, count ? 1 : 4 );
        Lower_WriteHp( to, right, 15 * by, who->hp, who->maxHp );
        Lower_Bar( to, left, 27 * by, right - left, 5 * by, who->maxHp > 0 ? (float)who->hp / who->maxHp : 0 );
    }
}

static void DrawRim( const lowerSheet_t *to )
{
    lowerSheet_t strip = { making->rim, to->w, MapTop( to ), to->by };

    DrawHead( &strip );
    strip.dots += strip.w * strip.h;
    strip.h = FOOT * to->by;
    DrawParty( &strip );
}

static lowerStep_t Step( const lowerSheet_t *to )
{
    drawn_t *old = shown;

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
        making->hasMap = hasMap && have->dots != NULL && TakeCopy();
        making->isMenu = isMenu;
        return STEP_MORE;
    }
    if ( step == 1 ) {
        step = 2;
        if ( making->hasMap ) {
            DrawSigns( to );
            return STEP_MORE;
        }
    }
    if ( !MakeRoom( &making->rim, &making->rimSpace, ( HEAD + FOOT ) * to->by * to->w ) ) {
        return STEP_GIVEN_UP;
    }
    DrawRim( to );
    if ( !making->hasMap || !old->hasMap || old->place != making->place || old->room != making->room || old->how.size != making->how.size ) {
        lookX = lookZ = NOWHERE;            // another room: he is in the middle of it
        moverCount = 0;
        stillX = stillZ = 0;
    }
    shown = making;
    making = old;
    number++;
    return STEP_DONE;
}

/* ===== In each frame: whoever walks about ===== */

// The part of a dot that belongs to a place. Of somebody who walks against a wall the game counts parts on that never come to a step: he does not move.
static int PartOfDot( int place, int part, int *last, int *lastPart, int *still )
{
    *still = place == *last ? *still + 1 : 0;
    *last = place;
    if ( *still < STILL_FOR ) {
        *lastPart = part;
    }
    return *lastPart;
}

static float OnRoom( int place, int part, int first )
{
    return ( place - first * TILE + part / (float)FINE ) * shown->how.size / TILE;
}

static void AddMover( float x, float z, int isLeader, int direction )
{
    const mover_t of = { x, z, isLeader, direction };

    if ( moverCount < LOWER_MOVERS ) {
        movers[moverCount++] = of;
    }
}

static void FindMovers( void )
{
    mapDrawing_t    how = shown->how;
    viewPlace_t     place;
    int             partX, partZ, unused, i;

    if ( !MapView_ReadPlace( &place ) || place.map != shown->place || place.room != shown->room ) {
        return;                                 // they stay where they were seen last
    }
    if ( isFresh ) {
        moverCount = 0;
        how.people = sawHow.people;
        how.whole = sawHow.whole;
        how.seen = sawHow.seen;
        how.seenCols = sawHow.seenCols;
        for ( i = 0; i < sawView->markCount && moverCount < LOWER_MOVERS - 1; i++ ) {
            const viewMark_t *mark = &sawView->marks[i];

            if ( mark->kind == MARK_PERSON && MapDraw_MarkPlace( &how, &shown->bounds, mark, &unused, &unused ) ) {
                MapView_ReadPart( mark->actor, &partX, &partZ );
                AddMover( OnRoom( mark->x, partX, shown->bounds.x0 ), OnRoom( mark->z, partZ, shown->bounds.z0 ), 0, 0 );
            }
        }
    } else if ( moverCount && movers[moverCount - 1].isLeader ) {
        moverCount--;
    }
    MapView_ReadPart( -1, &partX, &partZ );
    partX = PartOfDot( place.x, partX, &leaderX, &fineX, &stillX );
    partZ = PartOfDot( place.z, partZ, &leaderZ, &fineZ, &stillZ );
    if ( place.x >= shown->bounds.x0 * TILE && place.x < shown->bounds.x1 * TILE && place.z >= shown->bounds.z0 * TILE && place.z < shown->bounds.z1 * TILE ) {
        AddMover( OnRoom( place.x, partX, shown->bounds.x0 ), OnRoom( place.z, partZ, shown->bounds.z0 ), 1, MapView_LeaderDirection() );
    }
}

// What is shown of the room: along with the leader, as far as there is ground.
static void Look( const lowerSheet_t *to )
{
    const mapDrawing_t  *how = &shown->how;
    int                 allW = ( shown->bounds.x1 - shown->bounds.x0 ) * how->size, allH = ( shown->bounds.z1 - shown->bounds.z0 ) * how->size;

    if ( moverCount && movers[moverCount - 1].isLeader ) {
        const mover_t *leader = &movers[moverCount - 1];

        if ( lookX == NOWHERE ) {
            lookX = (int)leader->x - to->w / 2;
            lookZ = (int)leader->z - MapHeight( to ) / 2;
        }
        lookX = FirstShown( lookX, (int)leader->x, to->w, allW );
        lookZ = FirstShown( lookZ, (int)leader->z, MapHeight( to ), allH );
    } else if ( lookX == NOWHERE ) {
        lookX = how->left + ( how->w - to->w ) / 2;
        lookZ = how->top + ( how->h - MapHeight( to ) ) / 2;
    }
    lookX = Between( lookX, how->left, how->left + how->w - to->w );
    lookZ = Between( lookZ, how->top, how->top + how->h - MapHeight( to ) );
}

static unsigned Place( const lowerSheet_t *to )
{
    unsigned sum = Lower_Sum( LOWER_SUM, &number, sizeof( number ) );

    if ( !shown->hasMap ) {
        return sum;
    }
    FindMovers();
    Look( to );
    sum = Lower_Sum( Lower_Sum( sum, &lookX, sizeof( lookX ) ), &lookZ, sizeof( lookZ ) );
    return Lower_Sum( sum, movers, moverCount * sizeof( *movers ) );
}

static void DarkenLine( unsigned *dots, int count )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        dots[i] = ( dots[i] >> 1 & 0x7F7F7F ) + ( dots[i] >> 3 & 0x1F1F1F );
    }
}

static const unsigned *LineOfMap( int row )
{
    const mapDrawing_t *how = &shown->how;

    return &how->dots[( lookZ - how->top + row ) * how->w + lookX - how->left];
}

static void WholeShare( const void *on, int who, int row, int end )
{
    const lowerSheet_t  *to = on;
    int                 top = MapTop( to ), below = top + MapHeight( to ), x;

    (void)who;
    for ( ; row < end; row++ ) {
        unsigned *line = &to->dots[row * to->w];

        if ( row < top || row >= below ) {
            memcpy( line, &shown->rim[( row < top ? row : row - below + top ) * to->w], to->w * sizeof( *line ) );
        } else if ( shown->hasMap ) {
            memcpy( line, LineOfMap( row - top ), to->w * sizeof( *line ) );
        } else {
            for ( x = 0; x < to->w; x++ ) {
                line[x] = LOWER_BACK;
            }
        }
    }
}

// The dots that somebody takes, of the map's place.
static lowerPart_t SpotOf( const lowerSheet_t *to, const mover_t *who )
{
    int         reach = shown->how.mark * 2 + 2, x = (int)who->x - lookX, z = (int)who->z - lookZ, h = MapHeight( to );
    lowerPart_t spot = { Between( x - reach, 0, to->w ), Between( z - reach, 0, h ), Between( x + reach, 0, to->w ), Between( z + reach, 0, h ) };

    return spot;
}

static void Put( const lowerSheet_t *to, lowerHas_t *has )
{
    mapDrawing_t    on = shown->how;
    int             top = MapTop( to ), i, row;

    if ( has->number != number || has->left != lookX || has->top != lookZ ) {
        Rows_Do( WholeShare, to, to->h, 64 );
    } else {
        for ( i = 0; i < has->count; i++ ) {
            const lowerPart_t *spot = &has->spots[i];

            for ( row = spot->y0; row < spot->y1; row++ ) {
                memcpy( &to->dots[( top + row ) * to->w + spot->x0], LineOfMap( row ) + spot->x0, ( spot->x1 - spot->x0 ) * sizeof( *to->dots ) );
            }
        }
    }
    has->number = number;
    has->left = lookX;
    has->top = lookZ;
    has->down = top;
    has->count = shown->hasMap ? moverCount : 0;
    on.dots = &to->dots[top * to->w];
    on.w = to->w;
    on.h = MapHeight( to );
    for ( i = 0; i < has->count; i++ ) {
        has->spots[i] = SpotOf( to, &movers[i] );
        if ( movers[i].isLeader ) {
            MapDraw_LeaderAt( &on, movers[i].x - lookX, movers[i].z - lookZ, movers[i].direction );
        } else {
            MapDraw_PersonAt( &on, movers[i].x - lookX, movers[i].z - lookZ );
        }
    }
    if ( shown->isMenu && shown->hasMap ) {     // the next one begins anew: nobody walks behind a menu
        DarkenLine( on.dots, on.w * on.h );
        has->number = 0;
    }
}

static lowerSpot_t At( const lowerSheet_t *to, int x, int y )
{
    lowerButton_t   buttons[BUTTONS], openers[OPENERS];
    lowerSpot_t     on = { ON_NOTHING, 0 };
    int             count = PutButtons( to, buttons ), i;

    for ( i = 0; i < count; i++ ) {
        if ( x >= buttons[i].x && x < buttons[i].x + buttons[i].w && y < ( HEAD + BELOW ) * to->by ) {
            on.what = buttons[i].what;
        }
    }
    count = PutOpeners( to, to->h - FOOT * to->by, openers );
    for ( i = 0; i < count; i++ ) {
        if ( y >= openers[i].y && x >= openers[i].x && x < openers[i].x + openers[i].w ) {
            on.what = openers[i].what;
        }
    }
    return on;
}

const lowerPage_t lowerFieldPage = { Key, Stir, Begin, Step, 100000, Place, Put, At };

void LowerMap_Forget( void )
{
    int i;

    for ( i = 0; i < 2; i++ ) {
        free( grounds[i].dots );
        grounds[i].dots = NULL;
        grounds[i].room = 0;
        grounds[i].place = -1;
        grounds[i].sum = 0;
        free( drawns[i].how.dots );
        free( drawns[i].rim );
        memset( &drawns[i], 0, sizeof( drawns[i] ) );
    }
    moverCount = 0;
    sawSeen = NULL;
    isFresh = 0;
    placeMap = -1;
    strips = 0;
}
