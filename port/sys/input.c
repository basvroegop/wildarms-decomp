// input.c -- the controller the game reads: what the window's keyboard and controllers hold (window.c), and buttons
// pressed by a list on the command line, for tests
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

int Input_ParsePresses( const char *list )
{
    while ( *list ) {
        char    *end;
        int     i, frame = strtol( list, &end, 10 );
        size_t  length;

        if ( end == list || *end != ':' || pressCount == MAX_PRESSES ) {
            return 0;
        }
        list = end + 1;
        length = strcspn( list, ",*" );
        for ( i = 0; i < 16; i++ ) {
            if ( strlen( buttonNames[i] ) == length && !strncmp( buttonNames[i], list, length ) ) {
                break;
            }
        }
        if ( i == 16 ) {
            return 0;
        }
        presses[pressCount].from = frame;
        presses[pressCount].to = frame + PRESS_FRAMES;
        presses[pressCount].buttons = 1 << i;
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
    held = __atomic_exchange_n( &heldSince, 0, __ATOMIC_SEQ_CST ) | __atomic_load_n( &heldNow, __ATOMIC_SEQ_CST );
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
