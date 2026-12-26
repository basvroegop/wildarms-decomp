// stream.c -- the disc's sound: music and voices in packed sectors between other sectors (XA-ADPCM)
//
// The disc plays by itself: a sector passes every 294 samples of sound at double speed, so its place follows the sound's
// clock (sound.c). A file holds up to eight tracks, one sector of each in turn; the drive hands on only those of the
// file and channel it is told, and each holds exactly the sound of the eight sectors that pass until the next one.
//
// The sectors have 37800 or 18900 samples a second. The drive brings them to 44100 with a table of its own; here a
// sinc with a window does that, of the same length or so.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/state.h"

#define SUBHEADER           16              // in a raw sector: file, channel, kind, coding
#define SOUND_DATA          24
#define GROUPS              18              // of 128 bytes in a sector: 16 of headers and 28 words of samples
#define GROUP_BYTES         128
#define UNITS               8               // in a group, each with its own scale and filter
#define UNIT_SAMPLES        28

#define KIND_SOUND          0x04
#define CODING_STEREO       0x01
#define CODING_HALF_RATE    0x04            // 18900
#define CODING_8_BITS       0x10

#define NEARLY_NONE         32              // sectors: a channel's first one is one of the first few of a file
#define AHEAD               256             // sectors the system is asked to read ahead: under two seconds

static int      playing, position;          // the next sector to pass
static int      held;                       // Stream_Hold
static int      wantFilter, wantFile, wantChannel;
static int      pieceFile, pieceChannel;    // which one of them sounds, -1: not known yet
static int      isReplaced;                 // by a file of a mod (music.c): the disc plays on without being heard
static int      isTakenUp;                  // it goes on in the middle, from a save state
static int      sectorSamples;              // of sound between two sectors
static int      untilSector;

/* ===== To 44100 samples a second ===== */

#define PHASES              7               // 44100 / 37800 is 7 / 6, 44100 / 18900 is 7 / 3
#define TAPS                16
#define WAITING             16384           // samples decoded and not played yet, at most

static short    weights[PHASES][TAPS];
static short    past[2][TAPS];              // the last samples of a track, the newest last
static int      phase;
static short    waiting[WAITING][2];
static unsigned waitingFirst, waitingCount;

static void MakeWeights( void )
{
    int i, k;

    for ( i = 0; i < PHASES; i++ ) {
        double  weight[TAPS], sum = 0;

        for ( k = 0; k < TAPS; k++ ) {
            double t = k - ( TAPS / 2 - 1 ) - (double)i / PHASES;           // the place is between the two in the middle
            double window = cos( M_PI * t / ( TAPS + 1 ) );

            weight[k] = ( t == 0 ? 1 : sin( M_PI * t ) / ( M_PI * t ) ) * window * window;
            sum += weight[k];
        }
        for ( k = 0; k < TAPS; k++ ) {
            weights[i][k] = lrint( 32767 * weight[k] / sum );
        }
    }
}

static int Mixed( const short *samples, const short *weight )
{
    int i, sum = 0;

    for ( i = 0; i < TAPS; i++ ) {
        sum += samples[i] * weight[i];
    }
    sum >>= 15;
    return sum > 32767 ? 32767 : sum < -32768 ? -32768 : sum;
}

void Stream_Init( void )
{
    MakeWeights();
}

static void AddSample( int left, int right, int step )
{
    memmove( past[0], past[0] + 1, sizeof( past[0] ) - sizeof( past[0][0] ) );
    memmove( past[1], past[1] + 1, sizeof( past[1] ) - sizeof( past[1][0] ) );
    past[0][TAPS - 1] = left;
    past[1][TAPS - 1] = right;
    for ( ; phase < PHASES; phase += step ) {
        if ( waitingCount < WAITING ) {
            short *to = waiting[( waitingFirst + waitingCount++ ) % WAITING];

            to[0] = Mixed( past[0], weights[phase] );
            to[1] = Mixed( past[1], weights[phase] );
        }
    }
    phase -= PHASES;
}

/* ===== The sectors ===== */

static int      last[2][2];                 // the last two samples of each side, for the packing

static void UnpackUnit( const unsigned char *group, int unit, int *history, short *samples )
{
    static const int    fromLast[4] = { 0, 60, 115, 98 }, fromOlder[4] = { 0, 0, -52, -55 };
    int                 header = group[4 + unit], i;
    int                 shift = header & 0xF, filter = header >> 4 & 3;

    if ( shift > 12 ) {
        shift = 9;
    }
    for ( i = 0; i < UNIT_SAMPLES; i++ ) {
        int bits = group[16 + i * 4 + unit / 2] >> unit % 2 * 4;
        int sample = ( (short)( bits << 12 ) >> shift )
            + ( ( history[0] * fromLast[filter] + history[1] * fromOlder[filter] + 32 ) >> 6 );

        sample = sample > 32767 ? 32767 : sample < -32768 ? -32768 : sample;
        history[1] = history[0];
        samples[i] = history[0] = sample;
    }
}

static void UnpackSector( const unsigned char *data, int coding )
{
    int step = coding & CODING_HALF_RATE ? 3 : 6, sides = coding & CODING_STEREO ? 2 : 1;
    int group, unit, i;

    if ( coding & CODING_8_BITS ) {
        Port_Stub( "XA sound of 8 bits", "silent: the game has none" );
        return;
    }
    for ( group = 0; group < GROUPS; group++, data += GROUP_BYTES ) {
        for ( unit = 0; unit < UNITS; unit += sides ) {
            short samples[2][UNIT_SAMPLES];

            UnpackUnit( data, unit, last[0], samples[0] );
            if ( sides == 2 ) {
                UnpackUnit( data, unit + 1, last[1], samples[1] );
            }
            for ( i = 0; i < UNIT_SAMPLES; i++ ) {
                AddSample( samples[0][i], samples[sides - 1][i], step );
            }
        }
    }
}

// What a piece is called: "disc-M00-1" is channel 1 of the file M00.IXA. first: the first sector of that.
static int NameOf( int sector, int channel, char *to, int size, int *first )
{
    const char  *path = Disc_FileAt( sector, first ), *name;
    int         i;

    if ( !path ) {
        return 0;
    }
    name = strrchr( path, '\\' ) ? strrchr( path, '\\' ) + 1 : path;
    snprintf( to, size, "disc-%.*s-%d", (int)strcspn( name, "." ), name, channel );
    for ( i = 5; to[i]; i++ ) {
        to[i] = ( to[i] >= '0' && to[i] <= '9' ) || ( to[i] >= 'A' && to[i] <= 'Z' ) || to[i] == '-' ? to[i] : '_';
    }
    return 1;
}

int Stream_NameOf( int sector, int channel, char *to, int size )
{
    int first;

    return NameOf( sector, channel, to, size, &first );
}

// A piece begins, or it is known now which one.
static void BeginPiece( int file, int channel )
{
    char    name[80];
    int     first = 0, played;

    pieceFile = file;
    pieceChannel = channel;
    isReplaced = 0;
    if ( Music_HasAny() && NameOf( position - 1, channel, name, sizeof( name ), &first ) ) {
        played = ( position - 1 - first ) * sectorSamples;
        Music_SetGain( MUSIC_DISC, 1, 1, 0 );   // the game's volume comes behind this
        if ( isTakenUp ) {
            isReplaced = Music_GoOn( MUSIC_DISC, name, played );
        } else {
            isReplaced = Music_Start( MUSIC_DISC, name, played < NEARLY_NONE * sectorSamples ? 0 : played );
        }
    }
    isTakenUp = 0;
}

static void PassSector( void )
{
    unsigned char       raw[RAW_SECTOR_BYTES];
    const unsigned char *head = &raw[SUBHEADER];

    if ( position % ( AHEAD / 2 ) == 0 ) {
        Disc_ReadAhead( position + AHEAD / 2, AHEAD );
    }
    if ( Disc_ReadRaw( position++, raw ) && head[2] & KIND_SOUND
         && ( !wantFilter || ( head[0] == wantFile && head[1] == wantChannel ) ) ) {
        if ( pieceFile < 0 || ( wantFilter && ( head[0] != pieceFile || head[1] != pieceChannel ) ) ) {
            BeginPiece( head[0], head[1] );
        }
        UnpackSector( &raw[SOUND_DATA], head[3] );
    }
}

/* ===== Playing ===== */

void Stream_SetFilter( int on, int file, int channel )
{
    Sound_Lock();
    wantFilter = on;
    wantFile = file;
    wantChannel = channel;
    Sound_Unlock();
}

void Stream_Start( int sector, int sectorsPerSecond )
{
    Disc_ReadAhead( sector, AHEAD );
    Sound_Lock();
    playing = 1;
    position = sector;
    sectorSamples = SOUND_RATE / sectorsPerSecond;
    untilSector = 0;
    pieceFile = -1;
    isTakenUp = 0;
    waitingCount = 0;
    phase = 0;
    memset( past, 0, sizeof( past ) );
    memset( last, 0, sizeof( last ) );
    Sound_Unlock();
}

void Stream_Stop( void )
{
    Sound_Lock();
    playing = 0;
    waitingCount = 0;
    Music_Stop( MUSIC_DISC );
    Sound_Unlock();
}

void Stream_Hold( int on )
{
    Sound_Lock();
    held = on;
    Music_Hold( MUSIC_DISC, on );
    Sound_Unlock();
}

int Stream_Sector( void )
{
    int at;

    Sound_Lock();
    at = playing ? position : -1;
    Sound_Unlock();
    return at;
}

// Another game is taken up. Called locked.
void Stream_TakenUp( void )
{
    pieceFile = -1;
    isReplaced = 0;
    isTakenUp = 1;
}

// The file's samples in the place of the disc's.
static void Replace( short *out, int count )
{
    int sum[256], n, i;

    for ( ; count > 0; count -= n, out += n * 2 ) {
        n = count < 128 ? count : 128;
        memset( sum, 0, n * 2 * sizeof( sum[0] ) );
        Music_Render( MUSIC_DISC, sum, n );
        for ( i = 0; i < n * 2; i++ ) {
            out[i] = sum[i] > 32767 ? 32767 : sum[i] < -32768 ? -32768 : sum[i];
        }
    }
    if ( Music_HasFailed( MUSIC_DISC ) ) {
        Music_Stop( MUSIC_DISC );
        isReplaced = 0;
    }
}

void Stream_Render( short *out, int count )
{
    short       *start = out;
    int         all = count;
    static int  end[2];                     // the last sample, 256 times as fine
    STATE_PART( 1, end );

    for ( ; count > 0; count--, out += 2 ) {
        if ( playing && !held && untilSector-- == 0 ) {
            PassSector();
            untilSector = sectorSamples - 1;
        }
        if ( waitingCount && !held ) {
            memcpy( out, waiting[waitingFirst], 2 * sizeof( *out ) );
            waitingFirst = ( waitingFirst + 1 ) % WAITING;
            waitingCount--;
            end[0] = out[0] * 256;
            end[1] = out[1] * 256;
        } else {
            // cut off in the middle of a wave it would click: the last sample dies away
            end[0] -= end[0] / 64;
            end[1] -= end[1] / 64;
            out[0] = end[0] / 256;
            out[1] = end[1] / 256;
        }
    }
    if ( isReplaced ) {
        Replace( start, all );
    }
}

/* ===== Save states (state.h) ===== */

STATE_PART( 1, playing, position, wantFilter, wantFile, wantChannel, sectorSamples, untilSector, past, phase, waiting, waitingFirst, waitingCount, last );
STATE_OUT( "a table, made at the start", weights );
STATE_OUT( "which piece it is; found again with the next sector (Stream_TakenUp)", pieceFile, pieceChannel, isReplaced, isTakenUp );
STATE_OUT( "of the port's own screens: a state can be made while one is open", held );
