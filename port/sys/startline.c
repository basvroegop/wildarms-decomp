// startline.c -- "Settings" and "Save states", each with a button's picture, on the title and where a save is chosen at the start: triangle
// opens the settings menu, square the page of the save states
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
#define HOLE            0xFF000000                      // no letter there

static int IsTitle( void )
{
    return !strcmp( Program_Name(), "opening" ) && StartScreens_IsTitle();
}

static int IsShown( void )
{
    return !Screen_ShowsFilm() && ( IsTitle() || ( Program_IsPlayed() && StartScreens_IsSaves() ) );
}

// The buttons now; without the two of the line.
unsigned StartLine_Look( unsigned held )
{
    static unsigned lastHeld;
    unsigned        isNew = held & ~lastHeld;

    lastHeld = held;
    if ( setMenuOpen || !IsShown() ) {
        return held;
    }
    if ( isNew & BUTTON_TRIANGLE ) {
        SetMenu_AskWithoutStates();                     // they are on the other button
    } else if ( isNew & BUTTON_SQUARE ) {
        SetMenu_AskPage( PAGE_STATES );
    }
    return held & ~( BUTTON_TRIANGLE | BUTTON_SQUARE );
}

// Into one row of a picture for the screen, as Forward_DrawSign. The rows come from the top down.
void StartLine_Draw( unsigned *dots, int row, int w, int h, int more, int by )
{
    static const struct {
        int         symbol;
        const char  *text;
    }               entries[2] = { { SYMBOL_TRIANGLE, "Settings" }, { SYMBOL_SQUARE, "Save states" } };
    static unsigned line[LINE_H * LINE_W];
    int             across = by * ( w - more > 320 ? 2 : 1 ), down = by * ( h > 256 ? 2 : 1 ), x, i;
    int             y = row / down - ( IsTitle() ? TITLE_TOP : SAVES_TOP );

    if ( y < 0 || y >= LINE_H || !IsShown() ) {
        return;
    }
    if ( row % down == 0 && y == 0 ) {
        for ( i = 0; i < LINE_H * LINE_W; i++ ) {
            line[i] = HOLE;
        }
        for ( i = x = 0; i < 2; i++ ) {
            x += SetMenu_WriteSymbol( line, LINE_W, LINE_H, x, 0, 1, entries[i].symbol ) + 4;
            SetMenu_Write( line, LINE_W, LINE_H, x, 0, 1, entries[i].text );
            x += strlen( entries[i].text ) * MENU_LETTER_STEP + 12;
        }
    }
    dots += more / 2 * by + LEFT * across;
    for ( x = 0; x < LINE_W * across; x++ ) {
        if ( line[y * LINE_W + x / across] != HOLE ) {
            dots[x] = line[y * LINE_W + x / across];
        }
    }
}
