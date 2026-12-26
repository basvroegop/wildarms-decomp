// clock.c -- the time the game sees: vertical and horizontal blanks
//
// Three clocks. The real one runs at the console's 59.94 Hz. The fast one stands still until the game waits for a
// vertical blank, so a run does the same thing every time and as quickly as it can: for tests.
//
// The third is the player's fast forward (forward.c, Clock_SetSpeed): it stands still like the fast one, and waiting for a
// vertical blank takes a half, a third or a quarter of the real time. So every frame has exactly the blanks it waits for,
// also on a machine that is too slow for the speed: that one runs as fast as it can, and what it is behind is forgotten.
// Its blanks lie on a grid with the real ones, and the real clock takes over at the next one, with the same number.
#define _GNU_SOURCE
#include <pthread.h>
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

static long long EventTime( long long event, int inRound )
{
    return event / inRound * ROUND_NS + event % inRound * ROUND_NS / inRound;
}

int clockFast;

static struct timespec  start;
static int              fastVBlanks;
static int              holding;            // Clock_Hold: the game sees the time it was then
static int              heldVBlank, heldLine;
static int              skippedVBlanks;     // the ones the game has not seen; whole ones, so that both clocks tick together.
                                            // Less than 0 when fast forward has given it more
static int              speed = 1;          // vertical blanks for each real one
static int              forwardVBlank;      // with another speed: the game's
static long long        forwardAt;          // and its place on the grid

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
    return holding ? heldVBlank : speed > 1 && !clockFast ? forwardVBlank : Clock_HostVBlanks() - skippedVBlanks;
}

// After a day and a half they go beyond 32 bits and begin again: only the difference of two is of use.
int Clock_Lines( void )
{
    return holding ? heldLine : clockFast ? ( fastVBlanks - skippedVBlanks ) * LINES_PER_FRAME
           : speed > 1 ? forwardVBlank * LINES_PER_FRAME
           : (int)Events( Elapsed(), ROUND_BLANKS * LINES_PER_FRAME ) - skippedVBlanks * LINES_PER_FRAME;
}

// Let go right after a vertical blank, or the game is a part of one short. Not during fast forward.
void Clock_Hold( int on )
{
    if ( on ) {
        long long now = Elapsed();

        heldVBlank = ( clockFast ? fastVBlanks : (int)Events( now, ROUND_BLANKS ) ) - skippedVBlanks;
        heldLine = clockFast ? heldVBlank * LINES_PER_FRAME
                   : (int)Events( now, ROUND_BLANKS * LINES_PER_FRAME ) - skippedVBlanks * LINES_PER_FRAME;
    } else {
        skippedVBlanks = Clock_HostVBlanks() - heldVBlank;
    }
    holding = on;
}

// From now on it is this vertical blank for the game: a save state is taken up. Not while it is held.
void Clock_GoOnFrom( int vblank )
{
    skippedVBlanks = Clock_HostVBlanks() - vblank;
    forwardVBlank = vblank;
}

int Clock_Speed( void )
{
    return speed;
}

void Clock_SetSpeed( int to )
{
    if ( to == speed ) {
        return;
    }
    if ( speed == 1 ) {
        forwardVBlank = Clock_VBlanks();
    }
    forwardAt = Events( Elapsed(), ROUND_BLANKS * to );
    if ( to == 1 && !clockFast ) {
        skippedVBlanks = Clock_HostVBlanks() - forwardVBlank;
    }
    speed = to;
    Log_Print( LOG_SYS, "speed: %d x", speed );
}

// Microseconds until a vertical blank of the game's, less than 0 when it has been. For the real clock.
int Clock_Until( int vblank )
{
    return ( EventTime( (long long)vblank + skippedVBlanks, ROUND_BLANKS ) - Elapsed() ) / 1000;
}

// When a vertical blank of the host's was, as Clock_Microseconds has it.
unsigned Clock_BlankTime( int hostVBlank )
{
    return EventTime( hostVBlank, ROUND_BLANKS ) / 1000;
}

unsigned Clock_Microseconds( void )
{
    return Elapsed() / 1000;
}

// What this thread has worked, without what the machine gave to others: --slow multiplies only that.
unsigned Clock_Worked( void )
{
#ifdef _WIN32
    return Clock_Microseconds();                // Windows counts it in steps of 15 ms
#else
    struct timespec worked;

    clock_gettime( CLOCK_THREAD_CPUTIME_ID, &worked );
    return worked.tv_sec * 1000000u + worked.tv_nsec / 1000;
#endif
}

// --slow=N: the work since then takes N times as long. Gives what was added.
unsigned Clock_Drag( unsigned worked )
{
    unsigned start = Clock_Microseconds(), more = drawCost > 1 ? ( Clock_Worked() - worked ) * ( drawCost - 1 ) : 0;

    while ( Clock_Microseconds() - start < more ) {
    }
    return more;
}

void Clock_Pause( void )
{
    struct timespec millisecond = { 0, 1000000 };

    nanosleep( &millisecond, NULL );
}

static void SleepUntil( long long at )
{
    struct timespec wake;

    at += start.tv_nsec + 2000;
    wake.tv_sec = start.tv_sec + at / NANOSECONDS;
    wake.tv_nsec = at % NANOSECONDS;
    while ( clock_nanosleep( CLOCK_MONOTONIC, TIMER_ABSTIME, &wake, NULL ) ) {
    }
}

/* ===== Nobody sees the game ===== */

// A phone shows something else: the window's thread says so. The game's own time does not go on, whatever its clock is: what has passed is left out like what a
// menu takes; fast forward and a menu that is open have no count of real blanks, so there is nothing to leave out.
static pthread_mutex_t  standing = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   goesOn = PTHREAD_COND_INITIALIZER;
static volatile int     standsStill;
static volatile int     stillFrom;              // Clock_HostVBlanks

void Clock_StandStill( int on, int blanks )
{
    pthread_mutex_lock( &standing );
    stillFrom = Clock_HostVBlanks() + blanks;
    standsStill = on;
    pthread_cond_broadcast( &goesOn );
    pthread_mutex_unlock( &standing );
}

static void WaitWhileUnseen( void )
{
    int before = Clock_HostVBlanks(), missed;

    pthread_mutex_lock( &standing );
    while ( standsStill ) {
        pthread_cond_wait( &goesOn, &standing );
    }
    pthread_mutex_unlock( &standing );
    missed = Clock_HostVBlanks() - before;
    if ( !holding ) {
        skippedVBlanks += missed;
    }
    Log_Print( LOG_SYS, "clock: the game stood still for %d vertical blanks", missed );
}

void Clock_WaitVBlank( void )
{
    if ( standsStill && Clock_HostVBlanks() - stillFrom >= 0 ) {
        WaitWhileUnseen();
    }
    Record_VBlank();
    if ( clockFast ) {
        fastVBlanks += !holding;
    } else if ( speed > 1 ) {
        long long now = Events( Elapsed(), ROUND_BLANKS * speed );

        if ( forwardAt < now - speed ) {
            forwardAt = now - speed;            // more than a real blank late: not made up for, or there would be a burst
        }
        forwardVBlank++;
        SleepUntil( EventTime( ++forwardAt, ROUND_BLANKS * speed ) );
    } else {
        SleepUntil( EventTime( Clock_HostVBlanks() + 1LL, ROUND_BLANKS ) );
    }
}
