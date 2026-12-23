// input.c -- the controller the game reads: what the window's keyboard and controllers hold (window.c), and buttons
// pressed by a list on the command line or by the scripted player (play.c), for tests
#include <stdlib.h>
#include <string.h>
#include "port.h"

#define MAX_PRESSES     256
#define PRESS_FRAMES    4               // how long a button stays down when the list does not say

// in the order of the bits: the controller's first byte, then its second
static const char *const buttonNames[16] = {
    "select", "l3", "r3", "start", "up", "right", "down", "left",
    "l2", "r2", "l1", "r1", "triangle", "circle", "cross", "square"
};

static struct {
    int         from, to;               // frames
    unsigned    buttons;
} presses[MAX_PRESSES];
static int      pressCount;

unsigned Input_ButtonByName( const char *name, int length )
{
    int i;

    for ( i = 0; i < 16; i++ ) {
        if ( strlen( buttonNames[i] ) == length && !strncmp( buttonNames[i], name, length ) ) {
            return 1 << i;
        }
    }
    return 0;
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

unsigned Input_Buttons( int port )
{
    unsigned    held;
    int         i;

    if ( port != 0 ) {
        return 0;
    }
    // a tap between two looks counts once
    held = __atomic_exchange_n( &heldSince, 0, __ATOMIC_SEQ_CST ) | __atomic_load_n( &heldNow, __ATOMIC_SEQ_CST )
         | Play_Buttons();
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
    return held;
}
