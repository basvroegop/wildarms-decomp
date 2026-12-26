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
// So fast forward (forward.c) changes nothing here: the game's vertical blanks come faster and the samples do not. With
// --fast a vertical blank is then worth a half, a third or a quarter of its samples, and none in a rush (rush.c).
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/state.h"

#define CHUNK               256             // samples made at a time, at most
#define LONGEST_GAP         2000000         // time without sound that is made up for; more was a program held still
#define DEVICE_PATIENCE     1000000         // microseconds without a question before the device counts as gone

int                     soundOff;           // --no-sound
int                     soundVolume = VOLUME_FULL;      // the volume setting (settings.c)

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static void             (*tick)( void );
static long long        made;               // samples since the start: the clock
static long long        ticks;              // the next tick, on a fixed grid
static long long        parts;              // --fast: vertical blanks so far, in twelfths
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

unsigned Sound_WavBytes( void )
{
    return wavBytes;
}

int Sound_OpenWav( const char *path )
{
    wav = fopen( path, "wb" );
    if ( wav ) {
        WriteHeader();
    }
    return wav != NULL;
}

static void CloseWav( void )
{
    if ( wav ) {
        rewind( wav );
        WriteHeader();
        fclose( wav );
        wav = NULL;
        wavBytes = 0;
    }
}

void Sound_CloseWav( void )
{
    Sound_Lock();
    CloseWav();
    Sound_Unlock();
}

// At the end of the program, also when another thread stopped in the middle of making sound: it does not wait for long.
void Sound_Finish( void )
{
    struct timespec until;

    if ( wav ) {
        clock_gettime( CLOCK_REALTIME, &until );
        until.tv_sec++;
        pthread_mutex_timedlock( &lock, &until );               // and keeps it: nothing is to follow
        CloseWav();
    }
}

/* ===== The player's volume, and the menu's tones ===== */

#define GAIN_FULL       65536
#define GAIN_STEP       32                  // a sample: from silent to full in 46 ms, so that a change does not click
#define BLIP_SAMPLES    1800                // 41 ms
#define BLIP_LOUDNESS   3000

static int  blipHertz, blipLeft;
static int  gain = -1;                      // the volume in force

void Sound_Blip( int hertz )
{
    Sound_Lock();
    blipHertz = hertz;
    blipLeft = BLIP_SAMPLES;
    Sound_Unlock();
}

static int Clip( int sample )
{
    return sample > 32767 ? 32767 : sample < -32768 ? -32768 : sample;
}

// The last thing before the sound leaves: the chip, the music and the disc know nothing of it. At full volume, without a
// tone, not a bit changes. The square of the setting comes near to even steps for the ear.
static void ApplyVolume( short *samples, int count )
{
    int wanted = GAIN_FULL / ( VOLUME_FULL * VOLUME_FULL ) * soundVolume * soundVolume;

    if ( soundVolume == VOLUME_FULL ) {
        wanted = GAIN_FULL;
    }
    if ( gain < 0 || !samples ) {
        gain = wanted;
    }
    if ( !samples || ( gain == GAIN_FULL && wanted == GAIN_FULL && !blipLeft ) ) {
        return;
    }
    for ( ; count > 0; count--, samples += 2 ) {
        int tone = 0;

        if ( blipLeft ) {
            double along = (double)( BLIP_SAMPLES - blipLeft-- ) / BLIP_SAMPLES;

            tone = BLIP_LOUDNESS * ( 1 - along ) * ( 1 - along )
                   * sin( 2 * M_PI * blipHertz * along * BLIP_SAMPLES / SOUND_RATE );
        }
        if ( gain != wanted ) {
            gain += abs( wanted - gain ) < GAIN_STEP ? wanted - gain : gain < wanted ? GAIN_STEP : -GAIN_STEP;
        }
        samples[0] = Clip( samples[0] + tone ) * (long long)gain >> 16;
        samples[1] = Clip( samples[1] + tone ) * (long long)gain >> 16;
    }
}

/* ===== Making sound ===== */

static void Make( short *out, int count )
{
    static short    stream[2 * CHUNK], mixed[2 * CHUNK];
    static int      tune[2 * CHUNK];            // of a file that plays instead of one of the sequencer's (music.c)
    STATE_OUT( "used at once", stream, mixed, tune );

    while ( count > 0 ) {
        short   *to = out ? out : wav ? mixed : NULL;
        int     n = count < CHUNK ? count : CHUNK, hasTune;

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
        hasTune = Music_IsHeard( MUSIC_TUNE );
        if ( hasTune ) {
            memset( tune, 0, n * 2 * sizeof( tune[0] ) );
            Music_Render( MUSIC_TUNE, tune, n );
        }
        Spu_Render( to, stream, hasTune ? tune : NULL, n );
        if ( to && Music_PreviewIsHeard() ) {
            Music_RenderPreview( to, n );
        }
        ApplyVolume( to, n );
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
    Stream_Init();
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
    Music_Frame();
    now = Clock_Microseconds();                         // not before the lock: the device may ask in between
    if ( clockFast ) {
        parts += 12 / Clock_Speed();
        Make( NULL, parts * 147147 / ( 200 * 12 ) - made );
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

/* ===== Save states (state.h) ===== */

// Another game is taken up, whose samples come from another moment; the clock goes on with those. Called locked.
void Sound_TakenUp( void )
{
    if ( !clockFast ) {
        gain = 0;                               // it swells: a music that begins in the middle of a wave would click
    } else if ( parts * 147147 / ( 200 * 12 ) != made ) {
        parts = ( made * ( 200 * 12 ) + 147146 ) / 147147;      // it is from a program that did not run with --fast
    }
}

STATE_PART( 1, made, ticks, parts );
STATE_OUT( "the player's, and the sound device's", soundOff, soundVolume, lock, deviceOn, askedAt, madeAt, wav, wavBytes, gain, blipHertz, blipLeft );
STATE_OUT( "a function of ours: libsnd.c sets it again", tick );
