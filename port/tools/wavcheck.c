// wavcheck.c -- measures a file --wav wrote: level, clipping, clicks, silence and pitches
//
//     wavcheck FILE                    a line of totals: seconds, peak, average level, clipped samples, clicks, silence
//     wavcheck FILE clicks             where they are
//     wavcheck FILE levels STEP        the average level of every STEP seconds
//     wavcheck FILE silent FROM TO     fails when anything sounds between two times (in seconds)
//     wavcheck FILE sounds FROM TO     fails when nothing does
//     wavcheck FILE notes STEP         for every STEP seconds how strong each of 72 notes is, from C of 65 Hz up
//     wavcheck FILE same OTHER         fails unless both hold the same sound
//     wavcheck FILE loudness FROM TO   how loud it is to the ear between two times (port/sys/loudness.h)
//
// A click is a jump between two samples far larger than those beside it: the edge of a wave takes a few samples.
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sys/loudness.h"

#define RATE            44100
#define LOUDEST         32766           // a cut-off sample after the main volume, which has 32766 for 1
#define SILENT          2               // the echo's rounding leaves this much for ever
#define CLICK           2000            // the least jump that counts
#define CLICK_TIMES     3               // ...and how much larger than the three on either side of it,
#define CLICK_MORE      10              // and than the average of the 32 on either side: a drum is all jumps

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

static int Jump( int i, int side )
{
    return abs( samples[i * 2 + side] - samples[i * 2 - 2 + side] );
}

static int CountClicks( double *first, int print )
{
    int side, i, k, clicks = 0;

    for ( side = 0; side < 2; side++ ) {
        for ( i = 33; i + 32 < count; i++ ) {
            int jump = Jump( i, side ), beside = 0, around = 0;

            if ( jump < CLICK ) {
                continue;
            }
            for ( k = -3; k <= 3; k++ ) {
                beside = k && Jump( i + k, side ) > beside ? Jump( i + k, side ) : beside;
            }
            for ( k = -32; k < 32; k++ ) {
                around += k ? Jump( i + k, side ) : 0;
            }
            if ( jump > CLICK_TIMES * beside && jump > CLICK_MORE * around / 63 ) {
                if ( print ) {
                    printf( "%.4f s %s: %d\n", (double)i / RATE, side ? "right" : "left", jump );
                }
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

static void PrintNotes( int step )
{
    int from, note;

    for ( from = 0; from + step <= count; from += step ) {
        for ( note = 36; note < 36 + 72; note++ ) {
            printf( "%.0f ", Strength( from, from + step, 440 * pow( 2, ( note - 69 ) / 12.0 ) ) );
        }
        printf( "\n" );
    }
}

int main( int argc, char **argv )
{
    int     from, to;
    double  first = 0;

    if ( argc < 2 ) {
        fprintf( stderr, "usage: wavcheck FILE [clicks | levels STEP | silent FROM TO | sounds FROM TO |"
                         " notes STEP | same OTHER | loudness FROM TO]\n" );
        return 2;
    }
    Load( argv[1], &samples, &count );
    if ( argc == 2 ) {
        int i, clipped = 0, silence = 0, longest = 0, clicks = CountClicks( &first, 0 );

        for ( i = 0; i < count; i++ ) {
            clipped += abs( samples[i * 2] ) >= LOUDEST || abs( samples[i * 2 + 1] ) >= LOUDEST;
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
    if ( argc == 3 && !strcmp( argv[2], "clicks" ) ) {
        CountClicks( &first, 1 );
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
    if ( argc == 4 && !strcmp( argv[2], "notes" ) ) {
        PrintNotes( atof( argv[3] ) * RATE );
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
    if ( !strcmp( argv[2], "loudness" ) ) {
        printf( "%.2f LUFS\n", Loudness( samples + 2 * from, to - from, RATE ) );
        return 0;
    }
    if ( !strcmp( argv[2], "silent" ) || !strcmp( argv[2], "sounds" ) ) {
        int peak = Peak( from, to );

        printf( "%s to %s s: peak %d\n", argv[3], argv[4], peak );
        return ( peak <= SILENT ) != ( argv[2][1] == 'i' );
    }
    return 2;
}
