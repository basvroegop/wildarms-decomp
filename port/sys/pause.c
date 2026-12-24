// pause.c -- holding the game while a screen of the port's own is open: the settings menu (setmenu.c) or the large map (minimap.c)
//
// The game stands still between two of its frames, wherever it is. For a party that dashes that is the middle of a run: the leader
// stayed in it for as long as the screen was open, and slid on by themselves when it closed, with nothing pressed. So the game first
// gets a controller on which nothing is held, and the screen opens when the leader has come to a stand: as when the player lets go
// of the dash button. Whoever does not dash or slide does not wait.
#include "port.h"
#include "../include/mapview.h"

#define STAND_AT_MOST   45                      // frames. The longest dash takes 33; a slide on ice may go on afterwards

volatile int    setMenuOpen;

static int      waited;                         // frames so far; 0: nothing waits
static int      isWaiting;

int Pause_IsReady( void )
{
    if ( waited < STAND_AT_MOST && Program_IsPlayed() && MapView_IsLeaderSliding() ) {
        waited++;
        isWaiting = 1;
        return 0;
    }
    waited = 0;
    return 1;
}

// At each frame of the game, after everybody who could want to wait: nobody does any more when a door or a battle came first.
void Pause_NextFrame( void )
{
    if ( !isWaiting ) {
        waited = 0;
    }
    isWaiting = 0;
}

int Pause_IsWaiting( void )
{
    return waited > 0;
}

void Pause_Hold( int on )
{
    if ( on ) {
        Clock_SetSpeed( 1 );
        Clock_Hold( 1 );
        Stream_Hold( 1 );
        Input_IgnoreHeld();
        setMenuOpen = 1;
    } else {
        setMenuOpen = 0;
        Stream_Hold( 0 );
        Clock_Hold( 0 );
    }
}
