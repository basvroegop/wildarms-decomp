// minimap.c -- two maps for the player, both options that are off at first: a small one in a corner while the party walks about, and a
// large one of the same room on a button, at first Select (largemap.c)
//
// There are three looks to choose from, and chests, hidden items and people are marked when the player wants that. Both maps are drawn
// over the picture on its way to the screen: neither the console's memory nor its video memory has them. What they show is read from
// the game (port/game/mapview.c, treasure.c) and drawn by mapdraw.c.
//
// They show no more than the player has seen: a tile appears when it has been in the picture. That is kept with the save (seen.c).
// Or they show whole rooms, when the player wants that: then the rest is see-through, with all that is marked in it.
// On the world map there is no small one, and the button opens that of the world (mapworld.c) for a party that has the Magic Map. The game
// itself opens its own there with Select, and then that of the port comes too.
//
// A counter tells how many of the place's chests are open: below or above the small map, over the large one. And the large one can
// tell what is in them (maplabels.c).
//
// The game is one picture ahead of the screen: when it waits for the screen, it has put together the picture that appears after the
// next one. So the small map of now waits for its picture too.
//
// The large one holds the game as the settings menu does (pause.c, mappage.c). Its button, and one that hides the small one and shows it
// again, are rows of the game's "Controller Config." (port/game/controller.c). The game does not get them, but only where they do something: in
// a menu or a battle such a button is what it always was. Two exceptions. One that a save has as the only one of an action stays the
// game's (as in forward.c). And pressed with others of the six that lead back to the title it is the game's too.
#include <string.h>
#include "port.h"
#include "largemap.h"
#include "mapdraw.h"
#include "../include/controller.h"
#include "mappage.h"
#include "seen.h"
#include "trail.h"
#include "../include/state.h"

int                 smallMap;                   // 0: none, then the corners as in settings.c
int                 largeMap;                   // 1: its button opens it
int                 mapButtons[2][2] = { { NUMBER_SELECT } };       // to open the large one, to switch the small one
int                 mapLook;                    // as mapdraw.h has them
int                 mapRooms;                   // 1: all of a room, 0: what has been seen of it
int                 mapChests;                  // MAPCHESTS_OFF to MAPCHESTS_HIDDEN
int                 mapPeople;                  // 1: they are marked
int                 mapCount, mapContents;      // 1: how many chests there are, and what is in them
int                 mapPlaces = 1;              // 1: how many there are in each place of the world, when chests are marked
int                 mapTrail;                   // 1: the party's last steps are on them
int                 worldMapEarly;              // 1: the world's also without the Magic Map. The party still has none
int                 mapAll;                     // from a test only (play.c): all of the room, seen or not

int                 mapAsked;                   // the game was about to show its own Magic Map, and this one comes instead (before.S)

static mapView_t    view;

static seenMap_t    *seen;                      // of the map the party is on

/* ===== What the player has seen (seen.c keeps it) ===== */

// The tiles in the picture now. A wider one shows more at the sides, as far as the room goes.
static void NoteSeen( void )
{
    int cols = view.layers[0].cols, x, z;
    int x0 = view.seen.x0 - wideBy / 16, x1 = view.seen.x1 + wideBy / 16, z0 = view.seen.z0, z1 = view.seen.z1;

    x0 = x0 > view.bounds.x0 ? x0 : view.bounds.x0;
    z0 = z0 > view.bounds.z0 ? z0 : view.bounds.z0;
    x1 = x1 < view.bounds.x1 ? x1 : view.bounds.x1;
    z1 = z1 < view.bounds.z1 ? z1 : view.bounds.z1;
    for ( z = z0; z < z1; z++ ) {
        for ( x = x0; x < x1; x++ ) {
            seen->tiles[( z * cols + x ) >> 3] |= 1 << ( ( z * cols + x ) & 7 );
        }
    }
}

// Two of the looks have to know what is ground, and find it by walking from the doors. That does not come to where the party gets by a
// jump, the Grapple or a platform. So such a place is kept as one more to begin from: once there, it stays on the map.
static void NoteStart( void )
{
    static int  lastX, lastZ, lastMap = -1;
    STATE_OUT( "saves a second look", lastX, lastZ, lastMap );
    mapStart_t  here = { view.leaderX, view.leaderZ, view.height };

    if ( mapLook == LOOK_TILES ) {
        lastMap = -1;
        return;
    }
    if ( lastMap == view.map && lastX == here.x >> 3 && lastZ == here.z >> 3 ) {
        return;
    }
    lastMap = view.map;
    lastX = here.x >> 3;
    lastZ = here.z >> 3;
    if ( seen->startCount < SEEN_STARTS && MapDraw_IsNewGround( &view, &view.bounds, seen->starts, seen->startCount ) ) {
        seen->starts[seen->startCount++] = here;
    }
}

/* ===== What both maps have in common ===== */

static mapDrawing_t Drawing( void )
{
    return (mapDrawing_t){
        .look = mapLook, .seen = mapAll ? NULL : seen->tiles, .seenCols = view.layers[0].cols, .whole = mapRooms,
        .chests = mapChests != MAPCHESTS_OFF, .hidden = mapChests == MAPCHESTS_HIDDEN, .people = mapPeople,
        .trail = mapTrail ? Trail_Get() : NULL, .starts = seen->starts, .startCount = seen->startCount
    };
}

/* ===== The small map ===== */

#define SMALL_W         80                      // of the console's dots, at most: a room that is smaller has a smaller map
#define SMALL_H         60
#define SMALL_TILE      2
#define SMALL_MARGIN    7
#define SMALL_EDGE      0x181820

#define COUNT_H         9                       // the strip: a line above and below its figures
#define FIGURE_W        4
#define FIGURE_H        7
#define FIGURE_STEP     5
#define COUNT_MARK      5                       // the chest beside them, with an edge of 1
#define COUNT_GAP       4                       // between two counters

typedef struct {
    int         w, h, by;                       // of the console's dots, by times as many each; w 0: there is none
    unsigned    dots[SMALL_W * FINE_MOST * SMALL_H * FINE_MOST];
    int         countW;                         // of the strip with the counters, COUNT_H high; 0: there is none
    unsigned    count[SMALL_W * FINE_MOST * COUNT_H * FINE_MOST];
} small_t;

static small_t      smalls[3];
static small_t      *next = &smalls[0], *ready = &smalls[1], *shown = &smalls[2];   // of the game's picture, of the one before, on the screen

// The game's letters are too large for it. A digit of 16 for each row, "0" to "9" and "/".
static const char *const figures[11] = {
    "6999996", "2622227", "691248F", "6916196", "26AAF22", "F8E1196", "688E996", "F112244", "6996996", "6997116", "1122448"
};

static void DrawFigure( unsigned *dots, int w, int left, int by, char c )
{
    const char  *rows = figures[c == '/' ? 10 : c - '0'];
    int         x, y;

    for ( y = 0; y < FIGURE_H * by; y++ ) {
        int row = rows[y / by] >= 'A' ? rows[y / by] - 'A' + 10 : rows[y / by] - '0';

        for ( x = 0; x < FIGURE_W * by; x++ ) {
            if ( row >> ( FIGURE_W - 1 - x / by ) & 1 ) {
                dots[( by + y ) * w + left + x] = 0xF8F8F8;
            }
        }
    }
}

static void DrawCount( int by )
{
    counter_t   counters[2];
    int         count = MapPage_ReadCounters( counters ), w = 0, x = 0, i, at;

    for ( i = 0; i < count; i++ ) {
        w += ( i ? COUNT_GAP : 0 ) + COUNT_MARK + 4 + (int)strlen( counters[i].text ) * FIGURE_STEP;
    }
    next->countW = w <= SMALL_W ? w : 0;
    w = next->countW * by;
    for ( i = 0; i < w * COUNT_H * by; i++ ) {
        next->count[i] = SMALL_EDGE;
    }
    for ( i = 0; i < count && w; i++ ) {
        x += ( i ? COUNT_GAP : 0 ) + 2;
        MapDraw_Mark( next->count, w, COUNT_H * by, counters[i].kind, x * by, 2 * by, COUNT_MARK * by, by );
        x += COUNT_MARK + 2;
        for ( at = 0; counters[i].text[at]; at++, x += FIGURE_STEP ) {
            DrawFigure( next->count, w, x * by, by, counters[i].text[at] );
        }
    }
}

static void DrawSmall( void )
{
    const viewRoom_t    *part = &view.bounds;
    int                 by = fineBy, size = SMALL_TILE * by;
    int                 allW = ( part->x1 - part->x0 ) * size, allH = ( part->z1 - part->z0 ) * size;
    mapDrawing_t        to = Drawing();

    to.dots = next->dots;
    to.size = size;
    to.mark = 3 * by;
    to.line = by > 1 ? by / 2 : 1;
    next->by = by;
    next->w = ( allW < SMALL_W * by ? allW : SMALL_W * by ) / by;
    next->h = ( allH < SMALL_H * by ? allH : SMALL_H * by ) / by;
    to.w = next->w * by;
    to.h = next->h * by;
    to.left = LargeMap_First( ( view.leaderX - part->x0 * 16 ) * size / 16, to.w, allW );
    to.top = LargeMap_First( ( view.leaderZ - part->z0 * 16 ) * size / 16, to.h, allH );
    MapDraw( &to, &view, part );
    DrawCount( by );
}

void MiniMap_NextPicture( void )
{
    small_t *old = shown;

    shown = ready;
    ready = old;
    ready->w = 0;
}

// Into one row of a picture for the screen, of w x h of the console's dots, by times as many across and down.
void MiniMap_DrawSmall( unsigned *dots, int row, int w, int h, int by )
{
    int isLeft = smallMap == SMALLMAP_UPPER_LEFT || smallMap == SMALLMAP_LOWER_LEFT;
    int isUpper = smallMap == SMALLMAP_UPPER_LEFT || smallMap == SMALLMAP_UPPER_RIGHT;
    int left, top, x, y;

    if ( !shown->w || shown->by != by || !smallMap || w < 320 || h > 256 ) {
        return;
    }
    left = isLeft ? SMALL_MARGIN : w - SMALL_MARGIN - shown->w;
    top = isUpper ? SMALL_MARGIN : h - SMALL_MARGIN - shown->h;
    y = row - ( isUpper ? top + shown->h + 1 : top - 1 - COUNT_H ) * by;
    if ( shown->countW && y >= 0 && y < COUNT_H * by ) {
        x = ( isLeft ? SMALL_MARGIN - 1 : w - SMALL_MARGIN + 1 - shown->countW ) * by;
        memcpy( &dots[x], &shown->count[y * shown->countW * by], shown->countW * by * sizeof( *dots ) );
        return;
    }
    y = row - top * by;
    if ( y < -by || y >= ( shown->h + 1 ) * by ) {
        return;
    }
    for ( x = -by; x < ( shown->w + 1 ) * by; x++ ) {
        unsigned *to = &dots[left * by + x];

        if ( x < 0 || y < 0 || x >= shown->w * by || y >= shown->h * by ) {
            *to = SMALL_EDGE;
            continue;
        }
        *to = MapPage_Over( shown->dots[y * shown->w * by + x], *to >> 2 & 0x3F3F3F );     // where there is no map, the game's picture, dark
    }
}

/* ===== The large map ===== */

static int          asked;                      // its button has been pressed
static int          isOpening;                  // it waits until the leader stands (pause.c)

/* ===== The buttons ===== */

enum { ROW_LARGE, ROW_SMALL, ROWS };            // of mapButtons

static int          works[ROWS];                // pressed now it would do something
static int          isHidden;                   // the small one, by its button. The setting stays: it says where the map is

static unsigned ButtonsOf( int row )
{
    return Input_ButtonOf( mapButtons[row][0] ) | Input_ButtonOf( mapButtons[row][1] );
}

unsigned MiniMap_Buttons( void )
{
    return ButtonsOf( ROW_LARGE );
}

static void Use( int row )
{
    if ( row == ROW_LARGE ) {
        asked = 1;
    } else {
        isHidden = !isHidden;
        Log_Print( LOG_SYS, "map: the small one is %s", isHidden ? "hidden" : "there" );
    }
}

// A stick pressed counts when it is let go: until then it may become the press of both, for the settings menu.
unsigned MiniMap_Look( unsigned held )
{
    static int  wasHeld[ROWS], isMine[ROWS], waits[ROWS];
    STATE_OUT( "of the buttons that are held now", wasHeld, isMine, waits );
    unsigned    kept = 0, needed, buttons, now, others;
    int         row;

    if ( setMenuOpen || !Program_IsPlayed() ) {
        return held;
    }
    needed = Controller_Needs( ( ButtonsOf( ROW_LARGE ) | ButtonsOf( ROW_SMALL ) | Forward_Taken() ) & GAME_BUTTONS );
    for ( row = 0; row < ROWS; row++ ) {
        buttons = ButtonsOf( row ) & ~needed;
        now = held & buttons;
        others = held & TO_TITLE & ~buttons;
        if ( row == ROW_LARGE && others ) {
            isOpening = 0;
        }
        if ( !now || others || ( held & BOTH_STICKS ) == BOTH_STICKS ) {
            if ( waits[row] && !now && !others && works[row] ) {
                Use( row );
            }
            isMine[row] = waits[row] = 0;
        } else if ( !wasHeld[row] && works[row] ) {
            isMine[row] = 1;
            waits[row] = ( now & BOTH_STICKS ) != 0;
            if ( !waits[row] ) {
                Use( row );
            }
        }
        wasHeld[row] = now != 0;
        kept |= isMine[row] ? buttons : 0;
    }
    return held & ~kept;
}

/* ===== At each picture of the game ===== */

static int          isSafe;

// When the leader stands.
static void RunLarge( void )
{
    mapDrawing_t how;

    if ( !Pause_IsReady() ) {
        isOpening = 1;
        return;
    }
    Log_Print( LOG_SYS, "map: room %d of map %d", view.room, view.map );
    mapAsked = 0;
    if ( view.world ) {
        MapWorld_Run( &view );
    } else {
        how = Drawing();
        LargeMap_Run( &view, &how );
    }
    Log_Print( LOG_SYS, "map: the game goes on" );
}

static void Frame( void )
{
    static int          wasStarting;
    STATE_PART( 1, wasStarting );
    const unsigned char *save;
    viewPlace_t         place;
    static int          lastSmallMap;
    STATE_OUT( "a setting", lastSmallMap );
    int                 isStarting, isWanted = asked || isOpening;
    small_t             *old = ready;

    ready = next;
    next = old;
    next->w = 0;
    works[ROW_LARGE] = works[ROW_SMALL] = asked = isOpening = 0;
    mapAsked -= mapAsked > 0;
    if ( !Program_IsPlayed() ) {
        return;
    }
    save = MapView_StartedWith( &isStarting );          // also with the maps off: the next save is to keep what this one has
    if ( isStarting && !wasStarting ) {
        Seen_Forget();
        Trail_Forget();
        if ( save ) {
            Seen_Load( save );
        }
    }
    wasStarting = isStarting;
    if ( smallMap != lastSmallMap || !ButtonsOf( ROW_SMALL ) ) {        // who sets it, or could not get it back, is to see it
        isHidden = 0;
    }
    lastSmallMap = smallMap;
    if ( !( smallMap || largeMap ) ) {
        return;
    }
    if ( !mapTrail ) {
        Trail_Forget();
    } else if ( isSafe && MapView_ReadPlace( &place ) ) {
        Trail_Follow( &place, &view );
    }
    if ( !isSafe || !MapView_IsShown() ) {
        MapDraw_Forget();
        return;
    }
    MapView_Read( &view );
    if ( view.world ) {
        works[ROW_LARGE] = largeMap && ( worldMapEarly || MapView_HasMagicMap() );
    } else {
        seen = Seen_Map( view.map, view.layers[0].cols, view.layers[0].rows );
        if ( !seen ) {
            return;
        }
        works[ROW_LARGE] = largeMap;
        works[ROW_SMALL] = smallMap != SMALLMAP_OFF;
        NoteSeen();
        NoteStart();
        Trail_BeginAtDoor( &view );
        if ( smallMap && !isHidden ) {
            DrawSmall();
        }
        mapAsked = 0;
    }
    if ( ( ( isWanted && works[ROW_LARGE] ) || mapAsked ) && !Card_IsBusy() && !Screen_ShowsFilm() ) {
        RunLarge();
    }
}

void MiniMap_Frame( int safe )
{
    isSafe = safe;
    Port_Apart( Frame );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, isHidden );
STATE_OUT( "settings", smallMap, largeMap, mapButtons, mapLook, mapRooms, mapChests, mapPeople, mapCount, mapContents, mapPlaces, mapTrail, worldMapEarly, mapAll );
STATE_OUT( "made again for each picture", view, seen, smalls, next, ready, shown, works, isSafe );
STATE_OUT( "asked of the running program", mapAsked, asked, isOpening );
