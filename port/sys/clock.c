// clock.c -- the time the game sees: vertical and horizontal blanks
//
// Two clocks. The real one runs at the console's 59.94 Hz. The fast one stands still until the game waits for a
// vertical blank, so a run does the same thing every time and as quickly as it can: for tests.
#define _GNU_SOURCE
#include <time.h>
#include "port.h"

#define NANOSECONDS     1000000000LL

// 60000 / 1001 vertical blanks a second, so 60000 in 1001 seconds. Counted from those, or the products would not fit
// after two days.
#define ROUND_NS        ( 1001 * NANOSECONDS )
#define ROUND_BLANKS    60000

static long long Events( long long ns, int inRound )        // how many of inRound a round have passed after ns
{
    return ns / ROUND_NS * inRound + ns % ROUND_NS / 1000 * inRound / ( ROUND_NS / 1000 );
}

static long long BlankTime( long long blank )
{
    return blank / ROUND_BLANKS * ROUND_NS + blank % ROUND_BLANKS * ROUND_NS / ROUND_BLANKS;
}

int clockFast;

static struct timespec  start;
static int              fastVBlanks;
static int              holding;            // Clock_Hold: the game sees the time it was then
static int              heldVBlank, heldLine;
static int              skippedVBlanks;     // the ones the game has not seen; whole ones, so that both clocks tick together

static long long Elapsed( void )
{
    struct timespec now;

    clock_gettime( CLOCK_MONOTONIC, &now );
    return ( now.tv_sec - start.tv_sec ) * NANOSECONDS + ( now.tv_nsec - start.tv_nsec );
}

void Clock_Init( void )
{
    clock_gettime( CLOCK_MONOTONIC, &start );
}

int Clock_HostVBlanks( void )
{
    return clockFast ? fastVBlanks : (int)Events( Elapsed(), ROUND_BLANKS );
}

int Clock_VBlanks( void )
{
    return holding ? heldVBlank : Clock_HostVBlanks() - skippedVBlanks;
}

int Clock_Lines( void )
{
    return holding ? heldLine : clockFast ? fastVBlanks * LINES_PER_FRAME
           : (int)Events( Elapsed(), ROUND_BLANKS * LINES_PER_FRAME ) - skippedVBlanks * LINES_PER_FRAME;
}

// Let go right after a vertical blank, or the game is a part of one short.
void Clock_Hold( int on )
{
    if ( on ) {
        heldLine = Clock_Lines();
        heldVBlank = heldLine / LINES_PER_FRAME;
    } else {
        skippedVBlanks = Clock_HostVBlanks() - heldVBlank;
    }
    holding = on;
}

unsigned Clock_Microseconds( void )
{
    return Elapsed() / 1000;
}

void Clock_Pause( void )
{
    struct timespec millisecond = { 0, 1000000 };

    nanosleep( &millisecond, NULL );
}

void Clock_WaitVBlank( void )
{
    if ( clockFast ) {
        fastVBlanks += !holding;
    } else {
        long long       at = BlankTime( Clock_HostVBlanks() + 1LL ) + start.tv_nsec + 2000;
        struct timespec wake = { start.tv_sec + at / NANOSECONDS, at % NANOSECONDS };

        while ( clock_nanosleep( CLOCK_MONOTONIC, TIMER_ABSTIME, &wake, NULL ) ) {
        }
    }
}
