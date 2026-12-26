// lowerpad.c -- the second screen as a pad: the cross of a controller, "OK", "Back" and the two that turn pages, for a finger
//
// It is there while a page is open above that has to be looked at there: the port's own (settings, save states, achievements, mods), and of the game's Options the
// screen saver, the place of the picture, the buttons, the icons and the windows. While "Main menu" is "Second screen", that is; and it stays until such a page closes,
// even when that is changed on it.
//
// A button counts for as long as a finger is on it, and goes to whoever asks for the controller, as the button that has this part there (Input_Buttons,
// input.c). So nothing above knows of it.
#include <string.h>
#include "port.h"
#include "lowertouch.h"
#include "setmenu.h"

#define KEYS            8
#define GAP             2
#define PRESSED         0xFFE070

// where each is: in the left block of three rows, or in the column at the right
static const struct {
    unsigned    button;
    int         col, row;                       // col 3: the right column, which is wider
    int         arrow;                          // -1: a word
    const char  *name;
} keys[KEYS] = {
    { BUTTON_L1, 0, 0, -1, "Page -" }, { BUTTON_UP, 1, 0, ARROW_UP, NULL }, { BUTTON_R1, 2, 0, -1, "Page +" },
    { BUTTON_LEFT, 0, 1, ARROW_LEFT, NULL }, { BUTTON_RIGHT, 2, 1, ARROW_RIGHT, NULL }, { BUTTON_DOWN, 1, 2, ARROW_DOWN, NULL },
    { BUTTON_CROSS, 3, 0, -1, "OK" }, { BUTTON_CIRCLE, 3, 1, -1, "Back" }
};

static lowerPart_t Place( const lowerSheet_t *to, int i )
{
    int         by = to->by, wide = to->w / by - 16, keyW = ( wide - 16 ) * 2 / 9, keyH = ( to->h / by - 40 ) / 3;
    int         w, h, x, y;
    lowerPart_t part;

    keyH = keyH > keyW * 5 / 4 ? keyW * 5 / 4 : keyH;
    y = ( to->h / by - 3 * keyH ) / 2 + 8;
    w = keyW;
    h = keyH;
    if ( keys[i].col == 3 ) {                   // two of them, one and a half high
        w = wide - 16 - 3 * keyW;
        h = keyH * 3 / 2;
        x = 8 + 3 * keyW + 16;
    } else {
        x = 8 + keys[i].col * keyW;
    }
    y += keys[i].row * h;
    part.x0 = x * by;
    part.y0 = y * by;
    part.x1 = ( x + w - GAP ) * by;
    part.y1 = ( y + h - GAP ) * by;
    return part;
}

static unsigned Key( const lowerSheet_t *to )
{
    int pressed = LowerTouch_Pressed().number;

    (void)to;
    return Lower_Sum( LOWER_SUM, &pressed, sizeof( pressed ) );
}

static unsigned Stir( void )
{
    return 1;
}

static void Begin( const lowerSheet_t *to )
{
    (void)to;
}

static lowerStep_t Step( const lowerSheet_t *to )
{
    static const char   title[] = "For the page above";
    int                 by = to->by, i;
    lowerSpot_t         on = LowerTouch_Pressed();

    Lower_Fill( to, 0, 0, to->w, to->h, LOWER_BACK );
    Lower_Write( to, ( to->w - (int)strlen( title ) * MENU_LETTER_STEP * by ) / 2, 8 * by, LETTERS_WHITE, title );
    for ( i = 0; i < KEYS; i++ ) {
        lowerPart_t at = Place( to, i );
        int         w = at.x1 - at.x0, h = at.y1 - at.y0;

        SetMenu_WriteWindow( to->dots, to->w, to->h, at.x0, at.y0, by, w / by, h / by );
        if ( keys[i].arrow >= 0 ) {
            Lower_Arrow( to, at.x0 + w / 2, at.y0 + h / 2, 12 * by, keys[i].arrow );
        } else {
            Lower_Write( to, at.x0 + ( w - (int)strlen( keys[i].name ) * MENU_LETTER_STEP * by ) / 2, at.y0 + ( h - MENU_LETTER_H * by ) / 2, LETTERS_WHITE, keys[i].name );
        }
        if ( on.what == ON_KEY && on.number == (int)keys[i].button ) {
            Lower_Edge( to, at.x0, at.y0, w, h, 3 * by, PRESSED );
        }
    }
    return STEP_DONE;
}

static lowerSpot_t At( const lowerSheet_t *to, int x, int y )
{
    lowerSpot_t on = { ON_NOTHING, 0 };
    int         i;

    for ( i = 0; i < KEYS; i++ ) {
        lowerPart_t at = Place( to, i );

        if ( x >= at.x0 && x < at.x1 && y >= at.y0 && y < at.y1 ) {
            on.what = ON_KEY;
            on.number = keys[i].button;
        }
    }
    return on;
}

const lowerPage_t lowerPadPage = { Key, Stir, Begin, Step, 15000, NULL, NULL, At };
