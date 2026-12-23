// clock.c -- the time the game sees: vertical and horizontal blanks
//
// Two clocks. The real one runs at the console's 59.94 Hz. The fast one stands still until the game waits for a
// vertical blank, so a run does the same thing every time and as quickly as it can: for tests.
#define _GNU_SOURCE
#include <time.h>
#include "port.h"

#define NANOSECONDS     1000000000LL
// 60000 / 1001 vertical blanks a second
#define VBLANK_NS( n )  ( ( n ) * NANOSECONDS * 1001 / 60000 )

int clockFast;

static struct timespec  start;
static int              fastVBlanks;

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

int Clock_VBlanks( void )
{
    return clockFast ? fastVBlanks : (int)( Elapsed() * 60000 / 1001 / NANOSECONDS );
}

int Clock_Lines( void )
{
    return clockFast ? fastVBlanks * LINES_PER_FRAME
                     : (int)( Elapsed() / 1000 * LINES_PER_FRAME * 60 / 1001 / 1000 );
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
        fastVBlanks++;
    } else {
        long long       at = VBLANK_NS( (long long)Clock_VBlanks() + 1 ) + start.tv_nsec + 1000;
        struct timespec wake = { start.tv_sec + at / NANOSECONDS, at % NANOSECONDS };

        while ( clock_nanosleep( CLOCK_MONOTONIC, TIMER_ABSTIME, &wake, NULL ) ) {
        }
    }
}
