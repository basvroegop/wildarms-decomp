// startline.c -- "Settings" with a button's picture on the title and where a save is chosen at the start: triangle opens the settings menu
//
// Both sticks pressed and F1 open it there too, as everywhere, but nothing says so. The line is put over the picture on its way to the
// screen, as fast forward's sign is, and the button is taken before the game sees it. port/game/startscreens.c knows when it is free.
#include <string.h>
#include "port.h"
#include "../include/startscreens.h"

#define LINE_W          96                              // of the console's dots, at 320 a row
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

// The buttons now; without the one that opens the menu.
unsigned StartLine_Look( unsigned held )
{
    static int  wasHeld;
    int         isHeld = ( held & BUTTON_TRIANGLE ) != 0, isNew = isHeld && !wasHeld;

    wasHeld = isHeld;
    if ( setMenuOpen || !IsShown() ) {
        return held;
    }
    if ( isNew ) {
        SetMenu_Ask();
    }
    return held & ~BUTTON_TRIANGLE;
}

// Into one row of a picture for the screen, as Forward_DrawSign. The rows come from the top down.
void StartLine_Draw( unsigned *dots, int row, int w, int h, int more, int by )
{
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
        x = SetMenu_WriteSymbol( line, LINE_W, LINE_H, 0, 0, 1, SYMBOL_TRIANGLE );
        SetMenu_Write( line, LINE_W, LINE_H, x + 4, 0, 1, "Settings" );
    }
    dots += more / 2 * by + LEFT * across;
    for ( x = 0; x < LINE_W * across; x++ ) {
        if ( line[y * LINE_W + x / across] != HOLE ) {
            dots[x] = line[y * LINE_W + x / across];
        }
    }
}
