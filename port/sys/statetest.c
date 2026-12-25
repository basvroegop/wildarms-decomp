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
// With --state-record the first half ends the run, and all of it goes to a file. --state-replay does the second half with that, in another run:
// of another build, on another system, or from any place in the game. It is made by the machine that reads it and no format to rely on.
//
// "state-test:" is what the lines begin with, and states.py reads them.
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "state.h"
#include "../include/state.h"

#define MOST_CHUNKS     400
#define MOST_BUTTONS    100000
#define MOST_WRITES     200000
#define EACH            64                      // so many pictures are all compared, and later every eighth
#define MOST_WORDS      12                      // that are named

static struct {
    int from, pictures, every;
} chosen;

static char     recordPath[PATH_MAX], replayPath[PATH_MAX];
static int      replayFrom;
#ifdef OTHER_BUILD
static int      testPart[3] = { 1, 2, 3 };      // the ordinary build does not have it, and an older one had two of them: see olderParts in state.c
#endif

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

int StateTest_ChooseRecord( const char *argument )
{
    return snprintf( recordPath, sizeof( recordPath ), "%s", argument ) < (int)sizeof( recordPath );
}

int StateTest_ChooseReplay( const char *argument )
{
    const char *name = strchr( argument, ':' );

    replayFrom = atoi( argument );
    return name && replayFrom > 0 && snprintf( replayPath, sizeof( replayPath ), "%s", name + 1 ) < (int)sizeof( replayPath );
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
// Its "random" sets the game's random numbers, which are kept outside that memory (libc.c): these have a place of their own here.
#define AT_RANDOM   ( RAM_SIZE / 4 )

static struct { int number; unsigned at, value; } *writes;
static int          writeCount, written;

static void NoteWrite( unsigned at, unsigned value )
{
    if ( writeCount < MOST_WRITES ) {
        writes[writeCount].number = number;
        writes[writeCount].at = at;
        writes[writeCount++].value = value;
    }
}

static void WriteAgain( unsigned at, unsigned value )
{
    if ( at == AT_RANDOM ) {
        randomSeed = value;
    } else {
        ( (unsigned *)RAM_BASE )[at] = value;
    }
}

static void PlayAndNote( void )
{
    static unsigned before[RAM_SIZE / 4];
    const unsigned  *memory = (const unsigned *)RAM_BASE;
    unsigned        seedBefore = randomSeed;
    int             i;

    memcpy( before, memory, RAM_SIZE );
    Play_Frame();
    if ( randomSeed != seedBefore ) {
        NoteWrite( AT_RANDOM, randomSeed );
    }
    if ( !memcmp( before, memory, RAM_SIZE ) ) {
        return;
    }
    for ( i = 0; i < RAM_SIZE / 4; i++ ) {
        if ( before[i] != memory[i] ) {
            NoteWrite( i, memory[i] );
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

// The number of a chunk among those of the first time; -1 when it was not there. Another build may have them in another order.
static int NumberOf( const char *name )
{
    const stateChunk_t  *chunk;
    unsigned            at = 0;
    int                 i;

    for ( i = 0; ( chunk = State_NextChunk( &begin, &at ) ) && strcmp( chunk->name, name ); i++ ) {
    }
    return chunk ? i : -1;
}

static void TakeSum( int i, unsigned sum )
{
    if ( i < 0 ) {
        return;
    }
    if ( phase == FIRST ) {
        sums[number][i] = sum;
    } else if ( sums[number][i] != sum ) {
        firstWrong[i] = wrong[i]++ ? firstWrong[i] : number;
        lastWrong[i] = number;
    }
}

static void TakeSums( void )
{
    static int          numbers[MOST_CHUNKS];   // and 1 more: 0 is not known yet
    const stateChunk_t  *chunk;
    unsigned            at = 0;
    int                 i;

    if ( number > EACH && number % 8 ) {
        return;
    }
    State_KeepIn( &now );
    for ( i = 0; i < MOST_CHUNKS && ( chunk = State_NextChunk( &now, &at ) ); i++ ) {
        numbers[i] = numbers[i] ? numbers[i] : NumberOf( chunk->name ) + 1;
        TakeSum( numbers[i] - 1, Sum( chunk + 1, chunk->size ) );
    }
    TakeSum( MOST_CHUNKS, SumOfScreen() );
}

// What is not the same after the last picture, in words.
static void Compare( void )
{
    const stateChunk_t  *chunk, *before;
    unsigned            at = 0, i;
    int                 words, n;

    State_KeepIn( &now );
    while ( ( chunk = State_NextChunk( &now, &at ) ) ) {
        const unsigned *a = (const unsigned *)( chunk + 1 ), *b;

        n = NumberOf( chunk->name );
        before = State_FindChunk( &end, chunk->name );
        if ( n < 0 || !before || before->size != chunk->size ) {
            Log_Always( "state-test: %s was not there or has another size", chunk->name );
            continue;
        }
        b = (const unsigned *)( before + 1 );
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

/* ===== In another run ===== */

static void Pass( FILE *file, int isWritten, void *data, unsigned size )
{
    if ( ( isWritten ? fwrite( data, 1, size, file ) : fread( data, 1, size, file ) ) != size ) {
        Port_Stop( "the file of --state-record or --state-replay is not whole" );
    }
}

static void PassBody( FILE *file, int isWritten, stateBody_t *body )
{
    Pass( file, isWritten, &body->size, sizeof( body->size ) );
    if ( !isWritten ) {
        body->room = body->size;
        body->data = malloc( body->size );
    }
    Pass( file, isWritten, body->data, body->size );
}

static void MakeRoom( void )
{
    if ( !sums ) {
        sums = calloc( chosen.pictures + 1, sizeof( *sums ) );
        buttons = malloc( MOST_BUTTONS * sizeof( *buttons ) );
        writes = malloc( MOST_WRITES * sizeof( *writes ) );
        if ( !sums || !buttons || !writes ) {
            Port_Stop( "no memory for --state-test" );
        }
    }
}

static void PassAll( const char *path, int isWritten )
{
    FILE *file = fopen( path, isWritten ? "wb" : "rb" );

    if ( !file ) {
        Port_Stop( "%s cannot be opened", path );
    }
    Pass( file, isWritten, &chosen, sizeof( chosen ) );
    Pass( file, isWritten, &beginFrame, sizeof( beginFrame ) );
    Pass( file, isWritten, &buttonCount, sizeof( buttonCount ) );
    Pass( file, isWritten, &writeCount, sizeof( writeCount ) );
    MakeRoom();
    PassBody( file, isWritten, &begin );
    PassBody( file, isWritten, &end );
    Pass( file, isWritten, sums, ( chosen.pictures + 1 ) * sizeof( *sums ) );
    Pass( file, isWritten, buttons, buttonCount * sizeof( *buttons ) );
    Pass( file, isWritten, writes, writeCount * sizeof( *writes ) );
    fclose( file );
}

/* ===== The test ===== */

static void Begin( void )
{
    MakeRoom();
    State_KeepIn( &begin );
    Log_Always( "state-test: begins at frame %d, %u bytes, sound at %u", frameCount, begin.size, Sound_WavBytes() );
    memset( wrong, 0, sizeof( wrong ) );
    memset( firstWrong, 0, sizeof( firstWrong ) );
    memset( lastWrong, 0, sizeof( lastWrong ) );
    beginFrame = frameCount;
    State_ForgetLeftovers();                    // for that is what it is like the second time
    buttonCount = given = writeCount = written = number = 0;
    phase = FIRST;
}

static void TakenUp( const char *objection )
{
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
            if ( *recordPath ) {
                PassAll( recordPath, 1 );
                Port_Exit( 0 );
            }
        }
        break;
    case WAITS:
        if ( !*replayPath && !State_NotNow( &begin ) ) {
            TakenUp( State_TakeFrom( &begin ) );
        }
        break;
    case AGAIN:
        number++;
        TakeSums();
        if ( number == chosen.pictures ) {
            Log_Always( "state-test: ends at frame %d, second sound to %u", frameCount, Sound_WavBytes() );
            Compare();
            phase = NOTHING;
            if ( *replayPath ) {
                Port_Exit( 0 );
            }
        }
        break;
    }
}

// At each picture that has been drawn, also of the title and of screens with a loop of their own.
void StateTest_Play( void )
{
    if ( *replayPath && phase == NOTHING && frameCount >= replayFrom ) {
        PassAll( replayPath, 0 );
        chosen.from = 0x7FFFFFFF;
        phase = WAITS;
        State_AskTake( &begin, TakenUp );
    }
    if ( phase == FIRST ) {
        Port_Apart( PlayAndNote );                  // it has to leave nothing on the game's stack: it does not run the second time
    } else if ( !StateTest_IsAgain() ) {
        Play_Frame();
    } else {
        for ( ; phase == AGAIN && written < writeCount && writes[written].number == number; written++ ) {
            WriteAgain( writes[written].at, writes[written].value );
        }
    }
}

#ifdef OTHER_BUILD
STATE_PART( 2, testPart );
#endif
