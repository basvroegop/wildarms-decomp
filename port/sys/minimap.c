// minimap.c -- two maps for the player, both options that are off at first: a small one in a corner while the party walks about, and a
// large one of the same room on Select
//
// Three looks to choose from (mapdraw.c), and chests and people marked when the player wants that. Both are drawn over the picture on its way to the screen: neither the console's memory nor its video memory has them. What
// they show is read from the game (port/game/mapview.c) and drawn by mapdraw.c.
//
// They show no more than the player has seen: a tile appears when it has been in the picture. That is kept per map, as long as
// the program runs and until a save is loaded or a new game begins. (Beside the memory cards it would last: port/WISHLIST.md.)
// There is none on the world map, for which the game has its own Magic Map.
//
// The game is one picture ahead of the screen: when it waits for the screen, it has put together the picture that appears after the
// next one. So the small map of now waits for its picture too.
//
// The large one holds the game as the settings menu does (setmenu.c). The field has no use for Select. When the player has given it
// one in the game's "Controller Config.", that one counts and there is no large map. Pressed with Start or a shoulder button it is
// the game's as well: the six together are its way back to the title.
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "mapdraw.h"

int                 smallMap;                   // 0: none, then the corners as in settings.c
int                 largeMap;                   // 1: Select opens it
int                 mapLook;                    // as mapdraw.h has them
int                 mapChests, mapPeople;       // 1: they are marked
int                 mapAll;                     // from a test only (play.c): all of the room, seen or not

static mapView_t    view;

/* ===== What the player has seen ===== */

#define MAPS            128
#define STARTS          32                      // of a map

static struct {
    unsigned char   *tiles;                     // a bit for each tile
    int             cols, rows;
    mapStart_t      starts[STARTS];             // see NoteStart
    int             startCount;
} seen[MAPS];

static void ForgetSeen( void )
{
    int i;

    for ( i = 0; i < MAPS; i++ ) {
        free( seen[i].tiles );
        seen[i].tiles = NULL;
        seen[i].startCount = 0;
    }
}

// The tiles in the picture now. A wider one shows more at the sides, as far as the room goes.
static const unsigned char *NoteSeen( void )
{
    int             cols = view.layers[0].cols, rows = view.layers[0].rows, x, z;
    int             x0 = view.seen.x0 - wideBy / 16, x1 = view.seen.x1 + wideBy / 16, z0 = view.seen.z0, z1 = view.seen.z1;
    unsigned char   *tiles;

    if ( view.map < 0 || view.map >= MAPS || cols <= 0 || rows <= 0 || cols > 1024 || rows > 1024 ) {
        return NULL;
    }
    if ( !seen[view.map].tiles || seen[view.map].cols != cols || seen[view.map].rows != rows ) {
        free( seen[view.map].tiles );
        seen[view.map].tiles = calloc( 1, ( cols * rows + 7 ) / 8 );
        seen[view.map].cols = cols;
        seen[view.map].rows = rows;
        seen[view.map].startCount = 0;
    }
    tiles = seen[view.map].tiles;
    x0 = x0 > view.bounds.x0 ? x0 : view.bounds.x0;
    z0 = z0 > view.bounds.z0 ? z0 : view.bounds.z0;
    x1 = x1 < view.bounds.x1 ? x1 : view.bounds.x1;
    z1 = z1 < view.bounds.z1 ? z1 : view.bounds.z1;
    for ( z = z0; tiles && z < z1; z++ ) {
        for ( x = x0; x < x1; x++ ) {
            tiles[( z * cols + x ) >> 3] |= 1 << ( ( z * cols + x ) & 7 );
        }
    }
    return tiles;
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
    if ( seen[view.map].startCount < STARTS
         && MapDraw_IsNewGround( &view, &view.bounds, seen[view.map].starts, seen[view.map].startCount ) ) {
        seen[view.map].starts[seen[view.map].startCount++] = here;
    }
}

// What both maps have in common.
static mapDrawing_t Drawing( const unsigned char *tiles )
{
    return (mapDrawing_t){
        .look = mapLook, .seen = mapAll ? NULL : tiles, .seenCols = view.layers[0].cols, .chests = mapChests, .people = mapPeople,
        .starts = seen[view.map].starts, .startCount = seen[view.map].startCount
    };
}

/* ===== The small map ===== */

#define SMALL_W         80                      // of the console's dots, at most: a room that is smaller has a smaller map
#define SMALL_H         60
#define SMALL_TILE      2
#define SMALL_MARGIN    7

typedef struct {
    int         w, h, by;                       // of the console's dots, by times as many each; w 0: there is none
    unsigned    dots[SMALL_W * FINE_MOST * SMALL_H * FINE_MOST];
} small_t;

static small_t      smalls[3];
static small_t      *next = &smalls[0], *ready = &smalls[1], *shown = &smalls[2];   // of the game's picture, of the one before, on the screen

// Where a map of size dots begins that shows so many of the room's: the leader in the middle, but never beyond the room.
static int First( int leader, int dots, int all )
{
    int first = leader - dots / 2;

    return first > all - dots ? all - dots : first < 0 ? 0 : first;
}

static void DrawSmall( const unsigned char *tiles )
{
    const viewRoom_t    *part = &view.bounds;
    int                 by = fineBy, size = SMALL_TILE * by;
    int                 allW = ( part->x1 - part->x0 ) * size, allH = ( part->z1 - part->z0 ) * size;
    mapDrawing_t        to = Drawing( tiles );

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
    int left, top, x, y;

    if ( !shown->w || shown->by != by || !smallMap || w < 320 || h > 256 ) {
        return;
    }
    left = smallMap == SMALLMAP_UPPER_LEFT || smallMap == SMALLMAP_LOWER_LEFT ? SMALL_MARGIN : w - SMALL_MARGIN - shown->w;
    top = smallMap == SMALLMAP_UPPER_LEFT || smallMap == SMALLMAP_UPPER_RIGHT ? SMALL_MARGIN : h - SMALL_MARGIN - shown->h;
    y = row - top * by;
    if ( y < -by || y >= ( shown->h + 1 ) * by ) {
        return;
    }
    for ( x = -by; x < ( shown->w + 1 ) * by; x++ ) {
        unsigned    *to = &dots[left * by + x], dot;

        if ( x < 0 || y < 0 || x >= shown->w * by || y >= shown->h * by ) {
            *to = 0x181820;                             // the edge
            continue;
        }
        dot = shown->dots[y * shown->w * by + x];
        *to = dot >> 24 >= 128 ? dot & 0xFFFFFF : *to >> 2 & 0x3F3F3F;     // where nothing has been seen, the game's picture, dark
    }
}

/* ===== The large map ===== */

#define LARGE_MARGIN    16                      // of the console's dots, on every side
#define LARGE_TILE      8                       // for a small room; a larger one gets fewer, but no less than
#define LARGE_LEAST     3                       // these: then the map moves
#define MOVE_BY         3                       // in a frame

#define BACK_TO_TITLE   ( BUTTON_START | BUTTON_L1 | BUTTON_L2 | BUTTON_R1 | BUTTON_R2 )    // with Select

static int          mayOpen, asked;             // Select would open it now; it has been pressed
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
static viewRoom_t SeenPart( const unsigned char *tiles )
{
    const viewRoom_t    *room = &view.bounds;
    viewRoom_t          part = { room->x1, room->z1, room->x0, room->z0 };
    int                 x, z, at;

    for ( z = room->z0; z < room->z1; z++ ) {
        for ( x = room->x0; x < room->x1; x++ ) {
            at = z * view.layers[0].cols + x;
            if ( tiles[at >> 3] >> ( at & 7 ) & 1 ) {
                part.x0 = x < part.x0 ? x : part.x0;
                part.z0 = z < part.z0 ? z : part.z0;
                part.x1 = x >= part.x1 ? x + 1 : part.x1;
                part.z1 = z >= part.z1 ? z + 1 : part.z1;
            }
        }
    }
    return part;
}

static void RunLarge( const unsigned char *tiles )
{
    static unsigned     *behind, *canvas, *dots;
    const viewRoom_t    seenPart = mapAll ? view.bounds : SeenPart( tiles ), *part = &seenPart;
    int                 cols = part->x1 - part->x0, rows = part->z1 - part->z0, tile = LARGE_TILE;
    int                 w, h, more, by, allW, allH, left, top, x, y;
    unsigned            held = 0, last;
    mapDrawing_t        to = Drawing( tiles );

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
    SetMenu_HoldGame( 1 );
    for ( last = ~0u; ; last = held ) {
        MapDraw( &to, &view, part );
        memcpy( canvas, behind, w * by * h * by * sizeof( *canvas ) );
        for ( y = 0; y < to.h; y++ ) {
            for ( x = 0; x < to.w; x++ ) {
                unsigned dot = dots[y * to.w + x];

                canvas[( top + y ) * w * by + left + x] = dot >> 24 >= 128 ? dot & 0xFFFFFF : 0x101018;
            }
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
    SetMenu_HoldGame( 0 );
}

unsigned MiniMap_Look( unsigned held )
{
    static int  wasHeld, mine;

    if ( isOpen ) {
        return held;
    }
    if ( !( held & BUTTON_SELECT ) || held & BACK_TO_TITLE ) {
        mine = 0;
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
    const unsigned char *tiles;
    int                 isWanted = asked;
    small_t             *old = ready;

    ready = next;
    next = old;
    next->w = 0;
    mayOpen = asked = 0;
    if ( !( smallMap || largeMap ) || !Program_IsPlayed() ) {
        return;
    }
    if ( MapView_IsStarting() ) {
        ForgetSeen();
    }
    if ( !isSafe || !MapView_IsShown() ) {
        MapDraw_Forget();
        return;
    }
    MapView_Read( &view );
    tiles = NoteSeen();
    if ( view.world || !tiles ) {
        return;
    }
    NoteStart();
    if ( smallMap ) {
        DrawSmall( tiles );
    }
    mayOpen = largeMap && MapView_IsSelectFree();
    if ( isWanted && mayOpen && !Card_IsBusy() && !Screen_ShowsFilm() ) {
        Log_Print( LOG_SYS, "map: room %d of map %d", view.room, view.map );
        isOpen = 1;
        RunLarge( tiles );
        isOpen = 0;
        Log_Print( LOG_SYS, "map: the game goes on" );
    }
}

void MiniMap_Frame( int safe )
{
    isSafe = safe;
    Port_Apart( Frame );
}
