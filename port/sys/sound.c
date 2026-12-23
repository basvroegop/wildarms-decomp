// sound.c -- the sound's clock: who asks for the next samples, and where they go
//
// The music has a clock of its own, the samples that have been made: the sequencer's ticks and the disc's stream hang on
// that, not on the game's vertical blanks. Who makes the samples:
// - the sound device, when it asks for them (its own thread);
// - without a device, or when it stops asking, the game's thread, as many as time has passed: the music goes on unheard
//   and ends, so that a game that waits for the end of a track gets on;
// - with --fast the game's thread, exactly one vertical blank's worth a blank, so that a run gives the same sound every
//   time.
// Everything that touches the chip, the sequencer or the stream does so between Sound_Lock and Sound_Unlock.
//
// For a fast-forward that leaves the music alone (port/WISHLIST.md): run clock.c's vertical blanks faster and leave this
// file as it is.
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "port.h"

#define CHUNK               256             // samples made at a time, at most
#define LONGEST_GAP         2000000         // time without sound that is made up for; more was a program held still
#define DEVICE_PATIENCE     1000000         // microseconds without a question before the device counts as gone

int                     soundOff;           // --no-sound

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static void             (*tick)( void );
static long long        made;               // samples since the start: the clock
static long long        ticks;              // the next tick, on a fixed grid
static int              blanks;             // --fast: vertical blanks so far
static int              deviceOn;           // the device asks for samples
static unsigned         askedAt, madeAt;    // when it last did; up to when the game's thread made samples
static FILE             *wav;
static unsigned         wavBytes;

// The first sample of a vertical blank or a tick: 60000 / 1001 a second, so 735.735 samples each.
static long long SampleOf( long long blank )
{
    return blank * 147147 / 200;
}

void Sound_Lock( void )
{
    pthread_mutex_lock( &lock );
}

void Sound_Unlock( void )
{
    pthread_mutex_unlock( &lock );
}

void Sound_SetTick( void (*function)( void ) )
{
    tick = function;
}

/* ===== The file ===== */

static void WriteHeader( void )
{
    unsigned header[11] = {
        0x46464952, 36 + wavBytes, 0x45564157,                  // "RIFF", "WAVE"
        0x20746D66, 16, 1 | 2 << 16, SOUND_RATE, SOUND_RATE * 4, 4 | 16 << 16,      // "fmt ": whole numbers, two sides
        0x61746164, wavBytes                                    // "data"
    };

    fwrite( header, sizeof( header ), 1, wav );
}

int Sound_OpenWav( const char *path )
{
    wav = fopen( path, "wb" );
    if ( wav ) {
        WriteHeader();
    }
    return wav != NULL;
}

// At the end of the program, also when another thread stopped in the middle of making sound: it does not wait for long.
void Sound_Finish( void )
{
    struct timespec until;

    if ( wav ) {
        clock_gettime( CLOCK_REALTIME, &until );
        until.tv_sec++;
        pthread_mutex_timedlock( &lock, &until );               // and keeps it: nothing is to follow
        rewind( wav );
        WriteHeader();
        fclose( wav );
        wav = NULL;
    }
}

/* ===== Making sound ===== */

static void Make( short *out, int count )
{
    static short    stream[2 * CHUNK], mixed[2 * CHUNK];

    while ( count > 0 ) {
        short   *to = out ? out : wav ? mixed : NULL;
        int     n = count < CHUNK ? count : CHUNK;

        if ( made == SampleOf( ticks ) ) {
            ticks++;
            if ( tick ) {
                tick();
            }
        }
        if ( made + n > SampleOf( ticks ) ) {
            n = SampleOf( ticks ) - made;
        }
        Stream_Render( stream, n );
        Spu_Render( to, stream, n );
        if ( wav ) {
            wavBytes += fwrite( to, 1, n * 4, wav );
        }
        made += n;
        count -= n;
        out = out ? out + n * 2 : NULL;
    }
}

// On the device's thread.
static void Fill( short *out, int count )
{
    Sound_Lock();
    deviceOn = 1;
    askedAt = Clock_Microseconds();
    Make( out, count );
    Sound_Unlock();
}

void Sound_Init( void )
{
    Spu_Init();
}

void Sound_OpenDevice( void )
{
    if ( !soundOff && !clockFast ) {
        Window_OpenSound( Fill );
    }
}

// On the game's thread, after its work for a vertical blank.
void Sound_VBlank( void )
{
    unsigned now;

    Sound_Lock();
    now = Clock_Microseconds();                         // not before the lock: the device may ask in between
    if ( clockFast ) {
        blanks++;
        Make( NULL, SampleOf( blanks ) - made );
    } else if ( deviceOn && now - askedAt > DEVICE_PATIENCE ) {
        Log_Print( LOG_SND, "the sound device does not ask any more" );
        deviceOn = 0;
        madeAt = askedAt;
    }
    if ( !clockFast && !deviceOn ) {
        int count;

        if ( now - madeAt > LONGEST_GAP ) {             // or the first time
            madeAt = now;
        }
        count = (long long)( now - madeAt ) * SOUND_RATE / 1000000;

        madeAt += (long long)count * 1000000 / SOUND_RATE;
        Make( NULL, count );
    }
    Sound_Unlock();
}
