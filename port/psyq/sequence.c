// sequence.c -- libsnd's sequencer: plays the game's SEQ data
//
// A tick is a 60th of a second (60000 / 1001 a second really) of the sound's own clock, whatever the game does. The
// arithmetic of the tempo, the order of events within a tick and the few odd rules are the library's, compared with it
// call by call (port/tests/sound.py): a note that is a tick late in the original is so here.
//
// The game's sequences use notes, programs, volume, pan, the hold pedal, pitch bend, tempo and loops. The library also
// has controllers that change a bank's tones (NRPN data entry); nothing uses them, and they say so when something does.
#include <sys/types.h>
#include <libsnd.h>
#include "port.h"
#include "voices.h"
#include "tune.h"
#include "state.h"

#define MAX_SEQUENCES       32
#define TICKS_PER_SECOND    60
#define MOST_EVENTS         4096            // in a tick; more is no music but memory that holds something else by now
#define MICROSECONDS        60000000        // in a minute

// kinds of events: the high half of the status byte; the low half is the channel
#define EVENT_NOTE          0x90
#define EVENT_CONTROL       0xB0
#define EVENT_PROGRAM       0xC0
#define EVENT_BEND          0xE0
#define EVENT_META          0xF0
#define META_END            0x2F

#define CONTROL_BANK        0
#define CONTROL_DATA        6
#define CONTROL_VOLUME      7
#define CONTROL_PAN         10
#define CONTROL_EXPRESSION  11              // the library treats it as the pedal
#define CONTROL_PEDAL       64
#define CONTROL_ECHO        91
#define CONTROL_LOOP_COUNT  98
#define CONTROL_MARK        99
#define CONTROL_RPN_LOW     100
#define CONTROL_RPN_HIGH    101
#define CONTROL_RESET       121

#define MARK_LOOP_START     20
#define MARK_LOOP_END       30
#define LOOP_FOR_EVER       127

typedef struct {
    int             open, playing, paused, stopping;
    int             bank;
    const u_char    *start, *at;                // the first event and the next
    const u_char    *loop;
    int             loopIsOpen, loopIsSet;      // a loop start waits for its count; it has one
    int             loopCount;
    int             mark;                       // the last CONTROL_MARK
    int             status;                     // of the last event, for events that leave it out
    int             resolution;                 // units a beat
    int             tempo, firstTempo;          // beats a minute
    // Fast music: step units (times 10) pass each tick. Slow music, less than one a tick: tickMode counts step ticks a unit.
    int             step, firstStep, tickMode;
    int             wait, firstWait;            // units until the next event
    int             times, played;              // how often to play it, 0: for ever
    int             program[CHANNELS], pan[CHANNELS];
    mix_t           mix;
} sequence_t;

static sequence_t   sequences[MAX_SEQUENCES];
static int          count;                      // SsSetTableSize

static int NumberOf( const sequence_t *s )
{
    return s - sequences;
}

const mix_t *Sequence_Mix( int sequence )
{
    return &sequences[sequence].mix;
}

/* ===== Reading ===== */

// The data lies in the game's memory; the game may load something else over it while it plays.
static int Byte( sequence_t *s )
{
    if ( !Mem_IsRam( s->at, 1 ) ) {
        s->playing = 0;
        return 0;
    }
    return *s->at++;
}

// The time until the next event. A first byte of 0 is all there is to a zero.
static int ReadWait( sequence_t *s )
{
    int byte = Byte( s ), value = byte & 0x7F;

    while ( byte & 0x80 ) {
        byte = Byte( s );
        value = value << 7 | ( byte & 0x7F );
    }
    return value * 10;
}

static void SetStep( sequence_t *s, int tempo )
{
    unsigned units = s->resolution * tempo * 10, ticks = TICKS_PER_SECOND * 60;

    if ( units == 0 ) {
        s->playing = 0;                         // the library divides by it
        return;
    }
    if ( units < ticks ) {
        s->tickMode = s->step = (short)( ticks * 100 / units );
    } else {
        s->tickMode = -1;
        s->step = (short)( units / ticks + ( units % ticks > ticks / 2 ) );
    }
}

/* ===== Events ===== */

static void ResetChannels( sequence_t *s )
{
    int i;

    s->mix.channel = 0;
    for ( i = 0; i < CHANNELS; i++ ) {
        s->program[i] = i;
        s->pan[i] = PAN_MIDDLE;
        s->mix.channelVolume[i] = VOLUME_MOST;
    }
}

static void OnNote( sequence_t *s, int note, int velocity )
{
    int channel = s->mix.channel;

    if ( s->mix.left == 0 ) {
        return;
    }
    if ( velocity ) {
        Voice_KeyOnNote( NumberOf( s ), s->bank, s->program[channel], note, velocity, s->pan[channel] );
    } else {
        Voice_KeyOffNote( NumberOf( s ), s->bank, s->program[channel], note );
    }
}

static void OnMark( sequence_t *s, int mark )
{
    if ( mark == MARK_LOOP_START ) {
        s->loopIsOpen = 1;
        s->wait = ReadWait( s );
        s->loop = s->at;
    } else if ( mark == MARK_LOOP_END ) {
        s->wait = ReadWait( s );
        if ( s->loopCount >= LOOP_FOR_EVER ) {
            s->wait = 0;                        // at once
            s->at = s->loop;
        } else if ( s->loopCount && --s->loopCount ) {
            s->at = s->loop;
        } else {
            s->loopIsSet = 0;
        }
    } else {
        s->wait = ReadWait( s );
    }
    s->mark = mark;
}

static void OnControl( sequence_t *s, int control )
{
    int channel = s->mix.channel, value = Byte( s );

    switch ( control ) {
    case CONTROL_BANK:
        s->bank = value;
        break;
    case CONTROL_DATA:
    case CONTROL_LOOP_COUNT:
        if ( s->loopIsOpen && !s->loopIsSet ) {
            s->loopCount = value;
            s->loopIsOpen = 0;
            s->loopIsSet = 1;
        } else if ( control == CONTROL_DATA || ( s->mark != MARK_LOOP_START && s->mark != MARK_LOOP_END ) ) {
            Port_Stub( "SEQ controller 6 or 98", "changing a tone from a sequence is not written" );
        }
        break;
    case CONTROL_VOLUME:
        Voice_SetProgramVolume( NumberOf( s ), s->bank, s->program[channel], value, s->pan[channel] );
        s->mix.channelVolume[channel] = value;
        break;
    case CONTROL_PAN:
        Voice_SetProgramVolume( NumberOf( s ), s->bank, s->program[channel], s->mix.channelVolume[channel], value );
        s->pan[channel] = value;
        break;
    case CONTROL_EXPRESSION:
    case CONTROL_PEDAL:
        Voice_SetHold( value >= 64 );
        break;
    case CONTROL_ECHO:
        Voice_SetEchoDepth( value, value );
        break;
    case CONTROL_MARK:
        OnMark( s, value );
        return;                                 // it has read the time itself
    case CONTROL_RPN_LOW:
    case CONTROL_RPN_HIGH:
        break;
    case CONTROL_RESET:
        Port_Stub( "SEQ controller 121", "the echo stays on" );
        Voice_SetHold( 0 );
        s->program[channel] = channel;
        s->pan[channel] = PAN_MIDDLE;
        s->mix.channelVolume[channel] = VOLUME_MOST;
        break;
    }
    s->wait = ReadWait( s );
}

static void OnEnd( sequence_t *s )
{
    s->played++;
    if ( s->times == 0 || s->played < s->times ) {
        s->loopIsOpen = 0;
        s->wait = 0;
        s->at = s->start;
        if ( s->times ) {
            s->loop = s->start;
        }
        return;
    }
    s->playing = s->paused = 0;
    s->stopping = 1;
    s->loop = s->start;
    Voice_KeyOffSequence( NumberOf( s ) );
    s->wait = s->step;
}

static void OnEvent( sequence_t *s )
{
    int first = Byte( s ), second, tempo;

    if ( first & 0x80 ) {
        s->status = first & 0xF0;
        s->mix.channel = first & 0xF;
        first = Byte( s );
    }
    switch ( s->status ) {
    case EVENT_NOTE:
        second = Byte( s );
        s->wait = ReadWait( s );
        OnNote( s, first, second );
        break;
    case EVENT_CONTROL:
        OnControl( s, first );
        break;
    case EVENT_PROGRAM:
        s->program[s->mix.channel] = first;
        s->wait = ReadWait( s );
        break;
    case EVENT_BEND:                            // its first byte, the fine one, is not used
        Voice_Bend( NumberOf( s ), s->bank, s->program[s->mix.channel], Byte( s ) );
        s->wait = ReadWait( s );
        break;
    case EVENT_META:
        if ( first == META_END ) {
            OnEnd( s );
            break;
        }
        tempo = Byte( s ) << 16;
        tempo |= Byte( s ) << 8;
        tempo |= Byte( s );
        s->tempo = tempo ? MICROSECONDS / tempo : 0;
        SetStep( s, s->tempo );
        s->wait = ReadWait( s );
        break;
    }
}

/* ===== A file of a mod instead (port/sys/music.c) ===== */

// The tune plays on as ever, and its voices are not heard. The file begins and ends with it, and is as loud as it is.
static int  isLeft[MAX_SEQUENCES];
static int  heard = -1;                         // the one whose file plays: the last that began

STATE_OUT( "which tunes have a file: Sequence_TakenUp finds it again", isLeft, heard );

int Sequence_IsLeft( int sequence )
{
    return sequence >= 0 && sequence < MAX_SEQUENCES && isLeft[sequence];
}

// The square, as for the voices: the ear hears it so.
static void SetGain( const sequence_t *s )
{
    float left = (float)s->mix.left / VOLUME_MOST, right = (float)s->mix.right / VOLUME_MOST;

    Music_SetGain( MUSIC_TUNE, left * left, right * right, Voice_IsMono() );
}

static const u_char *Header( const sequence_t *s )
{
    int i;

    for ( i = 16; i < 20; i++ ) {                   // the first wait has one to four bytes
        const u_char *at = s->start - i;

        if ( Mem_IsRam( at, i ) && ( ( at[0] == 'p' && at[1] == 'Q' ) || ( at[0] == 'S' && at[1] == 'E' ) ) && at[7] == 1 ) {
            return at;
        }
    }
    return 0;
}

static void BeginFile( sequence_t *s, int isTakenUp )
{
    const u_char    *header;
    tune_t          tune;
    long            played;

    isLeft[NumberOf( s )] = 0;
    header = Music_HasAny() ? Header( s ) : 0;
    if ( !header ) {
        return;
    }
    played = Tune_Read( header, isTakenUp ? s->at : 0, &tune );
    SetGain( s );
    if ( tune.notes && ( isTakenUp ? Music_GoOn( MUSIC_TUNE, tune.name, played ) : Music_Start( MUSIC_TUNE, tune.name, 0 ) ) ) {
        isLeft[NumberOf( s )] = 1;
        heard = NumberOf( s );
    }
}

static void EndFile( void )
{
    Music_Stop( MUSIC_TUNE );
    heard = -1;
}

static void FollowTune( void )
{
    const sequence_t *s = &sequences[heard];

    if ( !s->open || !s->playing ) {
        EndFile();
    } else if ( Music_HasFailed( MUSIC_TUNE ) ) {
        isLeft[heard] = 0;                          // from its next notes on it is heard again
        EndFile();
    } else {
        SetGain( s );
    }
}

// Other files play for the pieces now. What is still right goes on. Called locked.
void Sequence_FilesChanged( void )
{
    const u_char    *header;
    tune_t          tune;
    int             i;

    for ( i = 0; i < count; i++ ) {
        sequence_t *s = &sequences[i];

        if ( !s->open || !s->playing || ( heard >= 0 && heard != i ) ) {
            continue;
        }
        if ( heard == i ) {
            header = Header( s );
            if ( header ) {
                Tune_Read( header, 0, &tune );
                if ( Music_Plays( MUSIC_TUNE, tune.name ) ) {
                    return;
                }
            }
            EndFile();
        }
        BeginFile( s, 0 );                          // from its beginning, wherever the tune is
    }
}

void Sequence_TakenUp( void )
{
    int i;

    heard = -1;
    for ( i = 0; i < MAX_SEQUENCES; i++ ) {
        isLeft[i] = 0;
        if ( i < count && sequences[i].open && sequences[i].playing ) {
            BeginFile( &sequences[i], 1 );
        }
    }
}

/* ===== Ticks ===== */

static void Step( sequence_t *s )
{
    int passed = s->wait, events = 0;

    if ( s->wait > s->step ) {
        if ( s->tickMode > 0 ) {
            s->tickMode--;
        } else if ( s->tickMode == 0 ) {
            s->tickMode = s->step;
            s->wait--;
        } else {
            s->wait -= s->step;
        }
        return;
    }
    do {
        OnEvent( s );
        if ( ++events > MOST_EVENTS ) {
            Log_Print( LOG_SND, "sequence %d is no music any more, stopped", NumberOf( s ) );
            s->playing = 0;
        }
        passed += s->wait;
    } while ( s->playing && ( s->wait == 0 || passed < s->step ) );
    s->wait = passed - s->step;
}

static void Stop( sequence_t *s )
{
    s->playing = s->paused = 0;
    s->stopping = 1;
    Voice_KeyOffSequence( NumberOf( s ) );
    ResetChannels( s );
    s->loopIsOpen = s->loopIsSet = s->loopCount = 0;
    s->mark = s->status = 0;
    s->played = 0;
    s->wait = s->firstWait;
    s->tempo = s->firstTempo;
    s->step = s->firstStep;
    s->at = s->loop = s->start;
}

void Sequence_StepAll( void )
{
    int i;

    for ( i = 0; i < count; i++ ) {
        sequence_t *s = &sequences[i];

        if ( s->open && s->playing ) {
            Step( s );
        }
        if ( s->open && s->stopping ) {
            Stop( s );
            s->stopping = 0;
        }
    }
    if ( heard >= 0 ) {
        FollowTune();
    }
}

/* ===== The library's functions ===== */

// An access number of the library; the game also asks for the volume of tune -1.
static sequence_t *Find( int seq )
{
    return seq >= 0 && seq < count ? &sequences[seq] : 0;
}

void Sequence_Reset( void )
{
    int i;

    for ( i = 0; i < MAX_SEQUENCES; i++ ) {
        sequences[i].open = sequences[i].playing = sequences[i].paused = sequences[i].stopping = 0;
        sequences[i].mix.left = sequences[i].mix.right = VOLUME_MOST;
    }
    if ( heard >= 0 ) {
        EndFile();
    }
}

void SsSetTableSize( char *table, short sequenceCount, short trackCount )
{
    Log_Print( LOG_SND, "SsSetTableSize( %p, %d, %d )", table, sequenceCount, trackCount );
    Sound_Lock();
    count = sequenceCount < MAX_SEQUENCES ? sequenceCount : MAX_SEQUENCES;
    Sequence_Reset();
    Sound_Unlock();
}

static void SetVolume( sequence_t *s, int left, int right )
{
    // 0 becomes 1: full silence is left to the note's own volume
    s->mix.left = left == 0 ? 1 : left > VOLUME_MOST ? VOLUME_MOST : left;
    s->mix.right = right == 0 ? 1 : right > VOLUME_MOST ? VOLUME_MOST : right;
}

short SsSeqOpen( unsigned long *data, short bank )
{
    const u_char    *header = (const u_char *)data;
    sequence_t      *s;
    int             i, tempo;

    Sound_Lock();
    for ( i = 0; i < count && sequences[i].open; i++ ) {
    }
    s = &sequences[i];
    if ( i == count || !Mem_IsRam( data, 16 ) || ( header[0] != 'S' && header[0] != 'p' ) || header[7] != 1 ) {
        Sound_Unlock();
        Log_Always( "SsSeqOpen( %p, %d ): %s", data, bank, i == count ? "no sequence free" : "no sequence" );
        return -1;
    }
    s->open = 1;
    s->playing = s->paused = s->stopping = 0;
    s->bank = bank;
    ResetChannels( s );
    s->loopIsOpen = s->loopIsSet = s->loopCount = 0;
    s->mark = s->status = 0;
    s->played = 0;
    s->resolution = header[8] << 8 | header[9];
    tempo = header[10] << 16 | header[11] << 8 | header[12];
    s->firstTempo = tempo ? MICROSECONDS / tempo + ( MICROSECONDS % tempo > tempo >> 1 ) : 0;
    s->tempo = s->firstTempo;
    s->at = header + 15;                            // after the time signature
    s->firstWait = s->wait = ReadWait( s );
    s->start = s->loop = s->at;
    SetStep( s, s->tempo );
    s->firstStep = s->step;
    Sound_Unlock();
    Log_Print( LOG_SND, "SsSeqOpen( %p, %d ) = %d: %d units a beat, %d beats a minute, %d a tick%s", data, bank, i,
               s->resolution, s->firstTempo, s->step, s->tickMode < 0 ? "" : " (slow)" );
    return i;
}

void SsSeqPlay( short seq, char mode, short times )
{
    sequence_t *s = Find( seq );

    Log_Print( LOG_SND, "SsSeqPlay( %d, %d, %d )", seq, mode, times );
    if ( !s ) {
        return;
    }
    Sound_Lock();
    s->stopping = 0;
    s->times = times;
    if ( mode == SSPLAY_PLAY ) {
        s->playing = 1;
        s->played = 0;
        SetVolume( s, s->mix.left, s->mix.right );
        BeginFile( s, 0 );
    } else {
        s->paused = 1;
    }
    Sound_Unlock();
}

void SsSeqStop( short seq )
{
    sequence_t *s = Find( seq );

    Log_Print( LOG_SND, "SsSeqStop( %d )", seq );
    if ( s ) {
        Sound_Lock();
        Stop( s );
        Sound_Unlock();
    }
}

void SsSeqSetVol( short seq, short left, short right )
{
    sequence_t *s = Find( seq );

    Log_Print( LOG_SND, "SsSeqSetVol( %d, %d, %d )", seq, left, right );
    if ( s ) {
        Sound_Lock();
        SetVolume( s, (u_short)left, (u_short)right );
        Voice_SetSequenceVolume( seq );
        Sound_Unlock();
    }
}

void SsSeqClose( short seq )
{
    sequence_t *s = Find( seq );

    Log_Print( LOG_SND, "SsSeqClose( %d )", seq );
    if ( s ) {
        Sound_Lock();
        SetVolume( s, 0, 0 );
        Voice_SetSequenceVolume( seq );
        Voice_KeyOffSequence( seq );
        s->open = s->playing = s->paused = s->stopping = 0;
        s->mix.left = s->mix.right = VOLUME_MOST;
        Sound_Unlock();
    }
}

/* ===== Save states (state.h) ===== */

STATE_CONSOLE( 1, sequences );
STATE_PART( 1, count );
