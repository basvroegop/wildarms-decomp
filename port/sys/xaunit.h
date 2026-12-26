// xaunit.h -- how sound is packed in the sectors of a disc (XA-ADPCM), for who plays them (stream.c, otherxa.c)
#ifndef SYS_XAUNIT_H
#define SYS_XAUNIT_H

#include <math.h>

#define SUBHEADER           16              // in a raw sector: file, channel, kind, coding
#define SOUND_DATA          24
#define GROUPS              18              // of 128 bytes in a sector: 16 of headers and 28 words of samples
#define GROUP_BYTES         128
#define UNITS               8               // in a group, each with its own scale and filter
#define UNIT_SAMPLES        28

#define KIND_SOUND          0x04
#define CODING_STEREO       0x01
#define CODING_HALF_RATE    0x04            // 18900 samples a second, not 37800
#define CODING_8_BITS       0x10

// history: the last two samples of that side
static inline void Xa_UnpackUnit( const unsigned char *group, int unit, int *history, short *samples )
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

/* ===== To 44100 samples a second ===== */

// The drive brings the sound to 44100 with a table of its own; here a sinc with a window does that, of the same length or so.
#define PHASES              7               // 44100 / 37800 is 7 / 6, 44100 / 18900 is 7 / 3
#define TAPS                16

static inline void Xa_MakeWeights( short weights[PHASES][TAPS] )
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

static inline int Xa_Mixed( const short *samples, const short *weight )
{
    int i, sum = 0;

    for ( i = 0; i < TAPS; i++ ) {
        sum += samples[i] * weight[i];
    }
    sum >>= 15;
    return sum > 32767 ? 32767 : sum < -32768 ? -32768 : sum;
}

#endif
