// statetest.c -- whether a save state is the whole game: --state-test=FRAME:N[:EVERY], for port/tests/states.py
//
// It keeps a state and lets the game play N pictures. What the game got from the controller is noted, and after each picture a sum of
// everything that belongs to a state. Then it takes the state up and gives the game the same buttons: after each picture the sums have to be the
// same ones. The scripted player stands still meanwhile and goes on after it, for then the game is where it was. So the test can come
// again and again in one run, and that run has to end like one without the test. What it writes into the game's memory itself is noted too.
//
// Only with --fast, for only then the game does the same thing twice. Some words of the memory may differ: a few functions of the game copy what
// earlier calls have left on the stack. How many, and where, is said at the end. The picture on the screen is compared as well. Its first ones
// differ, where the port shows more than the console: it begins anew with that (state.c).
//
// "state-test:" is what the lines begin with, and states.py reads them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "state.h"

#define MOST_CHUNKS     400
#define MOST_BUTTONS    100000
#define MOST_WRITES     200000
#define EACH            64                      // so many pictures are all compared, and later every eighth
#define MOST_WORDS      12                      // that are named

static struct {
    int from, pictures, every;
} chosen;

static enum { NOTHING, FIRST, WAITS, AGAIN } phase;     // WAITS: for a moment to take it up

static stateBody_t  begin, end, now;            // the state, the game after the N pictures, and any one between
static unsigned     (*sums)[MOST_CHUNKS + 1];   // of each picture; the last one is of what the screen shows
static unsigned     *buttons;
static int          buttonCount, given;
static int          number;                     // of the pictures since the state
static int          beginFrame;
static int          wrong[MOST_CHUNKS + 1], firstWrong[MOST_CHUNKS + 1], lastWrong[MOST_CHUNKS + 1];

int StateTest_Choose( const char *argument )
{
    int count = sscanf( argument, "%d:%d:%d", &chosen.from, &chosen.pictures, &chosen.every );

    return count >= 2 && chosen.from > 0 && chosen.pictures > 0 && ( count == 2 || chosen.every > chosen.pictures );
}

int StateTest_IsAgain( void )
{
    return phase == WAITS || phase == AGAIN;
}

void StateTest_Note( unsigned held )
{
    if ( phase == FIRST && buttonCount < MOST_BUTTONS ) {
        buttons[buttonCount++] = held;
    }
}

unsigned StateTest_Given( void )
{
    return phase == AGAIN && given < buttonCount ? buttons[given++] : 0;
}

// What the scripted player writes into the game's memory between two pictures, when it gives an order in a battle for example: a word at a time.
static struct { int number; unsigned at, value; } *writes;
static int          writeCount, written;

static void PlayAndNote( void )
{
    static unsigned before[RAM_SIZE / 4];
    const unsigned  *memory = (const unsigned *)RAM_BASE;
    int             i;

    memcpy( before, memory, RAM_SIZE );
    Play_Frame();
    if ( !memcmp( before, memory, RAM_SIZE ) ) {
        return;
    }
    if ( !writes && !( writes = malloc( MOST_WRITES * sizeof( *writes ) ) ) ) {
        Port_Stop( "no memory for --state-test" );
    }
    for ( i = 0; i < RAM_SIZE / 4 && writeCount < MOST_WRITES; i++ ) {
        if ( before[i] != memory[i] ) {
            writes[writeCount].number = number;
            writes[writeCount].at = i;
            writes[writeCount++].value = memory[i];
        }
    }
}

void StateTest_Play( void )
{
    if ( phase == FIRST ) {
        PlayAndNote();
    } else if ( !StateTest_IsAgain() ) {
        Play_Frame();
    } else {
        for ( ; phase == AGAIN && written < writeCount && writes[written].number == number; written++ ) {
            ( (unsigned *)RAM_BASE )[writes[written].at] = writes[written].value;
        }
    }
}

static unsigned Sum( const void *data, unsigned size )
{
    const unsigned  *word = data;
    unsigned        sum = 2166136261u;

    for ( size = ( size + 3 ) / 4; size; size-- ) {
        sum = ( sum ^ *word++ ) * 16777619u;
        sum ^= sum >> 15;
    }
    return sum;
}

static unsigned SumOfScreen( void )
{
    static unsigned dots[PICTURE_DOTS];
    int             w, h, more, by;

    return Screen_Read( dots, &w, &h, &more, &by ) ? Sum( dots, w * by * h * by * sizeof( *dots ) ) : 0;
}

static void TakeSums( void )
{
    const stateChunk_t  *chunk;
    unsigned            at = 0;
    int                 i;

    if ( number > EACH && number % 8 ) {
        return;
    }
    State_KeepIn( &now );
    for ( i = 0; i <= MOST_CHUNKS; i++ ) {
        unsigned sum = 0;

        if ( i == MOST_CHUNKS ) {
            sum = SumOfScreen();
        } else if ( ( chunk = State_NextChunk( &now, &at ) ) ) {
            sum = Sum( chunk + 1, chunk->size );
        }
        if ( phase == FIRST ) {
            sums[number][i] = sum;
        } else if ( sums[number][i] != sum ) {
            firstWrong[i] = wrong[i]++ ? firstWrong[i] : number;
            lastWrong[i] = number;
        }
    }
}

// What is not the same after the last picture, in words.
static void Compare( void )
{
    const stateChunk_t  *chunk, *before;
    unsigned            at = 0, i;
    int                 words, n = 0;

    State_KeepIn( &now );
    for ( ; ( chunk = State_NextChunk( &now, &at ) ); n++ ) {
        const unsigned *a = (const unsigned *)( chunk + 1 ), *b;

        before = State_FindChunk( &end, chunk->name );
        b = (const unsigned *)( before + 1 );
        if ( !before || before->size != chunk->size ) {
            Log_Always( "state-test: %s has another size", chunk->name );
            continue;
        }
        for ( i = words = 0; i < chunk->size / 4; i++ ) {
            if ( a[i] != b[i] && words++ < MOST_WORDS ) {
                Log_Always( "state-test: %s +0x%X: 0x%08X, and was 0x%08X", chunk->name, i * 4, a[i], b[i] );
            }
        }
        if ( words || wrong[n] ) {
            Log_Always( "state-test: differs: %s: %d words at the end, %d pictures from %d to %d", chunk->name, words, wrong[n], firstWrong[n],
                        lastWrong[n] );
        }
    }
    Log_Always( "state-test: screen: %d pictures from %d to %d", wrong[MOST_CHUNKS], firstWrong[MOST_CHUNKS], lastWrong[MOST_CHUNKS] );
}

static void Begin( void )
{
    if ( !sums ) {
        sums = malloc( ( chosen.pictures + 1 ) * sizeof( *sums ) );
        buttons = malloc( MOST_BUTTONS * sizeof( *buttons ) );
        if ( !sums || !buttons ) {
            Port_Stop( "no memory for --state-test" );
        }
    }
    State_KeepIn( &begin );
    Log_Always( "state-test: begins at frame %d, %u bytes, sound at %u", frameCount, begin.size, Sound_WavBytes() );
    memset( wrong, 0, sizeof( wrong ) );
    memset( firstWrong, 0, sizeof( firstWrong ) );
    memset( lastWrong, 0, sizeof( lastWrong ) );
    beginFrame = frameCount;
    buttonCount = given = writeCount = written = number = 0;
    phase = FIRST;
}

static void TakeUp( void )
{
    const char *objection = State_TakeFrom( &begin );

    if ( objection ) {
        Port_Stop( "--state-test: %s", objection );
    }
    Input_HeedHeld();                           // the player's buttons go on where they were, after it
    Log_Always( "state-test: again from frame %d, sound at %u", frameCount, Sound_WavBytes() );
    frameCount = beginFrame;
    number = 0;
    phase = AGAIN;
}

void StateTest_Frame( void )
{
    if ( !chosen.from ) {
        return;
    }
    switch ( phase ) {
    case NOTHING:
        if ( frameCount >= chosen.from && !State_NotNow( NULL ) ) {
            chosen.from = chosen.every ? frameCount + chosen.every : 0x7FFFFFFF;
            Begin();
        }
        break;
    case FIRST:
        number++;
        TakeSums();
        if ( number == chosen.pictures ) {
            State_KeepIn( &end );
            Log_Always( "state-test: first sound to %u", Sound_WavBytes() );
            phase = WAITS;
        }
        break;
    case WAITS:
        if ( !State_NotNow( &begin ) ) {
            TakeUp();
        }
        break;
    case AGAIN:
        number++;
        TakeSums();
        if ( number == chosen.pictures ) {
            Log_Always( "state-test: ends at frame %d, second sound to %u", frameCount, Sound_WavBytes() );
            Compare();
            phase = NOTHING;
        }
        break;
    }
}
