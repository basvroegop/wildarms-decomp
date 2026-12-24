// forward.c -- fast forward: when it is on, and its sign on the screen
//
// The game runs faster because its vertical blanks do (clock.c). The sound has a clock of its own (sound.c) and knows
// nothing of it: the music plays on as it was, and a sound effect sounds as it always does.
//
// Four settings: how fast (0: not at all), with which button of a controller, with which key, and whether it is on as long as
// one holds that or from one press to the next. input.c asks here at each look at the buttons, on the game's thread.
//
// The game has no use for the sticks and for these keys, but it has one for R2, which can be chosen on a controller: it turns a page
// down in a list, and its own "Controller Config." can give it more. As long as fast forward is on in the settings and R2 is its button,
// the game does not get it (Forward_TakeTrigger); else it is the game's as ever. The key that stands for R2 always is.
//
// Only WILDARMS.EXE goes faster, the game itself. The films, the title that waits for the end of its music, the logos and the
// demonstration keep their own time (Program_IsPlayed).
#include "port.h"

int                     forwardSpeed;                   // 0: off, 1: twice, 2: three times, 3: four times as fast
int                     forwardButton, forwardKey;
int                     forwardSwitch;                  // a press turns it on, the next one off

static const unsigned   buttons[] = { BUTTON_R3, BUTTON_RTRIGGER, BUTTON_RSTICK, BUTTON_L3 };
static const unsigned   keys[] = { BUTTON_TAB, BUTTON_F, BUTTON_RCTRL };

#define BOTH_STICKS     ( BUTTON_L3 | BUTTON_R3 )       // these open the settings menu

static int              on;
static int              onBefore;                       // the press
static int              wasHeld, spent;                 // spent: the press was for the menu, until it is let go
static int              ended;                          // Forward_End

void Forward_End( void )
{
    __atomic_store_n( &ended, 1, __ATOMIC_SEQ_CST );
}

#define TO_TITLE        ( BUTTON_SELECT | BUTTON_START | BUTTON_L1 | BUTTON_L2 | BUTTON_R1 )    // with R2: the game's way back to it

unsigned Forward_TakeTrigger( unsigned held )
{
    if ( !( held & BUTTON_RTRIGGER ) || ( forwardSpeed && buttons[forwardButton] == BUTTON_RTRIGGER && Program_IsPlayed()
                                          && ( held & TO_TITLE ) != TO_TITLE ) ) {
        return held;
    }
    return ( held & ~BUTTON_RTRIGGER ) | BUTTON_R2;
}

void Forward_Look( unsigned held )
{
    unsigned    mine = buttons[forwardButton] | keys[forwardKey];
    int         isHeld = ( held & mine ) != 0;

    if ( !wasHeld ) {
        onBefore = on;
    }
    if ( !isHeld ) {
        spent = 0;
    } else if ( ( held & BOTH_STICKS ) == BOTH_STICKS && ( mine & BOTH_STICKS ) && !spent ) {
        spent = 1;
        on = onBefore;                                  // one stick is always a little earlier than the other
    }
    if ( !forwardSwitch ) {
        on = isHeld && !spent;
    } else if ( isHeld && !wasHeld && !spent && !setMenuOpen ) {
        on = !on;
    }
    wasHeld = isHeld;
}

int Forward_IsOn( void )
{
    return on;
}

int Forward_Speed( void )
{
    if ( __atomic_exchange_n( &ended, 0, __ATOMIC_SEQ_CST ) || !forwardSpeed || !Program_IsPlayed() ) {
        on = 0;
    }
    return on ? forwardSpeed + 1 : 1;
}

/* ===== The sign: two triangles in the upper right corner, white with a dark edge. In the left one, when the small map has the right ===== */

#define SIGN_W          13                              // of the console's dots, with the edge
#define SIGN_H          11
#define MARGIN          6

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

// Into one row of a picture for the screen, of w x h of the console's dots, by times as many across and down.
void Forward_DrawSign( unsigned *dots, int row, int w, int h, int more, int by )
{
    int across = by * ( w - more > 320 ? 2 : 1 ), down = by * ( h > 256 ? 2 : 1 );
    int y = row / down - MARGIN, left = smallMap == SMALLMAP_UPPER_RIGHT ? MARGIN : w * by / across - MARGIN - SIGN_W, x, i, j;

    if ( y < 0 || y >= SIGN_H || left < 0 ) {
        return;
    }
    for ( x = 0; x < SIGN_W; x++ ) {
        int near = 0;

        for ( j = -1; j <= 1; j++ ) {
            for ( i = -1; i <= 1; i++ ) {
                near |= IsWhite( x + i, y + j );
            }
        }
        for ( i = 0; near && i < across; i++ ) {
            dots[( left + x ) * across + i] = IsWhite( x, y ) ? 0xF8F8F8 : 0x101010;
        }
    }
}
