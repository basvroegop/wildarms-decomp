// startline.c -- "Settings" and "Save states", each with a button's picture, on the title and where a save is chosen at the start: triangle
// opens the settings menu, square the page of the save states. In the main menu there is the second one only, below the icons
//
// Both sticks pressed and F1 open the menu there too, as everywhere, but nothing says so. The line is put over the picture on its way to the
// screen, as fast forward's sign is, and the buttons are taken before the game sees it. port/game/startscreens.c knows when they are free.
#include <string.h>
#include "port.h"
#include "../include/option.h"
#include "../include/startscreens.h"

#define LINE_W          200                        // of the console's dots, at 320 a row
#define LINE_H          BUTTON_H
#define LEFT            16
#define TITLE_TOP       226                             // the title has a black edge of 14 rows below
#define SAVES_TOP       212
#define MENU_TOP        186                             // below the last icon
#define MENU_RIGHT      10
#define MENU_EDGE       3                               // the ground round it, darker: the field behind can be as bright as the letters
#define HOLE            0xFF000000                      // no letter there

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

// The buttons now; without those of the line.
unsigned StartLine_Look( unsigned held )
{
    static unsigned lastHeld;
    unsigned        isNew = held & ~lastHeld;
    int             where = setMenuOpen ? NOWHERE : Where();

    lastHeld = held;
    if ( where == NOWHERE ) {
        return held;
    }
    if ( isNew & BUTTON_SQUARE ) {
        SetMenu_AskPage( PAGE_STATES );
    } else if ( isNew & BUTTON_TRIANGLE && where != MAIN_MENU ) {
        SetMenu_AskWithoutStates();                     // they are on the other button
    }
    return held & ~( where == MAIN_MENU ? BUTTON_SQUARE : BUTTON_TRIANGLE | BUTTON_SQUARE );
}

// Into one row of a picture for the screen, as Forward_DrawSign. The rows come from the top down.
void StartLine_Draw( unsigned *dots, int row, int w, int h, int more, int by )
{
    static const struct {
        int         symbol;
        const char  *text;
    }               entries[2] = { { SYMBOL_TRIANGLE, "Settings" }, { SYMBOL_SQUARE, "Save states" } };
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
        for ( i = where == MAIN_MENU, x = 0; i < 2; i++ ) {
            x += SetMenu_WriteSymbol( line, LINE_W, LINE_H, x, 0, 1, entries[i].symbol ) + 4;
            SetMenu_Write( line, LINE_W, LINE_H, x, 0, 1, entries[i].text );
            x += strlen( entries[i].text ) * MENU_LETTER_STEP;
            width = x;
            x += 12;
        }
    }
    if ( where == MAIN_MENU && y >= -MENU_EDGE && y < LINE_H + MENU_EDGE ) {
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
