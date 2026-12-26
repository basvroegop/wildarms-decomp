// forward.c -- fast forward: when it is on, and its sign on the screen
//
// The game runs faster because its vertical blanks do (clock.c). The sound has a clock of its own (sound.c) and knows
// nothing of it: the music plays on as it was, and a sound effect sounds as it always does.
//
// Three settings: how fast (0: not at all), and two buttons that switch it on and off. Those are the row "Speed" of the game's own
// "Controller Config." (port/game/controller.c), so they have no line in the settings menu. input.c asks here at each look at
// the buttons, on the game's thread.
//
// The game has no use for the sticks pressed and for some keys, but any other button can be given to fast forward too, and then the game
// does not get it, wherever fast forward works. Two exceptions. All six buttons of the way to the title together are always the
// game's. And the buttons of "Controller Config." are in each save, and these are not: with an older save a button can be both, and
// the only one of its action. Then it is the game's, or nobody could say yes any more.
//
// In a battle it rests: "Battle Speed" is for that (battlespeed.c), and the same buttons change that one there. After the battle it is on
// again if it was before (decided by the user).
//
// Only WILDARMS.EXE goes faster, the game itself. The films, the title that waits for the end of its music, the logos and the
// demonstration keep their own time (Program_IsPlayed).
#include "port.h"
#include "touch.h"
#include "../include/controller.h"
#include "../include/state.h"

int                     forwardSpeed;                   // 0: off, 1: twice, 2: three times, 3: four times as fast
int                     speedButtons[2] = { NUMBER_R3, NUMBER_TAB };

static int              switched;
static int              ended;                          // Forward_End
static unsigned         taken;
static press_t          press, touched;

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

// Whether one of these buttons has been pressed since the last look. A stick counts when it is let go and the other one was not pressed
// meanwhile, for both open the settings menu. own: 0 while they mean nothing.
int Press_Counts( press_t *press, unsigned held, unsigned own )
{
    unsigned    pressed = held & ~press->before;
    int         counts = ( pressed & own & ~BOTH_STICKS ) != 0;

    press->before = held;
    if ( !own ) {
        press->sticks = 0;
    } else if ( pressed & BOTH_STICKS ) {
        press->sticks |= held & BOTH_STICKS;
    } else if ( !( held & BOTH_STICKS ) ) {
        counts |= press->sticks != BOTH_STICKS && press->sticks & own;
        press->sticks = 0;
    }
    return counts;
}

unsigned Speed_Buttons( void )
{
    unsigned    own = 0;
    int         i;

    for ( i = 0; i < 2; i++ ) {
        if ( speedButtons[i] != mapButtons[0] && speedButtons[i] != mapButtons[1] ) {       // by an older settings.txt
            own |= Input_ButtonOf( speedButtons[i] );
        }
    }
    return ( own & ~Controller_Needs( own & GAME_BUTTONS ) ) | BUTTON_SPEED;
}

unsigned Forward_Look( unsigned held )
{
    int isOthers = setMenuOpen || ( held & TO_TITLE ) == TO_TITLE;

    taken = 0;
    if ( controllerOpen ) {                             // there the buttons are given away
        Try( held );
    } else if ( forwardSpeed && Program_IsPlayed() && !BattleSpeed_InBattle() ) {
        taken = Speed_Buttons();
        if ( taken == BUTTON_SPEED && !Lower_IsOn() && !Touch_IsShown() ) {
            switched = 0;                               // nothing could end it
        }
        taken &= ~BUTTON_SPEED;
    }
    if ( Press_Counts( &press, held, isOthers ? 0 : taken ) ) {
        switched = !switched;
    }
    if ( Press_Counts( &touched, held, isOthers || controllerOpen || !Program_IsPlayed() || BattleSpeed_InBattle() ? 0 : BUTTON_SPEED ) ) {
        Forward_Toggle();
    }
    return isOthers ? held : held & ~taken;
}

// The button for a finger, on the second screen or over the picture (touch.c). It has to do something when fast forward is "Off" too.
void Forward_Toggle( void )
{
    switched = !switched || !forwardSpeed;
    forwardSpeed = forwardSpeed ? forwardSpeed : 1;
    Log_Print( LOG_SYS, "fast forward: %s", switched ? "on" : "off" );
}

unsigned Forward_Taken( void )
{
    return taken;
}

int Forward_IsOn( void )
{
    return switched && !controllerOpen && !BattleSpeed_InBattle();
}

int Forward_Speed( void )
{
    int isOver = __atomic_exchange_n( &ended, 0, __ATOMIC_SEQ_CST ) && !BattleSpeed_InBattle();     // there it rests anyway

    if ( isOver || !forwardSpeed || !Program_IsPlayed() ) {
        switched = 0;
    }
    return Forward_IsOn() ? forwardSpeed + 1 : 1;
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
STATE_OUT( "settings", forwardSpeed, speedButtons );
STATE_OUT( "of the buttons that are held now", ended, taken, press, touched, tried, found );
