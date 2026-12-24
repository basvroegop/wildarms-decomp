// rush.c -- a stretch of the game that nobody gets to see: it runs as fast as the machine can, with a black screen and without its sounds
//
// For the start of a battle with the option "Into a battle" on "Quick" (port/game/quickwipe.c). The camera sweeps in, the party walks
// to its places, the monsters grow: four seconds in which the game also reads its files and sets the battle up. Nothing of that
// is left out. The game goes through all of its frames, so the battle that then stands there is the one that would have stood
// there without the option, random numbers and all. Only its vertical blanks come as quickly as it asks for them (clock.c),
// what it would draw into its picture is not drawn (libgpu.c), and the sounds it makes are silent (SsUtKeyOn, libsnd.c). The
// music has a clock of its own and plays on as if nothing had happened.
//
// The last two frames are drawn, one for each of the game's two pictures, and then the screen becomes light in some more: the
// player can give commands meanwhile. A battle has 30 pictures a second, so half of these steps are shown with a picture that was there
// already (Screen_VBlank), and fast forward waits until it is light (HostVBlank, libetc.c): else two or three steps were
// left, and it looked like none. Buttons that are held when it begins, or are pressed in the dark, count again
// when they have been let go: they were meant for the field.
#include "port.h"
#include "../include/quickwipe.h"

#define AT_MOST         1200                    // vertical blanks; the longest start of a battle takes 300
#define DRAWN           2                       // frames
#define LIGHT_STEPS     8                       // vertical blanks

int             rushing;

static int      drawn;                          // of the last frames
static int      since;                          // the vertical blank it began at
static unsigned sinceTime;                      // and the time in microseconds; later that at which it became light
static int      light = LIGHT_STEPS;
static int      shown;                          // pictures of these steps that went to the window

void Rush_Begin( void )
{
    if ( rushing ) {
        return;
    }
    rushing = 1;
    drawn = light = shown = 0;
    since = Clock_VBlanks();
    sinceTime = Clock_Microseconds();
}

// The game has done its work for a frame.
void Rush_NextFrame( void )
{
    int blanks = Clock_VBlanks() - since;

    if ( !rushing || ( !drawn && blanks < AT_MOST && !QuickWipe_StandsReady() ) || drawn++ < DRAWN ) {
        return;
    }
    rushing = 0;
    Log_Print( LOG_SYS, "rush: %d vertical blanks in %u ms", blanks, ( Clock_Microseconds() - sinceTime ) / 1000 );
    sinceTime = Clock_Microseconds();
}

int Rush_IsBlind( void )
{
    return rushing && !drawn;
}

void Rush_VBlank( void )
{
    if ( rushing || light == LIGHT_STEPS ) {
        return;
    }
    if ( ++light == LIGHT_STEPS ) {
        Log_Print( LOG_SYS, "rush: light again, %d steps before it in the window, %u ms", shown, ( Clock_Microseconds() - sinceTime ) / 1000 );
    }
}

int Rush_IsLight( void )
{
    return light == LIGHT_STEPS;
}

void Rush_Shown( void )
{
    shown += !rushing && light < LIGHT_STEPS;
}

// A row of the picture on its way to the screen.
void Rush_Shade( unsigned *dots, int count )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        dots[i] = ( ( dots[i] & 0xFF00FF ) * light / LIGHT_STEPS & 0xFF00FF ) | ( ( dots[i] & 0xFF00 ) * light / LIGHT_STEPS & 0xFF00 );
    }
}
