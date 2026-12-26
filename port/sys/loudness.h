// loudness.h -- how loud a piece of music is to the ear, as broadcasters measure it (ITU-R BS.1770, without its gates): in LUFS
//
// The plain average of the samples (--list-music) counts a deep bass for more than one hears of it. Here a filter comes first that takes the lowest away
// and lifts what is above 1.5 kHz. Also used by port/tools/wavcheck.c.
#ifndef SYS_LOUDNESS_H
#define SYS_LOUDNESS_H

#include <math.h>

#define LOUDNESS_NONE       -100.0

typedef struct { double b0, b1, b2, a1, a2, x1, x2, y1, y2; } loudFilter_t;

static inline double Loudness_Step( loudFilter_t *f, double x )
{
    double y = f->b0 * x + f->b1 * f->x1 + f->b2 * f->x2 - f->a1 * f->y1 - f->a2 * f->y2;

    f->x2 = f->x1;
    f->x1 = x;
    f->y2 = f->y1;
    f->y1 = y;
    return y;
}

// Everything above a frequency lifted by so many decibels.
static inline loudFilter_t Loudness_Lift( double hertz, double rate, double decibels, double q )
{
    double          k = tan( M_PI * hertz / rate ), high = pow( 10, decibels / 20 ), band = pow( high, 0.4996667741545416 );
    double          a0 = 1 + k / q + k * k;
    loudFilter_t    f = { ( high + band * k / q + k * k ) / a0, 2 * ( k * k - high ) / a0, ( high - band * k / q + k * k ) / a0,
                          2 * ( k * k - 1 ) / a0, ( 1 - k / q + k * k ) / a0 };

    return f;
}

// Everything below a frequency away.
static inline loudFilter_t Loudness_Cut( double hertz, double rate, double q )
{
    double          k = tan( M_PI * hertz / rate ), a0 = 1 + k / q + k * k;
    loudFilter_t    f = { 1, -2, 1, 2 * ( k * k - 1 ) / a0, ( 1 - k / q + k * k ) / a0 };

    return f;
}

// samples: left and right in turn
static inline double Loudness( const short *samples, long frames, int rate )
{
    double  sum = 0;
    long    i;
    int     side;

    for ( side = 0; side < 2; side++ ) {
        loudFilter_t lift = Loudness_Lift( 1681.974450955533, rate, 3.999843853973347, 0.7071752369554196 );
        loudFilter_t cut = Loudness_Cut( 38.13547087602444, rate, 0.5003270373238773 );

        for ( i = 0; i < frames; i++ ) {
            double y = Loudness_Step( &cut, Loudness_Step( &lift, samples[2 * i + side] / 32768.0 ) );

            sum += y * y;
        }
    }
    return frames > 0 && sum > 0 ? -0.691 + 10 * log10( sum / frames ) : LOUDNESS_NONE;
}

#endif
