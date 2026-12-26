// clock_test.c -- the port's clock (port/sys/clock.c) without the game and without waiting: the time is made here, so that
// months of it pass, with fast forward now and then. forward.py builds and starts it.
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static long long now = 5 * 1000000000LL + 123456789;      // nanoseconds of this test's own clock

static int FakeTime( int clock, struct timespec *to )
{
    to->tv_sec = now / 1000000000;
    to->tv_nsec = now % 1000000000;
    return 0;
}

static int FakeSleep( int clock, int flags, const struct timespec *until, struct timespec *left )
{
    long long at = until->tv_sec * 1000000000LL + until->tv_nsec;

    now = at > now ? at : now;
    return 0;
}

#define clock_gettime   FakeTime
#define clock_nanosleep FakeSleep
#include "../../sys/clock.c"

int drawCost = 1;                           // main.c's

void Log_Print( logKind_t kind, const char *format, ... )
{
}

#define BLANK           ( 1001 * 1000000000LL / 60000 )

static int      wrong;
static unsigned game;                       // what the game should have counted
static int      sooner;                     // blanks in a row that came too soon

static void Expect( int right, const char *what )
{
    if ( !right && wrong++ < 10 ) {
        printf( "%s: at %.3f s, speed %d, %d blanks for %u, %d lines\n", what, now / 1e9, speed, Clock_VBlanks(), game, Clock_Lines() );
    }
}

// A frame of the game: some work, then a wait for so many blanks. late: microseconds of work.
static void Frame( int blanks, int late, int to )
{
    unsigned    line = Clock_Lines();
    long long   before;
    int         i, passed;

    now += late * 1000LL;
    sooner = late < 1000 ? sooner : 0;
    passed = speed == 1 ? Clock_VBlanks() - game : 0;
    Expect( Clock_VBlanks() == game + passed, "a count that jumps" );
    game += passed;
    for ( i = 0; i < blanks; i++ ) {
        Clock_SetSpeed( to );
        Expect( Clock_VBlanks() == game, "a change of speed changes the count" );
        before = now;
        Clock_WaitVBlank();
        game++;
        Expect( Clock_VBlanks() == game, "not one more" );
        Expect( now - before <= BLANK / to + 5000, "it waits too long" );
        // work that took too long is made up for, by one real blank at most: then four come at once, one sooner, and
        // one more when the speed changes just then
        if ( now - before + ( i ? 0 : late * 1000LL ) >= BLANK / to - 5000 ) {
            sooner = 0;
        } else if ( i || late < 1000 ) {
            Expect( ++sooner <= 6, "a burst" );
        }
    }
    i = Clock_Lines() - line;
    Expect( i >= ( blanks - 1 ) * LINES_PER_FRAME && i <= ( blanks + passed + 1 ) * LINES_PER_FRAME, "wrong lines" );
}

// no film is made here (record.c)
void Record_VBlank( void )
{
}

int main( void )
{
    static const long long starts[] = {     // seconds: now, before 2^31 and 2^32 lines and 2^32 microseconds, days, months
        0, 4290, 136200, 272400, 86400 * 3, 86400 * 200
    };
    int i, n, to;

    Clock_Init();
    for ( n = 0; n < sizeof( starts ) / sizeof( starts[0] ); n++ ) {
        now = start.tv_sec * 1000000000LL + start.tv_nsec + starts[n] * 1000000000;
        Clock_SetSpeed( 1 );
        skippedVBlanks = 0;
        game = Clock_VBlanks();
        for ( i = 0; i < 200000; i++ ) {                    // an hour and more
            int kind = rand() % 1000;

            to = i / 500 % 2 ? 1 + i / 1000 % 4 : 1;
            Frame( 1 + i / 3000 % 2, kind == 0 ? 400000 : kind < 20 ? rand() % 40000 : rand() % 1000, to );
            if ( kind == 1 ) {                              // the settings menu
                unsigned line;

                Clock_SetSpeed( 1 );
                Expect( Clock_VBlanks() == game, "a menu changes the count" );
                line = Clock_Lines();
                Clock_Hold( 1 );
                now += 3 * BLANK;
                Clock_WaitVBlank();
                Expect( Clock_VBlanks() == game && Clock_Lines() - line < 2, "the time goes on in the menu" );
                Clock_Hold( 0 );
                Expect( Clock_VBlanks() == game, "the menu has a price" );
            }
        }
        // fast forward gives just so many times as many as pass, and afterwards one a blank
        for ( to = 1; to <= 4; to++ ) {
            long long   begin;
            double      rate;

            Clock_SetSpeed( 1 );
            Clock_WaitVBlank();
            game = Clock_VBlanks();
            Frame( 1, 0, to );
            begin = now;
            for ( i = 0; i < 100000; i++ ) {
                Frame( 1, 100, to );
            }
            rate = 100000.0 * BLANK / ( now - begin );
            Expect( rate > to * 0.99999 && rate < to * 1.00001, "a wrong rate" );
        }
    }
    printf( "%d kinds of start, up to 200 days: %s\n", n, wrong ? "FAILS" : "each blank once, at 1 to 4 x" );
    return wrong != 0;
}
