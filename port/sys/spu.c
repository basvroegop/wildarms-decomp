// spu.c -- the console's sound chip: 24 voices that play packed samples, an envelope for each, and the echo
//
// Written to like the chip: by register (Spu_Set), with samples in 512 KB of memory of its own (Spu_Write). Spu_Render
// makes the sound, 44100 samples a second for left and right. Everything is a whole number and cut off where the chip
// cuts it off, so the same registers give the same sound every time.
//
// Left out, because the game does not use it: noise, one voice bending another, main volumes that slide by themselves,
// and the interrupt at an address. Nothing here locks: sound.c does.
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "port.h"
#include "../include/state.h"

#define RAM_HALVES          ( SPU_RAM_BYTES / 2 )
#define ADDRESS_UNIT        8               // sample and echo addresses in registers count 8 bytes
#define BLOCK_HALVES        8               // a packed block: 16 bytes...
#define BLOCK_SAMPLES       28              // ...of this many samples
#define PITCH_ONE           0x1000          // a sample a sample: 44100 a second
#define PITCH_MOST          0x4000
#define LEVEL_MOST          0x7FFF

// the flags in a block's second byte
#define BLOCK_END           1               // the last one: go on at the repeat address...
#define BLOCK_REPEATS       2               // ...or without this one, stop
#define BLOCK_LOOP_START    4               // the repeat address is here

typedef enum { PHASE_OFF, PHASE_ATTACK, PHASE_DECAY, PHASE_SUSTAIN, PHASE_RELEASE } phase_t;

typedef struct {
    int         level;
    int         wait;                       // its counter; the level changes when bit 15 comes up
} slide_t;

typedef struct {
    int         at, repeat;                 // the block being played and where a loop goes back to, in halfwords
    int         flags;                      // of the block being played
    int         place;                      // in the block, 1/4096 samples
    // the block's samples; before them the last three of the one before, for the interpolation
    short       samples[3 + BLOCK_SAMPLES];
    phase_t     phase;
    slide_t     envelope;                   // 0..LEVEL_MOST
} voice_t;

static short            *ram;
static unsigned short   regs[SPU_REGS];
static voice_t          voices[SPU_VOICES];
static slide_t          volumes[SPU_VOICES][2];     // as they are now; they stay when a voice begins again
static unsigned         left;                       // a bit for each voice that plays on without being heard (Spu_Leave)

static int Clamp( int value )
{
    return value > 32767 ? 32767 : value < -32768 ? -32768 : value;
}

static int Reg( int reg )
{
    return regs[reg / 2];
}

static int Signed( int reg )
{
    return (short)regs[reg / 2];
}

// Voice and main volumes: bit 15 clear, then 15 bits with sign at half the scale. A voice's with bit 15 set is a sweep:
// from where it is the volume slides up or down by itself.
#define VOLUME_SWEEP        0x8000

static int Volume( int reg )
{
    return (short)( Reg( reg ) << 1 );
}

/* ===== Interpolation ===== */

// A sample between two others is a sum of the four around it. The chip has a table for how much each weighs, by
// distance; this formula is within 5 of it at a full scale of 22963 (compared at 22 places that hardware documents name).
#define STEPS               256             // places between two samples

static short weights[STEPS][4];

static double Weight( double distance )
{
    double reach = 1 - distance / 2.0612 * ( distance / 2.0612 );

    return 22963 * exp( -distance * distance / ( 2 * 0.8747 * 0.8747 ) ) * pow( reach, 3.365 );
}

static void MakeWeights( void )
{
    int i, k;

    for ( i = 0; i < STEPS; i++ ) {
        for ( k = 0; k < 4; k++ ) {
            weights[i][k] = lrint( Weight( fabs( ( i + 0.5 ) / STEPS + 1 - k ) ) );
        }
    }
}

/* ===== Samples ===== */

static void Unpack( voice_t *v )
{
    static const int    fromLast[16] = { 0, 60, 115, 98, 122 }, fromOlder[16] = { 0, 0, -52, -55, -60 };
    const short         *block = &ram[v->at];
    int                 filter = block[0] >> 4 & 0xF, shift = block[0] & 0xF;
    int                 last = v->samples[2 + BLOCK_SAMPLES], older = v->samples[1 + BLOCK_SAMPLES], i;

    v->flags = block[0] >> 8 & 0xFF;
    if ( v->flags & BLOCK_LOOP_START ) {
        v->repeat = v->at;
    }
    memmove( v->samples, &v->samples[BLOCK_SAMPLES], 3 * sizeof( v->samples[0] ) );
    if ( shift > 12 ) {
        shift = 9;                          // what the chip makes of the three without a meaning
    }
    for ( i = 0; i < BLOCK_SAMPLES; i++ ) {
        int sample = (short)( block[1 + i / 4] >> i % 4 * 4 << 12 ) >> shift;

        sample = Clamp( sample + ( ( last * fromLast[filter] + older * fromOlder[filter] + 32 ) >> 6 ) );
        older = last;
        v->samples[3 + i] = last = sample;
    }
}

// Goes on to the next block; a voice whose sample is over falls silent.
static void NextBlock( voice_t *v )
{
    if ( v->flags & BLOCK_END ) {
        v->at = v->repeat;
        if ( !( v->flags & BLOCK_REPEATS ) ) {
            v->phase = PHASE_OFF;
            v->envelope.level = 0;
        }
    } else {
        v->at = ( v->at + BLOCK_HALVES ) % RAM_HALVES;
    }
    Unpack( v );
}

/* ===== The envelope ===== */

static void KeyOn( int number )
{
    voice_t *v = &voices[number];

    memset( v, 0, sizeof( *v ) );
    v->at = v->repeat = Reg( SPU_VOICE( number ) + SPU_START ) * ( ADDRESS_UNIT / 2 ) & ~( BLOCK_HALVES - 1 );
    v->phase = PHASE_ATTACK;
    Unpack( v );
}

static void KeyOff( int number )
{
    if ( voices[number].phase != PHASE_OFF ) {
        voices[number].phase = PHASE_RELEASE;
        voices[number].envelope.wait = 0;
    }
}

// One sample's worth of rise or fall. shift says how slow it goes, step how much it is; exponential: a rise slows down
// near the top, a fall slows down with the level.
static void Slide( slide_t *s, int down, int exponential, int shift, int step )
{
    int amount = down ? -8 + step : 7 - step;
    int add = 0x8000;

    if ( shift < 11 ) {
        amount <<= 11 - shift;
    } else {
        add >>= shift - 11;
    }
    if ( exponential && !down && s->level > 0x6000 ) {
        if ( shift < 10 ) {
            amount >>= 2;
        } else if ( shift > 10 ) {
            add >>= 2;
        } else {
            amount >>= 1;
            add >>= 1;
        }
    } else if ( exponential && down ) {
        amount = amount * s->level >> 15;
    }
    if ( add == 0 && !( shift == 31 && step == 3 ) ) {
        add = 1;                            // only the very slowest never moves
    }
    s->wait += add;
    if ( s->wait & 0x8000 ) {
        s->wait = 0;
        s->level += amount;
        s->level = down && s->level < 0 ? 0 : s->level > LEVEL_MOST ? LEVEL_MOST : s->level;
    }
}

// A sweep of a voice's volume. The game has them by accident: a few tones of its banks have a pan above 127, from which
// the library works out a negative volume (port/psyq/libsnd.c).
static void Sweep( slide_t *s, int how )
{
    int sign = how >> 12 & 1 ? -1 : 1;

    s->level *= sign;                       // a negative phase: the rise goes to the other side of 0
    Slide( s, how >> 13 & 1, how >> 14 & 1, how >> 2 & 0x1F, how & 3 );
    s->level *= sign;
}

static void StepEnvelope( voice_t *v, int adsr1, int adsr2 )
{
    switch ( v->phase ) {
    case PHASE_ATTACK:
        Slide( &v->envelope, 0, adsr1 >> 15, adsr1 >> 10 & 0x1F, adsr1 >> 8 & 3 );
        if ( v->envelope.level == LEVEL_MOST ) {
            v->phase = PHASE_DECAY;
            v->envelope.wait = 0;
        }
        break;
    case PHASE_DECAY:
        Slide( &v->envelope, 1, 1, adsr1 >> 4 & 0xF, 0 );
        if ( v->envelope.level <= ( ( adsr1 & 0xF ) + 1 ) * 0x800 ) {
            v->phase = PHASE_SUSTAIN;
            v->envelope.wait = 0;
        }
        break;
    case PHASE_SUSTAIN:
        Slide( &v->envelope, adsr2 >> 14 & 1, adsr2 >> 15, adsr2 >> 8 & 0x1F, adsr2 >> 6 & 3 );
        break;
    case PHASE_RELEASE:
        Slide( &v->envelope, 1, adsr2 >> 5 & 1, adsr2 & 0x1F, 0 );
        if ( v->envelope.level == 0 ) {
            v->phase = PHASE_OFF;
        }
        break;
    case PHASE_OFF:
        break;
    }
}

/* ===== Echo ===== */

// its registers; where two sides have their own, the left one: the right one is next to it
#define ECHO_DISTANCE       0x1C0           // of the two smears
#define ECHO_DULL           0x1C4
#define ECHO_COMB_VOLUME    0x1C6           // of the four combs
#define ECHO_WALL           0x1CE
#define ECHO_SMEAR_VOLUME   0x1D0           // of the two smears
#define ECHO_SAME           0x1D4           // off the wall on the same side: where it goes...
#define ECHO_COMB1          0x1D8
#define ECHO_COMB2          0x1DC
#define ECHO_SAME_FROM      0x1E0           // ...and what it comes from
#define ECHO_CROSS          0x1E4           // off the wall on the other side
#define ECHO_COMB3          0x1E8
#define ECHO_COMB4          0x1EC
#define ECHO_CROSS_FROM     0x1F0
#define ECHO_SMEAR1         0x1F4
#define ECHO_SMEAR2         0x1F8
#define ECHO_IN             0x1FC

// The echo works at half the rate. A filter takes what is too high for that away before it, and fills the samples in
// between after it. The chip's filter is this curve to within 2 of 32768.
#define TAPS                39
#define MIDDLE              ( TAPS / 2 )

static int  taps[TAPS];
static int  wetIn[2][TAPS], wetOut[2][TAPS];    // the last samples, a ring for each side
static int  ringAt, echoTurn;
static int  echoAt;                             // where in its memory the echo is, in halfwords from its start

static void MakeTaps( void )
{
    int i;

    for ( i = 0; i < TAPS; i++ ) {
        int n = i - MIDDLE;

        taps[i] = n == 0 ? 0x4000 : n % 2 == 0 ? 0
                : lrint( 32768 * sin( M_PI * n / 2 ) / ( M_PI * n ) * exp( -0.018 * n * n ) );
    }
}

static int Filtered( const int *ring )
{
    int i, sum = ring[( ringAt + MIDDLE ) % TAPS] * taps[MIDDLE];

    for ( i = MIDDLE % 2 ? 0 : 1; i < TAPS; i += 2 ) {
        sum += ring[( ringAt + i ) % TAPS] * taps[i];
    }
    return sum >> 15;
}

// A place in the echo's memory, which runs from its start to the end of the chip's memory and round again.
static short *Echo( int offset )
{
    int start = Reg( SPU_ECHO_START ) * ( ADDRESS_UNIT / 2 );

    return &ram[start + ( echoAt + offset ) % ( RAM_HALVES - start )];
}

static int EchoRead( int reg, int before )
{
    int size = RAM_HALVES - Reg( SPU_ECHO_START ) * ( ADDRESS_UNIT / 2 );

    return *Echo( Reg( reg ) * ( ADDRESS_UNIT / 2 ) + size - before );
}

static void EchoWrite( int reg, int value )
{
    if ( Reg( SPU_CONTROL ) & SPU_ECHO_ON ) {
        *Echo( Reg( reg ) * ( ADDRESS_UNIT / 2 ) ) = Clamp( value );
    }
}

static int Times( int a, int volume )
{
    return a * volume >> 15;
}

// Sound that bounces off a wall: what comes in plus what came from the far side, dulled.
static void Wall( int in, int to, int from )
{
    int last = EchoRead( to, 1 );
    int back = Times( EchoRead( from, 0 ), Signed( ECHO_WALL ) );

    EchoWrite( to, Times( Clamp( in + back - last ), Signed( ECHO_DULL ) ) + last );
}

// Smears the echo out in time without changing its colour.
static int Smear( int in, int to, int distance, int volume )
{
    int before = *Echo( ( Reg( to ) - Reg( distance ) ) * ( ADDRESS_UNIT / 2 ) + 2 * RAM_HALVES
                        - 2 * Reg( SPU_ECHO_START ) * ( ADDRESS_UNIT / 2 ) );

    in = Clamp( in - Times( before, Signed( volume ) ) );
    EchoWrite( to, in );
    return Clamp( Times( in, Signed( volume ) ) + before );
}

// One step of the echo for one side; side is 0 for left, 2 for right: its registers are next to the left ones.
static int EchoStep( int in, int side )
{
    int out;

    in = Times( in, Signed( ECHO_IN + side ) );
    Wall( in, ECHO_SAME + side, ECHO_SAME_FROM + side );
    Wall( in, ECHO_CROSS + side, ECHO_CROSS_FROM + ( side ^ 2 ) );
    out = Times( EchoRead( ECHO_COMB1 + side, 0 ), Signed( ECHO_COMB_VOLUME ) )
        + Times( EchoRead( ECHO_COMB2 + side, 0 ), Signed( ECHO_COMB_VOLUME + 2 ) )
        + Times( EchoRead( ECHO_COMB3 + side, 0 ), Signed( ECHO_COMB_VOLUME + 4 ) )
        + Times( EchoRead( ECHO_COMB4 + side, 0 ), Signed( ECHO_COMB_VOLUME + 6 ) );
    out = Smear( Clamp( out ), ECHO_SMEAR1 + side, ECHO_DISTANCE, ECHO_SMEAR_VOLUME );
    return Smear( out, ECHO_SMEAR2 + side, ECHO_DISTANCE + 2, ECHO_SMEAR_VOLUME + 2 );
}

// The echo of one sample, both sides, in place.
static void RenderEcho( int wet[2] )
{
    int side;

    for ( side = 0; side < 2; side++ ) {
        wetIn[side][ringAt] = Clamp( wet[side] );
        wetOut[side][ringAt] = 0;
    }
    ringAt = ( ringAt + 1 ) % TAPS;         // now at the oldest
    echoTurn ^= 1;
    if ( echoTurn ) {
        int newest = ( ringAt + TAPS - 1 ) % TAPS;

        for ( side = 0; side < 2; side++ ) {
            wetOut[side][newest] = EchoStep( Filtered( wetIn[side] ), side * 2 ) * 2;
        }
        echoAt = ( echoAt + 1 ) % ( RAM_HALVES - Reg( SPU_ECHO_START ) * ( ADDRESS_UNIT / 2 ) );
    }
    for ( side = 0; side < 2; side++ ) {
        wet[side] = Times( Clamp( Filtered( wetOut[side] ) ), Signed( SPU_ECHO_LEFT + side * 2 ) );
    }
}

/* ===== The registers ===== */

void Spu_Init( void )
{
    ram = calloc( RAM_HALVES, sizeof( *ram ) );
    if ( !ram ) {
        Port_Stop( "no memory for the sound" );
    }
    regs[SPU_ECHO_START / 2] = ( SPU_RAM_BYTES - 16 ) / ADDRESS_UNIT;
    MakeWeights();
    MakeTaps();
}

void Spu_Set( int reg, int value )
{
    int i;

    regs[reg / 2] = value;
    for ( i = 0; i < 16; i++ ) {
        int number = reg % 4 * 8 + i;

        if ( !( value >> i & 1 ) || number >= SPU_VOICES ) {
            continue;
        }
        if ( reg == SPU_KEY_ON || reg == SPU_KEY_ON + 2 ) {
            KeyOn( number );
        } else if ( reg == SPU_KEY_OFF || reg == SPU_KEY_OFF + 2 ) {
            KeyOff( number );
        }
    }
    if ( reg == SPU_ECHO_START ) {
        echoAt = 0;
    }
}

int Spu_Get( int reg )
{
    if ( reg < SPU_VOICE( SPU_VOICES ) && reg % SPU_VOICE( 1 ) == SPU_ENVELOPE ) {
        return voices[reg / SPU_VOICE( 1 )].envelope.level;
    }
    return regs[reg / 2];
}

void Spu_Write( int addr, const void *data, int size )
{
    if ( addr < 0 || size < 0 || addr + size > SPU_RAM_BYTES ) {
        Port_Stop( "%d bytes for the sound memory at 0x%X", size, addr );
    }
    if ( data ) {
        memcpy( (char *)ram + addr, data, size );
    } else {
        memset( (char *)ram + addr, 0, size );
    }
}

/* ===== The sound ===== */

void Spu_Leave( unsigned voices )
{
    left = voices;
}

// One sample of a voice, before its volumes; listened: else only its state goes on.
static int RenderVoice( voice_t *v, int number, int listened )
{
    int out = 0, pitch = Reg( SPU_VOICE( number ) + SPU_PITCH );

    if ( listened ) {
        const short *s = &v->samples[v->place / PITCH_ONE];
        const short *w = weights[v->place % PITCH_ONE / ( PITCH_ONE / STEPS )];

        out = ( s[0] * w[0] >> 15 ) + ( s[1] * w[1] >> 15 ) + ( s[2] * w[2] >> 15 ) + ( s[3] * w[3] >> 15 );
        out = out * v->envelope.level >> 15;
    }
    StepEnvelope( v, Reg( SPU_VOICE( number ) + SPU_ADSR1 ), Reg( SPU_VOICE( number ) + SPU_ADSR2 ) );
    v->place += pitch < PITCH_MOST ? pitch : PITCH_MOST;
    if ( v->place >= BLOCK_SAMPLES * PITCH_ONE ) {
        v->place -= BLOCK_SAMPLES * PITCH_ONE;
        NextBlock( v );
    }
    return out;
}

void Spu_Render( short *out, const short *stream, const int *instead, int count )
{
    unsigned    echoes = Reg( SPU_ECHO_VOICES ) | Reg( SPU_ECHO_VOICES + 2 ) << 16;
    int         control = Reg( SPU_CONTROL );
    int         number, side;

    for ( number = 0; number < SPU_VOICES; number++ ) {
        for ( side = 0; side < 2; side++ ) {
            if ( !( Reg( SPU_VOICE( number ) + side * 2 ) & VOLUME_SWEEP ) ) {
                volumes[number][side].level = Volume( SPU_VOICE( number ) + side * 2 );
                volumes[number][side].wait = 0;
            }
        }
    }
    for ( ; count > 0; count--, stream += 2 ) {
        int dry[2] = { 0, 0 }, wet[2] = { 0, 0 };

        for ( number = 0; number < SPU_VOICES; number++ ) {
            if ( voices[number].phase != PHASE_OFF ) {
                int sample = RenderVoice( &voices[number], number, out != NULL && !( left >> number & 1 ) );

                for ( side = 0; side < 2; side++ ) {
                    int part = sample * volumes[number][side].level >> 15;
                    int how = Reg( SPU_VOICE( number ) + side * 2 );

                    if ( how & VOLUME_SWEEP ) {
                        Sweep( &volumes[number][side], how );
                    }
                    dry[side] += part;
                    wet[side] += echoes >> number & 1 ? part : 0;
                }
            }
        }
        if ( !out ) {
            continue;
        }
        for ( side = 0; side < 2; side++ ) {
            int part = Times( stream[side], Signed( SPU_STREAM_LEFT + side * 2 ) );

            dry[side] += ( control & SPU_STREAM_ON ? part : 0 ) + ( instead ? *instead++ : 0 );
            wet[side] += control & SPU_STREAM_ECHO ? part : 0;
        }
        RenderEcho( wet );
        for ( side = 0; side < 2; side++ ) {
            *out++ = Clamp( Times( Clamp( dry[side] + wet[side] ), Volume( SPU_MAIN_LEFT + side * 2 ) ) );
        }
    }
}

/* ===== Save states (state.h) ===== */

STATE_MEMORY( 1, ram, SPU_RAM_BYTES );
STATE_PART( 1, regs, voices, volumes, wetIn, wetOut, ringAt, echoTurn, echoAt );
STATE_OUT( "tables, made at the start", weights, taps );
STATE_OUT( "which tunes have a file of a mod: libsnd.c says it again", left );
