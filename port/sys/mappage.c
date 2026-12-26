// mappage.c -- a screen of the port's own over the game's picture: what the large map of a room (largemap.c), the one of all rooms
// (maprooms.c) and the one of the world (mapworld.c) have in common
//
// It holds the game as the settings menu does (pause.c) and draws over the game's last picture, made dark. The sound goes on:
// each frame gives it its turn, so nothing in between may take long.
//
// The button that opened it closes it (minimap.c), unless the page itself has a use for that button. Select does as well: it opens the
// game's own Magic Map, in whose place the world comes, and there is always one button that closes.
//
// What a page does goes by the player's buttons for "Accept" and the like (actions.c); what opens and closes it, by the buttons themselves.
//
// The game's way back to the title is Select with Start and all four shoulder buttons. So Start closes the page and the game sees
// all that is held. The shoulder buttons are the page's.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/controller.h"
#include "mappage.h"

#define ARROW           5                       // of the console's dots, from its point to its other side
#define ARROW_STEP      2                       // between two places that are tried
#define NO_BUTTONS      ( ~0u )                 // what was held before the first frame does not count as pressed

static unsigned     *behind, *canvas;           // PICTURE_DOTS each
static int          shownW, shownH, more;       // the console's
static unsigned     before, rolesBefore;        // the buttons a frame ago, and what they were on the page

static unsigned Half( unsigned a, unsigned b )
{
    return ( a >> 1 & 0x7F7F7F ) + ( b >> 1 & 0x7F7F7F );
}

unsigned MapPage_Over( unsigned dot, unsigned behind )
{
    int covers = dot >> 24;

    return covers >= MAP_COVERS ? dot & 0xFFFFFF : covers == MAP_UNSEEN ? Half( dot, behind ) : behind;
}

// Among all rooms: a little darker and bluer. On the map of one room such ground is see-through, but so small and with nothing behind it hardly
// anything would be left of it.
unsigned MapPage_Unseen( unsigned dot )
{
    return ( dot >> 1 & 0x7F7F7F ) + ( dot >> 2 & 0x3F3F3F ) + 0x080820;
}

/* ===== What is written on it ===== */

int MapPage_Write( mapPage_t *page, int x, int y, const char *text )
{
    SetMenu_Write( page->dots, page->w, page->h, x, y, page->by, text );
    return x + (int)strlen( text ) * MENU_LETTER_STEP * page->by;
}

int MapPage_Button( mapPage_t *page, int x, int y, int symbol )
{
    int number = Actions_Number( symbol );

    return number ? x + SetMenu_WriteButton( page->dots, page->w, page->h, x, y, page->by, number ) + 3 * page->by : x;
}

void MapPage_CloseButton( mapPage_t *page, int x, int y )
{
    static const char   word[] = "Close";
    unsigned            uses = Actions_Buttons( page->uses );
    int                 number = BUTTON_SELECT & uses ? Actions_Number( SYMBOL_CIRCLE ) : NUMBER_SELECT, i;

    for ( i = 1; i >= 0; i-- ) {
        if ( Input_ButtonOf( mapButtons[i] ) & ~uses ) {
            number = mapButtons[i];
        }
    }
    x += SetMenu_WriteButton( page->dots, page->w, page->h, x, y, page->by, number ) + 3 * page->by;
    if ( x + ( (int)sizeof( word ) - 1 ) * MENU_LETTER_STEP * page->by <= page->w ) {      // with wide pictures before it there may be no room for it
        MapPage_Write( page, x, y, word );
    }
}

int MapPage_LineTop( const mapPage_t *page )
{
    return page->h - ( PAGE_LINE - 1 ) * page->by;
}

void MapPage_Line( mapPage_t *page )
{
    int at;

    for ( at = ( page->h - PAGE_LINE * page->by ) * page->w; at < page->h * page->w; at++ ) {
        page->dots[at] = page->dots[at] >> 2 & 0x3F3F3F;
    }
}

void MapPage_Strip( mapPage_t *page, int from, int end )
{
    int at;

    for ( at = from * page->w; at < end * page->w; at++ ) {
        page->dots[at] = behind[at] >> 2 & 0x3F3F3F;
    }
}

void MapPage_PutDot( mapPage_t *page, int x, int y, unsigned colour )
{
    if ( x >= 0 && y >= 0 && x < page->w && y < page->h ) {
        page->dots[y * page->w + x] = colour;
    }
}

// A small triangle that points to toX, toY: one of them is 0, the other 1 or -1.
void MapPage_Arrow( mapPage_t *page, int x, int y, int toX, int toY )
{
    int j, k;

    for ( j = 0; j < ARROW * page->by; j++ ) {
        for ( k = -j; k <= j; k++ ) {
            MapPage_PutDot( page, x - toX * j + ( toX ? 0 : k ), y - toY * j + ( toX ? k : 0 ), 0xF8F8F8 );
        }
    }
}

// One at an edge of the upper h dots. It is in the middle of the edge, or as near to it as nothing lies that is to be read; if something lies everywhere there is none.
static void PutArrow( mapPage_t *page, int h, int toX, int toY, covers_t *covers )
{
    int by = page->by, edge = 5 * by, near = 2 * by, length = toX ? h : page->w, tip = toX > 0 ? page->w - 1 - edge : toY > 0 ? h - 1 - edge : edge;
    int i;

    for ( i = 0; i * ARROW_STEP * by < length - 4 * edge; i++ ) {
        int at = length / 2 + ( i % 2 ? -1 : 1 ) * ( ( i + 1 ) / 2 ) * ARROW_STEP * by;
        int x = toX ? tip : at, y = toX ? at : tip;             // its point, and the middle of its other side
        int backX = x - toX * ARROW * by, backY = y - toY * ARROW * by, wideX = toX ? near : ARROW * by + near, wideY = toX ? ARROW * by + near : near;

        if ( covers && covers( ( x < backX ? x : backX ) - wideX, ( y < backY ? y : backY ) - wideY,
                               ( x > backX ? x : backX ) + wideX, ( y > backY ? y : backY ) + wideY ) ) {
            continue;
        }
        MapPage_Arrow( page, x, y, toX, toY );
        return;
    }
}

void MapPage_Arrows( mapPage_t *page, int h, int left, int right, int up, int down, covers_t *covers )
{
    if ( left ) {
        PutArrow( page, h, -1, 0, covers );
    }
    if ( right ) {
        PutArrow( page, h, 1, 0, covers );
    }
    if ( up ) {
        PutArrow( page, h, 0, -1, covers );
    }
    if ( down ) {
        PutArrow( page, h, 0, 1, covers );
    }
}

int MapPage_ReadCounters( counter_t counters[2] )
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

int MapPage_Counters( mapPage_t *page, int x )
{
    counter_t   counters[2];
    int         count = MapPage_ReadCounters( counters ), by = page->by, i;

    for ( i = 0; i < count; i++ ) {
        MapDraw_Mark( page->dots, page->w, page->h, counters[i].kind, x, 5 * by, 7 * by, by );
        x = MapPage_Write( page, x + 11 * by, 2 * by, counters[i].text ) + 12 * by;
    }
    return x;
}

/* ===== The page ===== */

int MapPage_Open( mapPage_t *page )
{
    int i, w, h, by;

    if ( !behind ) {
        behind = malloc( PICTURE_DOTS * sizeof( *behind ) );
        canvas = malloc( PICTURE_DOTS * sizeof( *canvas ) );
    }
    if ( !behind || !canvas || !Screen_Read( behind, &w, &h, &more, &by ) || w < 320 || h > 256 ) {
        return 0;
    }
    shownW = w;
    shownH = h;
    *page = (mapPage_t){ .dots = canvas, .w = w * by, .h = h * by, .by = by };
    for ( i = 0; i < page->w * page->h; i++ ) {
        behind[i] = behind[i] >> 2 & 0x3F3F3F;
    }
    before = rolesBefore = NO_BUTTONS;
    Pause_Hold( 1 );
    return 1;
}

void MapPage_Clear( mapPage_t *page )
{
    memcpy( canvas, behind, page->w * page->h * sizeof( *canvas ) );
}

pageEnd_t MapPage_Show( mapPage_t *page )
{
    unsigned    buttons = MiniMap_Buttons(), uses = Actions_Buttons( page->uses ), held, pressed, others;

    Screen_ShowInstead( canvas, shownW, shownH, more, page->by );
    Port_FrameDrawn();
    Clock_WaitVBlank();
    Sound_VBlank();
    Achievements_Idle();
    held = Input_Buttons( 0 );
    pressed = held & ~before;
    before = held;
    page->held = Actions_Roles( held );
    page->pressed = page->held & ~rolesBefore;
    page->frames++;
    rolesBefore = page->held;
    if ( held & BUTTON_START & ~uses && ( held & TO_TITLE & ~BUTTON_START || !( buttons & BUTTON_START ) ) ) {
        return PAGE_TO_GAME;
    }
    buttons |= BUTTON_SELECT;
    others = held & TO_TITLE;
    if ( others & ( others - 1 ) ) {
        buttons &= ~TO_TITLE;                   // two of the six are on the way to the title
    }
    return pressed & buttons & ~uses || SetMenu_IsAsked() ? PAGE_CLOSES : PAGE_STAYS;
}

void MapPage_Close( pageEnd_t end )
{
    if ( end == PAGE_TO_GAME ) {
        Input_HeedHeld();                       // the six for the title: the game is to see all of them
    } else {
        Input_IgnoreHeld();                     // what closed it is not for the game
    }
    Screen_ShowInstead( NULL, 0, 0, 0, 1 );
    Pause_Hold( 0 );
}
