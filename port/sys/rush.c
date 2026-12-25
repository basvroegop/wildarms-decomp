// rush.c -- a stretch of the game that nobody gets to see: it runs as fast as the machine can, without its sounds, while the screen keeps
// the picture from before it
//
// For the start of a battle with the option "Battle transition" on "Fast" (port/game/quickwipe.c). The camera sweeps in, the party walks
// to its places, the monsters grow: four seconds in which the game also reads its files and sets the battle up. Nothing of that
// is left out. The game goes through all of its frames, so the battle that then stands there is the one that would have stood
// there without the option, random numbers and all. Only its vertical blanks come as quickly as it asks for them (clock.c),
// what it would draw into its picture is not drawn (libgpu.c), and the sounds it makes are silent (SsUtKeyOn, libsnd.c). The
// music has a clock of its own and plays on as if nothing had happened.
//
// The last two frames are drawn, one for each of the game's two pictures, and then the kept picture fades over into the game's in some
// more: the player can give commands meanwhile. A battle has 30 pictures a second, so half of these steps are shown with a picture that
// was there already (Screen_VBlank), and fast forward waits until they are over (HostVBlank, libetc.c): else two or three steps
// were left, and it looked like none. Buttons that are held when it begins, or are pressed before the battle can be seen, count again
// when they have been let go: they were meant for the field.
#include "port.h"
#include "../include/quickwipe.h"

#define AT_MOST         1200                    // vertical blanks; the longest start of a battle takes 300
#define DRAWN           2                       // frames
#define LIGHT_STEPS     8                       // vertical blanks
#define COVERED         6                       // the same: three pictures at the console's slowest

int             rushing;

static int      drawn;                          // of the last frames
static int      since;                          // the vertical blank it began at
static unsigned sinceTime;                      // and the time in microseconds; later that at which it became light
static int      step = LIGHT_STEPS;            // the step it is at; less than 0: Rush_Cover's
static int      shown;                          // pictures of these steps that went to the window

void Rush_Begin( void )
{
    if ( rushing ) {
        return;
    }
    Port_Apart( Screen_Keep );
    rushing = 1;
    drawn = step = shown = 0;
    since = Clock_VBlanks();
    sinceTime = Clock_Microseconds();
}

// A save state is taken up (state.c): the first pictures lack what only the port draws, for it does that while the game puts a picture
// together. So the one before it stays for a moment, and fades over in the same way.
void Rush_Cover( void )
{
    Port_Apart( Screen_Keep );
    drawn = shown = 0;
    step = -COVERED;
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
    if ( rushing || step == LIGHT_STEPS ) {
        return;
    }
    if ( ++step == LIGHT_STEPS ) {
        Log_Print( LOG_SYS, "rush: light again, %d steps before it in the window, %u ms", shown, ( Clock_Microseconds() - sinceTime ) / 1000 );
    }
}

int Rush_IsLight( void )
{
    return step == LIGHT_STEPS;
}

void Rush_Shown( void )
{
    shown += !rushing && step < LIGHT_STEPS;
}

// A row of the picture on its way to the screen. before: the same row of the one that is kept, beforeCount dots wide (in fast forward
// a picture has fewer dots, fine.c), or NULL for black.
void Rush_Fade( unsigned *dots, int count, const unsigned *before, int beforeCount )
{
    int i, light = step > 0 ? step : 0;

    for ( i = 0; i < count; i++ ) {
        unsigned from = before ? before[i * beforeCount / count] : 0, to = dots[i];

        dots[i] = ( ( ( from & 0xFF00FF ) * ( LIGHT_STEPS - light ) + ( to & 0xFF00FF ) * light ) / LIGHT_STEPS & 0xFF00FF )
                  | ( ( ( from & 0xFF00 ) * ( LIGHT_STEPS - light ) + ( to & 0xFF00 ) * light ) / LIGHT_STEPS & 0xFF00 );
    }
}
