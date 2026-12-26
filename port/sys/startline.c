// startline.c -- "Settings" and "Save states", each with a button's picture, on the title and where a save is chosen at the start: triangle
// opens the settings menu, square the page of the save states. In the main menu there is the second one only, below the icons
//
// They are the buttons for "Menu" and "Tools", so whoever has put those on others has them there too (actions.c). Where the screen itself needs such a
// button, one of the four on the right that is free takes its place.
//
// Both sticks pressed and F1 open the menu there too, as everywhere, but nothing says so. The line is put over the picture on its way to the
// screen, as fast forward's sign is, and the buttons are taken before the game sees it. port/game/startscreens.c knows when they are free.
#include <string.h>
#include "port.h"
#include "../include/controller.h"
#include "../include/option.h"
#include "../include/startscreens.h"

#define LINE_W          240                        // of the console's dots, at 320 a row
#define LINE_H          BUTTON_H
#define LEFT            16
#define TITLE_TOP       226                             // the title has a black edge of 14 rows below
#define SAVES_TOP       212
#define MENU_TOP        186                             // below the last icon
#define MENU_RIGHT      10
#define MENU_EDGE       3                               // the ground round it, darker: the field behind can be as bright as the letters
#define HOLE            0xFF000000                      // no letter there

enum { SETTINGS, STATES, ENTRIES };                     // of the line, in its order

typedef struct {
    int         number;                                 // of the button that is shown; 0: there is none, and no entry
    unsigned    buttons;                                // all that do it
} entry_t;

static int IsTitle( void )
{
    return !strcmp( Program_Name(), "opening" ) && StartScreens_IsTitle();
}

static enum { NOWHERE, TITLE, SAVES, MAIN_MENU } Where( void )
{
    if ( Screen_ShowsFilm() ) {
        return NOWHERE;
    }
    if ( IsTitle() ) {
        return TITLE;
    }
    if ( !Program_IsPlayed() ) {
        return NOWHERE;
    }
    return StartScreens_IsSaves() ? SAVES : StartScreens_IsMainMenu() ? MAIN_MENU : NOWHERE;
}

// Whether the screen has no use for a button itself. The title knows START, and L2 begins its secret sequence of buttons.
static int IsFree( int number, int where, const actionButtons_t now )
{
    int i, j;

    for ( i = ACTION_ACCEPT; i <= ACTION_CANCEL; i++ ) {
        for ( j = 0; j < 2; j++ ) {
            if ( now[i][j] == number ) {
                return 0;
            }
        }
    }
    return where == MAIN_MENU ? number != now[ACTION_MENU][0] && number != now[ACTION_MENU][1] : number != NUMBER_START && number != NUMBER_L2;
}

static void Find( int where, entry_t entries[ENTRIES] )
{
    static const int    actions[ENTRIES] = { ACTION_MENU, ACTION_TOOLS };
    static const int    usual[4] = { NUMBER_TRIANGLE, NUMBER_SQUARE, NUMBER_CIRCLE, NUMBER_CROSS };
    actionButtons_t     now;
    int                 i, j;

    Actions_Now( now );
    memset( entries, 0, ENTRIES * sizeof( *entries ) );
    for ( i = where == MAIN_MENU ? STATES : SETTINGS; i < ENTRIES; i++ ) {
        for ( j = 1; j >= 0; j-- ) {
            int number = now[actions[i]][j];

            if ( number && IsFree( number, where, now ) ) {
                entries[i].number = number;
                entries[i].buttons |= Input_ButtonOf( number );
            }
        }
    }
    for ( i = where == MAIN_MENU ? STATES : SETTINGS; i < ENTRIES; i++ ) {
        for ( j = 0; j < 4 && !entries[i].number; j++ ) {
            if ( IsFree( usual[j], where, now ) && !( Input_ButtonOf( usual[j] ) & entries[!i].buttons ) ) {
                entries[i].number = usual[j];
                entries[i].buttons = Input_ButtonOf( usual[j] );
            }
        }
    }
}

// The buttons now; without those of the line.
unsigned StartLine_Look( unsigned held )
{
    static unsigned lastHeld;
    unsigned        isNew = held & ~lastHeld;
    int             where = setMenuOpen ? NOWHERE : Where();
    entry_t         entries[ENTRIES];

    lastHeld = held;
    if ( where == NOWHERE ) {
        return held;
    }
    Find( where, entries );
    if ( isNew & entries[STATES].buttons ) {
        SetMenu_AskPage( PAGE_STATES );
    } else if ( isNew & entries[SETTINGS].buttons ) {
        SetMenu_AskWithoutStates();                     // they are on the other button
    }
    return held & ~( entries[SETTINGS].buttons | entries[STATES].buttons );
}

// Into one row of a picture for the screen, as Forward_DrawSign. The rows come from the top down.
void StartLine_Draw( unsigned *dots, int row, int w, int h, int more, int by )
{
    static const char *const words[ENTRIES] = { "Settings", "Save states" };
    entry_t         entries[ENTRIES];
    static unsigned line[LINE_H * LINE_W];
    static int      width;
    int             across = by * ( w - more > 320 ? 2 : 1 ), down = by * ( h > 256 ? 2 : 1 ), where = Where(), x, i;
    int             y = row / down - ( where == TITLE ? TITLE_TOP : where == SAVES ? SAVES_TOP : MENU_TOP );

    if ( where == NOWHERE ) {
        return;
    }
    if ( row % down == 0 && y == ( where == MAIN_MENU ? -MENU_EDGE : 0 ) ) {
        for ( i = 0; i < LINE_H * LINE_W; i++ ) {
            line[i] = HOLE;
        }
        Find( where, entries );
        width = 0;
        for ( i = 0, x = 0; i < ENTRIES; i++ ) {
            if ( !entries[i].number ) {
                continue;
            }
            x += SetMenu_WriteButton( line, LINE_W, LINE_H, x, 0, 1, entries[i].number ) + 4;
            SetMenu_Write( line, LINE_W, LINE_H, x, 0, 1, words[i] );
            x += strlen( words[i] ) * MENU_LETTER_STEP;
            width = x;
            x += 12;
        }
    }
    if ( where == MAIN_MENU && width && y >= -MENU_EDGE && y < LINE_H + MENU_EDGE ) {
        for ( x = w * by - ( MENU_RIGHT + width + MENU_EDGE ) * across; x < w * by - ( MENU_RIGHT - MENU_EDGE ) * across; x++ ) {
            dots[x] = ( dots[x] >> 1 & 0x7F7F7F ) | ( dots[x] & 0xFF000000 );
        }
    }
    if ( y < 0 || y >= LINE_H ) {
        return;
    }
    dots += where == MAIN_MENU ? w * by - ( MENU_RIGHT + width ) * across : more / 2 * by + LEFT * across;
    for ( x = 0; x < width * across; x++ ) {
        if ( line[y * LINE_W + x / across] != HOLE ) {
            dots[x] = line[y * LINE_W + x / across];
        }
    }
}
