// wavcheck.c -- measures a file --wav wrote: level, clipping, clicks, silence and pitches
//
//     wavcheck FILE                    a line of totals: seconds, peak, average level, clipped samples, clicks, silence
//     wavcheck FILE levels STEP        the average level of every STEP seconds
//     wavcheck FILE silent FROM TO     fails when anything sounds between two times (in seconds)
//     wavcheck FILE sounds FROM TO     fails when nothing does
//     wavcheck FILE pitch FROM TO HZ   fails unless HZ is the strongest tone there within a sixth of a semitone
//     wavcheck FILE same OTHER         fails unless both hold the same sound
//
// A click is a jump between two samples far larger than the samples around it move: the start of a drum moves on.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE            44100
#define SILENT          2               // the echo's rounding leaves this much for ever
#define CLICK           4000            // the least jump that counts
#define CLICK_TIMES     12              // ...and how much larger than the average around it

static short    *samples;               // left and right in turn
static int      count;                  // of pairs

static void Load( const char *path, short **to, int *pairs )
{
    unsigned    header[11];
    FILE        *file = fopen( path, "rb" );

    if ( !file || fread( header, sizeof( header ), 1, file ) != 1 || header[0] != 0x46464952 || header[6] != RATE ) {
        fprintf( stderr, "%s is no sound file of the port\n", path );
        exit( 2 );
    }
    *pairs = header[10] / 4;
    *to = malloc( *pairs * 4 + 4 );
    if ( !*to || fread( *to, 4, *pairs, file ) != *pairs ) {
        fprintf( stderr, "%s is shorter than it says\n", path );
        exit( 2 );
    }
    fclose( file );
}

static int Peak( int from, int to )
{
    int i, peak = 0;

    for ( i = from * 2; i < to * 2; i++ ) {
        peak = abs( samples[i] ) > peak ? abs( samples[i] ) : peak;
    }
    return peak;
}

static double Level( int from, int to )
{
    double  sum = 0;
    int     i;

    for ( i = from * 2; i < to * 2; i++ ) {
        sum += samples[i] * samples[i];
    }
    return to > from ? sqrt( sum / ( ( to - from ) * 2 ) ) : 0;
}

static int CountClicks( double *first )
{
    int side, i, k, clicks = 0;

    for ( side = 0; side < 2; side++ ) {
        for ( i = 33; i + 32 < count; i++ ) {
            int jump = abs( samples[i * 2 + side] - samples[i * 2 - 2 + side] ), around = 0;

            if ( jump < CLICK ) {
                continue;
            }
            for ( k = -32; k < 32; k++ ) {
                around += k ? abs( samples[( i + k ) * 2 + side] - samples[( i + k ) * 2 - 2 + side] ) : 0;
            }
            if ( jump > CLICK_TIMES * around / 63 ) {
                if ( !clicks++ || i < *first * RATE ) {
                    *first = (double)i / RATE;
                }
            }
        }
    }
    return clicks;
}

// how strong a tone is in a stretch, with the ends faded
static double Strength( int from, int to, double hz )
{
    double  re = 0, im = 0;
    int     i;

    for ( i = from; i < to; i++ ) {
        double window = 0.5 - 0.5 * cos( 2 * M_PI * ( i - from ) / ( to - from ) );
        double value = ( samples[i * 2] + samples[i * 2 + 1] ) * window, angle = 2 * M_PI * hz * ( i - from ) / RATE;

        re += value * cos( angle );
        im += value * sin( angle );
    }
    return sqrt( re * re + im * im ) / ( to - from );
}

static double StrongestTone( int from, int to )
{
    double  best = 0, at = 0, hz;

    for ( hz = 40; hz < 8000; hz *= pow( 2, 1 / 72.0 ) ) {
        double strength = Strength( from, to, hz );

        if ( strength > best ) {
            best = strength;
            at = hz;
        }
    }
    return at;
}

int main( int argc, char **argv )
{
    int     from, to;
    double  first = 0;

    if ( argc < 2 ) {
        fprintf( stderr, "usage: wavcheck FILE [levels STEP | silent FROM TO | sounds FROM TO | pitch FROM TO HZ | same OTHER]\n" );
        return 2;
    }
    Load( argv[1], &samples, &count );
    if ( argc == 2 ) {
        int i, clipped = 0, silence = 0, longest = 0, clicks = CountClicks( &first );

        for ( i = 0; i < count; i++ ) {
            clipped += abs( samples[i * 2] ) >= 32767 || abs( samples[i * 2 + 1] ) >= 32767;
            silence = abs( samples[i * 2] ) <= SILENT && abs( samples[i * 2 + 1] ) <= SILENT ? silence + 1 : 0;
            longest = silence > longest ? silence : longest;
        }
        printf( "%.2f s, peak %d, level %.0f, %d clipped, %d clicks", (double)count / RATE, Peak( 0, count ),
                Level( 0, count ), clipped, clicks );
        if ( clicks ) {
            printf( " (the first at %.3f s)", first );
        }
        printf( ", longest silence %.2f s\n", (double)longest / RATE );
        return 0;
    }
    if ( argc == 4 && !strcmp( argv[2], "levels" ) ) {
        int step = atof( argv[3] ) * RATE;

        for ( from = 0; from < count; from += step ) {
            to = from + step < count ? from + step : count;
            printf( "%7.2f %6.0f\n", (double)from / RATE, Level( from, to ) );
        }
        return 0;
    }
    if ( argc == 4 && !strcmp( argv[2], "same" ) ) {
        short   *mine = samples;
        int     pairs = count, i;

        Load( argv[3], &samples, &count );
        for ( i = 0; i < pairs * 2 && i < count * 2 && mine[i] == samples[i]; i++ ) {
        }
        if ( pairs != count || i < pairs * 2 ) {
            printf( "different: %d and %d samples, from %.3f s on\n", pairs, count, (double)( i / 2 ) / RATE );
            return 1;
        }
        printf( "the same %d samples\n", count );
        return 0;
    }
    from = argc > 4 ? atof( argv[3] ) * RATE : 0;
    to = argc > 4 ? atof( argv[4] ) * RATE : 0;
    if ( argc < 5 || from < 0 || to > count || from >= to ) {
        fprintf( stderr, "no such stretch in %.2f s of sound\n", (double)count / RATE );
        return 2;
    }
    if ( !strcmp( argv[2], "silent" ) || !strcmp( argv[2], "sounds" ) ) {
        int peak = Peak( from, to );

        printf( "%s to %s s: peak %d\n", argv[3], argv[4], peak );
        return ( peak <= SILENT ) != ( argv[2][1] == 'i' );
    }
    if ( argc == 6 && !strcmp( argv[2], "pitch" ) ) {
        double hz = StrongestTone( from, to ), off = 12 * log2( hz / atof( argv[5] ) );

        printf( "%s to %s s: %.1f Hz, %+.2f semitones from %s\n", argv[3], argv[4], hz, off, argv[5] );
        return fabs( off ) > 1 / 6.0 + 0.01;
    }
    return 2;
}
