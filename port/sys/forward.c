// forward.c -- fast forward: when it is on, and its sign on the screen
//
// The game runs faster because its vertical blanks do (clock.c). The sound has a clock of its own (sound.c) and knows
// nothing of it: the music plays on as it was, and a sound effect sounds as it always does.
//
// Five settings: how fast (0: not at all), two buttons to hold and two that switch it on and off. The last four are rows of the game's
// own "Controller Config." (port/game/controller.c), so they are no rows of the settings menu. input.c asks here at each look at
// the buttons, on the game's thread.
//
// The game has no use for the sticks pressed and for some keys, but any other button can be given to fast forward too, and then the game
// does not get it, wherever fast forward works. Two exceptions. All six buttons of the way to the title together are always the
// game's. And the buttons of "Controller Config." are in each save, and these are not: with an older save a button can be both, and
// the only one of its action. Then it is the game's, or nobody could say yes any more.
//
// Only WILDARMS.EXE goes faster, the game itself. The films, the title that waits for the end of its music, the logos and the
// demonstration keep their own time (Program_IsPlayed).
#include "port.h"
#include "../include/controller.h"
#include "../include/state.h"

int                     forwardSpeed;                   // 0: off, 1: twice, 2: three times, 3: four times as fast
int                     forwardButtons[2][2] = { { NUMBER_R3, NUMBERS - 2 } };      // Tab

static int              on;
static int              switched, switchedBefore;       // before the press
static int              wasHeld, wasSwitch, spent;      // spent: the press was for the menu, until it is let go
static int              ended;                          // Forward_End
static unsigned         taken;

void Forward_End( void )
{
    __atomic_store_n( &ended, 1, __ATOMIC_SEQ_CST );
}

/* ===== A button for "Controller Config." that the game does not know ===== */

static unsigned         tried;                          // pressed together, until all are let go
static int              found;

// The sticks pressed count when they are let go: until then the press may become the one of both, which opens the settings menu. And who
// presses a stick pushes it a little.
static void Try( unsigned held )
{
    int number;

    held &= ~GAME_BUTTONS;
    if ( setMenuOpen ) {
        tried = 0;
        return;
    }
    if ( held ) {
        tried |= held;
        return;
    }
    if ( tried && ( tried & BOTH_STICKS ) != BOTH_STICKS ) {
        found = NUMBER_RSTICK;
        for ( number = NUMBER_L3; number <= NUMBERS; number++ ) {
            if ( number != NUMBER_RSTICK && tried & Input_ButtonOf( number ) ) {
                found = number;
            }
        }
    }
    tried = 0;
}

int Forward_FoundButton( void )
{
    int number = found;

    found = 0;
    return number;
}

/* ===== When it is on ===== */

static unsigned ButtonsOf( int row )
{
    return Input_ButtonOf( forwardButtons[row][0] ) | Input_ButtonOf( forwardButtons[row][1] );
}

unsigned Forward_Look( unsigned held )
{
    unsigned    hold = ButtonsOf( 0 ), change = ButtonsOf( 1 );
    int         works = forwardSpeed && Program_IsPlayed(), isHeld, isSwitch;

    taken = 0;
    if ( controllerOpen ) {                             // there the buttons are given away
        Try( held );
        on = 0;
        return held;
    }
    if ( works && ( hold | change ) & GAME_BUTTONS ) {
        unsigned needed = Controller_Needs( ( hold | change ) & GAME_BUTTONS );

        hold &= ~needed;
        change &= ~needed;
    }
    taken = works ? hold | change : 0;
    isHeld = ( held & ( hold | change ) ) != 0;
    isSwitch = ( held & change ) != 0;
    if ( !wasHeld ) {
        switchedBefore = switched;
    }
    if ( !isHeld ) {
        spent = 0;
    } else if ( ( held & BOTH_STICKS ) == BOTH_STICKS && ( hold | change ) & BOTH_STICKS && !spent ) {
        spent = 1;
        switched = switchedBefore;                      // one stick is always a little earlier than the other
    }
    if ( isSwitch && !wasSwitch && !spent && !setMenuOpen ) {
        switched = !switched;
    }
    if ( !change ) {
        switched = 0;                                   // nothing could end it
    }
    on = switched || ( held & hold && !spent );
    wasHeld = isHeld;
    wasSwitch = isSwitch;
    if ( !works || setMenuOpen || ( held & TO_TITLE ) == TO_TITLE ) {
        return held;
    }
    return held & ~( hold | change );
}

unsigned Forward_Taken( void )
{
    return taken;
}

int Forward_IsOn( void )
{
    return on;
}

int Forward_Speed( void )
{
    if ( __atomic_exchange_n( &ended, 0, __ATOMIC_SEQ_CST ) || !forwardSpeed || !Program_IsPlayed() ) {
        on = switched = 0;
    }
    return on ? forwardSpeed + 1 : 1;
}

/* ===== The sign: two triangles in the upper right corner, white with a dark edge. In the left one, when the small map has the right ===== */

static int IsWhite( int x, int y )
{
    int away = y < 5 ? 5 - y : y - 5, i;

    for ( i = 1; i <= 7; i += 6 ) {
        if ( x >= i && x < i + 5 - away ) {
            return 1;
        }
    }
    return 0;
}

// Where a sign begins in a picture of so many of the console's dots.
int Forward_SignLeft( int w )
{
    return smallMap == SMALLMAP_UPPER_RIGHT ? SIGN_MARGIN : w - SIGN_MARGIN - SIGN_W;
}

// A sign of SIGN_W x SIGN_H of the console's dots, with the edge, into one row of a picture for the screen, of w x h of the console's dots, by
// times as many across and down.
void Forward_DrawInCorner( int (*isWhite)( int x, int y ), unsigned *dots, int row, int w, int h, int more, int by )
{
    int across = by * ( w - more > 320 ? 2 : 1 ), down = by * ( h > 256 ? 2 : 1 );
    int y = row / down - SIGN_TOP, left = Forward_SignLeft( w * by / across ), x, i, j;

    if ( y < 0 || y >= SIGN_H || left < 0 ) {
        return;
    }
    for ( x = 0; x < SIGN_W; x++ ) {
        int near = 0;

        for ( j = -1; j <= 1; j++ ) {
            for ( i = -1; i <= 1; i++ ) {
                near |= isWhite( x + i, y + j );
            }
        }
        for ( i = 0; near && i < across; i++ ) {
            dots[( left + x ) * across + i] = isWhite( x, y ) ? 0xF8F8F8 : 0x101010;
        }
    }
}

void Forward_DrawSign( unsigned *dots, int row, int w, int h, int more, int by )
{
    Forward_DrawInCorner( IsWhite, dots, row, w, h, more, by );
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, switched );
STATE_OUT( "settings", forwardSpeed, forwardButtons );
STATE_OUT( "of the buttons that are held now", on, switchedBefore, wasHeld, wasSwitch, spent, ended, taken, tried, found );
