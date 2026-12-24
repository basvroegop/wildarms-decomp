// minimap.c -- two maps for the player, both options that are off at first: a small one in a corner while the party walks about, and a
// large one of the same room on Select
//
// There are three looks to choose from, and chests, hidden items and people are marked when the player wants that. Both maps are drawn
// over the picture on its way to the screen: neither the console's memory nor its video memory has them. What they show is read from
// the game (port/game/mapview.c, treasure.c) and drawn by mapdraw.c.
//
// They show no more than the player has seen: a tile appears when it has been in the picture. That is kept with the save (seen.c).
// Or they show whole rooms, when the player wants that: then the rest is see-through, with all that is marked in it.
// There is none on the world map, for which the game has its own Magic Map.
//
// A counter tells how many of the place's chests are open: below or above the small map, over the large one. And the large one can
// tell what is in them (maplabels.c).
//
// The game is one picture ahead of the screen: when it waits for the screen, it has put together the picture that appears after the
// next one. So the small map of now waits for its picture too.
//
// The large one holds the game as the settings menu does (pause.c). The field has no use for Select. When the player has given it
// one in the game's "Controller Config.", that one counts and there is no large map. Pressed with Start or a shoulder button it is
// the game's as well: the six together are its way back to the title.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapdraw.h"
#include "maplabels.h"
#include "seen.h"
#include "trail.h"

int                 smallMap;                   // 0: none, then the corners as in settings.c
int                 largeMap;                   // 1: Select opens it
int                 mapLook;                    // as mapdraw.h has them
int                 mapRooms;                   // 1: all of a room, 0: what has been seen of it
int                 mapChests;                  // MAPCHESTS_OFF to MAPCHESTS_HIDDEN
int                 mapPeople;                  // 1: they are marked
int                 mapCount, mapContents;      // 1: how many chests there are, and what is in them
int                 mapTrail;                   // 1: the party's last steps are on them
int                 mapAll;                     // from a test only (play.c): all of the room, seen or not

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

static unsigned Half( unsigned a, unsigned b )
{
    return ( a >> 1 & 0x7F7F7F ) + ( b >> 1 & 0x7F7F7F );
}

// A dot of a map over what is behind it.
static unsigned Over( unsigned dot, unsigned behind )
{
    int covers = dot >> 24;

    return covers >= MAP_COVERS ? dot & 0xFFFFFF : covers == MAP_UNSEEN ? Half( dot, behind ) : behind;
}

typedef struct {
    markKind_t  kind;
    char        text[12];                       // "1/29"
} counter_t;

// The counters that are to be there, of two at most: the chests, and what is hidden when that is marked too.
static int ReadCounters( counter_t counters[2] )
{
    viewCount_t chests, hidden;
    int         count = 0;

    if ( !mapCount ) {
        return 0;
    }
    MapView_Count( &chests, &hidden );
    if ( chests.all ) {
        counters[count].kind = MARK_CHEST;
        snprintf( counters[count++].text, sizeof( counters->text ), "%d/%d", chests.found, chests.all );
    }
    if ( hidden.all && mapChests == MAPCHESTS_HIDDEN ) {
        counters[count].kind = MARK_HIDDEN;
        snprintf( counters[count++].text, sizeof( counters->text ), "%d/%d", hidden.found, hidden.all );
    }
    return count;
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

// Where a map of size dots begins that shows so many of the room's: the leader in the middle, but never beyond the room.
static int First( int leader, int dots, int all )
{
    int first = leader - dots / 2;

    return first > all - dots ? all - dots : first < 0 ? 0 : first;
}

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
    int         count = ReadCounters( counters ), w = 0, x = 0, i, at;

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
    to.left = First( ( view.leaderX - part->x0 * 16 ) * size / 16, to.w, allW );
    to.top = First( ( view.leaderZ - part->z0 * 16 ) * size / 16, to.h, allH );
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
        *to = Over( shown->dots[y * shown->w * by + x], *to >> 2 & 0x3F3F3F );     // where there is no map, the game's picture, dark
    }
}

/* ===== The large map ===== */

#define LARGE_MARGIN    16                      // of the console's dots, on every side
#define LARGE_TILE      8                       // for a small room; a larger one gets fewer, but no less than
#define LARGE_LEAST     3                       // these: then the map moves
#define MOVE_BY         3                       // in a frame

#define BACK_TO_TITLE   ( BUTTON_START | BUTTON_L1 | BUTTON_L2 | BUTTON_R1 | BUTTON_R2 )    // with Select

static int          mayOpen, asked;             // Select would open it now; it has been pressed
static int          isOpening;                  // it waits until the leader stands (pause.c)
static int          isOpen;

// Small triangles at the edge of the canvas on whose side the map goes on.
static void DrawArrows( unsigned *canvas, int w, int h, int by, int left, int right, int up, int down )
{
    int i, j;

    for ( j = 0; j < 5 * by; j++ ) {
        for ( i = -j; i <= j; i++ ) {
            if ( left ) {
                canvas[( h / 2 + i ) * w + 5 * by + j] = 0xF8F8F8;
            }
            if ( right ) {
                canvas[( h / 2 + i ) * w + w - 1 - 5 * by - j] = 0xF8F8F8;
            }
            if ( up ) {
                canvas[( 5 * by + j ) * w + w / 2 + i] = 0xF8F8F8;
            }
            if ( down ) {
                canvas[( h - 1 - 5 * by - j ) * w + w / 2 + i] = 0xF8F8F8;
            }
        }
    }
}

// The part of the room that has been seen: how far the rest goes is not told either.
static viewRoom_t SeenPart( void )
{
    const viewRoom_t    *room = &view.bounds;
    viewRoom_t          part = { room->x1, room->z1, room->x0, room->z0 };
    int                 x, z, at;

    for ( z = room->z0; z < room->z1; z++ ) {
        for ( x = room->x0; x < room->x1; x++ ) {
            at = z * view.layers[0].cols + x;
            if ( seen->tiles[at >> 3] >> ( at & 7 ) & 1 ) {
                part.x0 = x < part.x0 ? x : part.x0;
                part.z0 = z < part.z0 ? z : part.z0;
                part.x1 = x >= part.x1 ? x + 1 : part.x1;
                part.z1 = z >= part.z1 ? z + 1 : part.z1;
            }
        }
    }
    return part;
}

// Above the map, in the margin.
static void DrawLargeCount( unsigned *canvas, int w, int h, int by )
{
    counter_t   counters[2];
    int         count = ReadCounters( counters ), x = LARGE_MARGIN * by, i;

    for ( i = 0; i < count; i++ ) {
        MapDraw_Mark( canvas, w, h, counters[i].kind, x, 5 * by, 7 * by, by );
        SetMenu_Write( canvas, w, h, x + 11 * by, 2 * by, by, counters[i].text );
        x += ( 11 + (int)strlen( counters[i].text ) * MENU_LETTER_STEP + 12 ) * by;
    }
}

// Beside the marks as far as the picture goes; where the map moves, as far as its margins.
static labelSpace_t LabelSpace( const mapDrawing_t *to, int allW, int allH, int left, int top, int w, int h, int by )
{
    int             beside = ( LARGE_MARGIN - 2 ) * by;
    labelSpace_t    space = { -beside, -beside, allW + beside, allH + beside };

    if ( allW <= to->w ) {
        space.x0 = 2 * by - left;
        space.x1 = w - 2 * by - left;
    }
    if ( allH <= to->h ) {
        space.z0 = ( mapCount ? LARGE_MARGIN : 2 ) * by - top;
        space.z1 = h - 2 * by - top;
    }
    return space;
}

static void RunLarge( void )
{
    static unsigned     *behind, *canvas, *dots;
    const viewRoom_t    shownPart = mapAll || mapRooms ? view.bounds : SeenPart(), *part = &shownPart;
    int                 cols = part->x1 - part->x0, rows = part->z1 - part->z0, tile = LARGE_TILE;
    int                 w, h, more, by, allW, allH, left, top, x, y;
    unsigned            held = 0, last;
    mapDrawing_t        to = Drawing();
    labelSpace_t        space;

    if ( !behind ) {
        behind = malloc( PICTURE_DOTS * sizeof( *behind ) );
        canvas = malloc( PICTURE_DOTS * sizeof( *canvas ) );
        dots = malloc( PICTURE_DOTS * sizeof( *dots ) );
    }
    if ( !behind || !canvas || !dots || !Screen_Read( behind, &w, &h, &more, &by ) || w < 320 || h > 256 || cols <= 0 || rows <= 0 ) {
        return;
    }
    while ( tile > LARGE_LEAST && ( cols * tile > w - 2 * LARGE_MARGIN || rows * tile > h - 2 * LARGE_MARGIN ) ) {
        tile--;
    }
    allW = cols * tile * by;
    allH = rows * tile * by;
    to.dots = dots;
    to.size = tile * by;
    to.w = allW < ( w - 2 * LARGE_MARGIN ) * by ? allW : ( w - 2 * LARGE_MARGIN ) * by;
    to.h = allH < ( h - 2 * LARGE_MARGIN ) * by ? allH : ( h - 2 * LARGE_MARGIN ) * by;
    to.mark = ( tile > 5 ? 6 : 4 ) * by;
    to.line = by;
    to.left = First( ( view.leaderX - part->x0 * 16 ) * to.size / 16, to.w, allW );
    to.top = First( ( view.leaderZ - part->z0 * 16 ) * to.size / 16, to.h, allH );
    left = ( w * by - to.w ) / 2;
    top = ( h * by - to.h ) / 2;
    for ( x = 0; x < w * by * h * by; x++ ) {
        behind[x] = behind[x] >> 2 & 0x3F3F3F;
    }
    DrawLargeCount( behind, w * by, h * by, by );
    Pause_Hold( 1 );
    if ( mapContents ) {
        mapDrawing_t whole = to;

        whole.left = whole.top = 0;
        space = LabelSpace( &to, allW, allH, left, top, w * by, h * by, by );
        MapLabels_Place( &whole, &view, part, &space, by );
    }
    for ( last = ~0u; ; last = held ) {
        MapDraw( &to, &view, part );
        memcpy( canvas, behind, w * by * h * by * sizeof( *canvas ) );
        for ( y = 0; y < to.h; y++ ) {
            for ( x = 0; x < to.w; x++ ) {
                unsigned *at = &canvas[( top + y ) * w * by + left + x], dot = dots[y * to.w + x];

                *at = dot >> 24 ? Over( dot, *at ) : 0x101018;
            }
        }
        if ( mapContents ) {
            space = (labelSpace_t){ to.left, to.top, to.left + to.w, to.top + to.h };
            MapLabels_Draw( canvas, w * by, h * by, left - to.left, top - to.top, &space );
        }
        DrawArrows( canvas, w * by, h * by, by, to.left > 0, to.left + to.w < allW, to.top > 0, to.top + to.h < allH );
        Screen_ShowInstead( canvas, w, h, more, by );
        Port_FrameDrawn();
        Clock_WaitVBlank();
        Sound_VBlank();
        held = Input_Buttons( 0 );
        if ( held & BACK_TO_TITLE ) {
            Input_HeedHeld();                           // Select was pressed with them: the game is to see all of it
            break;
        }
        if ( held & ~last & ( BUTTON_SELECT | BUTTON_CIRCLE | BUTTON_CROSS ) || SetMenu_IsAsked() ) {
            Input_IgnoreHeld();                         // what closed it is not for the game
            break;
        }
        to.left += ( ( held & BUTTON_RIGHT ) != 0 ) * MOVE_BY * by - ( ( held & BUTTON_LEFT ) != 0 ) * MOVE_BY * by;
        to.top += ( ( held & BUTTON_DOWN ) != 0 ) * MOVE_BY * by - ( ( held & BUTTON_UP ) != 0 ) * MOVE_BY * by;
        to.left = First( to.left + to.w / 2, to.w, allW );
        to.top = First( to.top + to.h / 2, to.h, allH );
    }
    Screen_ShowInstead( NULL, 0, 0, 0, 1 );
    Pause_Hold( 0 );
}

unsigned MiniMap_Look( unsigned held )
{
    static int  wasHeld, mine;

    if ( isOpen ) {
        return held;
    }
    if ( !( held & BUTTON_SELECT ) || held & BACK_TO_TITLE ) {
        mine = 0;
        isOpening &= !( held & BACK_TO_TITLE );
    } else if ( !wasHeld && largeMap && mayOpen ) {
        mine = asked = 1;
    }
    wasHeld = ( held & BUTTON_SELECT ) != 0;
    return mine ? held & ~BUTTON_SELECT : held;
}

/* ===== At each picture of the game ===== */

static int          isSafe;

static void Frame( void )
{
    static int          wasStarting;
    const unsigned char *save;
    viewPlace_t         place;
    int                 isStarting, isWanted = asked || isOpening;
    small_t             *old = ready;

    ready = next;
    next = old;
    next->w = 0;
    mayOpen = asked = isOpening = 0;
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
    seen = view.world ? NULL : Seen_Map( view.map, view.layers[0].cols, view.layers[0].rows );
    if ( !seen ) {
        return;
    }
    NoteSeen();
    NoteStart();
    Trail_BeginAtDoor( &view );
    if ( smallMap ) {
        DrawSmall();
    }
    mayOpen = largeMap && MapView_IsSelectFree();
    if ( isWanted && mayOpen && !Card_IsBusy() && !Screen_ShowsFilm() ) {
        if ( !Pause_IsReady() ) {
            isOpening = 1;
            return;
        }
        Log_Print( LOG_SYS, "map: room %d of map %d", view.room, view.map );
        isOpen = 1;
        RunLarge();
        isOpen = 0;
        Log_Print( LOG_SYS, "map: the game goes on" );
    }
}

void MiniMap_Frame( int safe )
{
    isSafe = safe;
    Port_Apart( Frame );
}
