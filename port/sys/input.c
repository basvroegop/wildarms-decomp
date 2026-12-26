// input.c -- the controller the game reads: what the window's keyboard and controllers hold (window.c), and buttons
// pressed by a list on the command line or by the scripted player (play.c), for tests
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/controller.h"
#include "state.h"

#define MAX_PRESSES     256
#define PRESS_FRAMES    4               // how long a button stays down when the list does not say

// in the order of the bits: the controller's first byte, then its second; then the port's own
static const char *const buttonNames[] = {
    "select", "l3", "r3", "start", "up", "right", "down", "left",
    "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square",
    "rstick", "back1", "back2", "back3", "back4", "misc", "touchpad", "tab", "f", "rctrl", "f5", "f9"
};
#define NAMES           ( sizeof( buttonNames ) / sizeof( buttonNames[0] ) )

static struct {
    int         from, to;               // frames
    unsigned    buttons;
} presses[MAX_PRESSES];
static int      pressCount;

unsigned Input_ButtonByName( const char *name, int length )
{
    int i;

    for ( i = 0; i < NAMES; i++ ) {
        if ( strlen( buttonNames[i] ) == length && !strncmp( buttonNames[i], name, length ) ) {
            return 1 << i;
        }
    }
    return 0;
}

unsigned Input_ButtonOf( int number )
{
    return number == 0 ? 0 : 1 << ( number <= 12 ? ( number + 7 ) % 16 : number + 3 );
}

int Input_ParsePresses( const char *list )
{
    while ( *list ) {
        char    *end;
        int     length, frame = strtol( list, &end, 10 );

        if ( end == list || *end != ':' || pressCount == MAX_PRESSES ) {
            return 0;
        }
        list = end + 1;
        length = strcspn( list, ",*" );
        presses[pressCount].buttons = Input_ButtonByName( list, length );
        if ( !presses[pressCount].buttons ) {
            return 0;
        }
        presses[pressCount].from = frame;
        presses[pressCount].to = frame + PRESS_FRAMES;
        list += length;
        if ( *list == '*' ) {
            presses[pressCount].to = frame + strtol( list + 1, &end, 10 );
            list = end;
        }
        pressCount++;
        if ( *list == ',' ) {
            list++;
        } else if ( *list ) {
            return 0;
        }
    }
    return 1;
}

static unsigned heldNow, heldSince;     // now, and at any moment since the game last looked

void Input_SetHeld( unsigned buttons )
{
    __atomic_store_n( &heldNow, buttons, __ATOMIC_SEQ_CST );
    __atomic_fetch_or( &heldSince, buttons, __ATOMIC_SEQ_CST );
}

int Input_IsHeld( void )
{
    return __atomic_load_n( &heldNow, __ATOMIC_SEQ_CST ) != 0;
}

// Both sticks pressed, or F1 (window.c), ask for the port's menu; one way of the two alone does nothing.
#define DIRECTIONS      ( BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT )

static unsigned ignored;                // held since Input_IgnoreHeld
static unsigned pressedInDark;          // held since a rush (rush.c)

void Input_IgnoreHeld( void )
{
    ignored = ~0u;
}

void Input_HeedHeld( void )
{
    ignored = 0;
}

unsigned Input_Buttons( int port )
{
    static int  asking;
    unsigned    held, given, quick, keys;
    int         i;

    if ( port != 0 ) {
        return 0;
    }
    if ( StateTest_IsAgain() ) {
        return StateTest_Given();
    }
    // a tap between two looks counts once
    held = __atomic_exchange_n( &heldSince, 0, __ATOMIC_SEQ_CST ) | __atomic_load_n( &heldNow, __ATOMIC_SEQ_CST )
         | Play_Buttons();
    keys = Lower_Keys();
    held |= keys ? Actions_Buttons( keys ) : 0;         // of the pad on the second screen
    for ( i = 0; i < pressCount; i++ ) {
        if ( frameCount >= presses[i].from && frameCount < presses[i].to ) {
            held |= presses[i].buttons;
        }
    }
    // the cross of a controller cannot be pressed on two sides
    if ( ( held & ( BUTTON_LEFT | BUTTON_RIGHT ) ) == ( BUTTON_LEFT | BUTTON_RIGHT ) ) {
        held &= ~( BUTTON_LEFT | BUTTON_RIGHT );
    }
    if ( ( held & ( BUTTON_UP | BUTTON_DOWN ) ) == ( BUTTON_UP | BUTTON_DOWN ) ) {
        held &= ~( BUTTON_UP | BUTTON_DOWN );
    }
    if ( ( held & BOTH_STICKS ) == BOTH_STICKS && !asking ) {
        SetMenu_Ask();
    }
    asking = ( held & BOTH_STICKS ) == BOTH_STICKS;
    ignored &= held;
    if ( ignored & DIRECTIONS ) {
        ignored |= DIRECTIONS;              // a stick that is held passes from one direction to the next
    }
    quick = QuickSave_Look( held & ~ignored );      // the others have to see its buttons: both sticks together are none's
    given = BattleSpeed_Look( Forward_Look( StartLine_Look( held & ~ignored ) ) );
    pressedInDark = rushing ? ~0u : pressedInDark & held;
    if ( pressedInDark & DIRECTIONS ) {
        pressedInDark |= DIRECTIONS;
    }
    given = MiniMap_Look( given & ~pressedInDark );
    given &= ~quick;
    given = Pause_IsWaiting() ? 0 : setMenuOpen ? given : given & GAME_BUTTONS;       // the port's own screens have a use for the others
    StateTest_Note( given );
    return given;
}
