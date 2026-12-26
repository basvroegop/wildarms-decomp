// soundfile_test.c -- the reader of files with sound (port/sys/soundfile.c) by itself, without the game (port/tests/music.py builds it, with the
// compiler's guards against reading and writing where nothing is)
//
//     soundfile_test info FILE...             what each one is
//     soundfile_test places FILE SEED COUNT   whether the frames from any place on are those that come there when it is read from the start
//     soundfile_test broken SEED COUNT TEMP FILE...
//                                             damages the files in COUNT ways, and reads what is left of them. It has to come to its end
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../sys/layer.h"
#include "../sys/soundfile.h"

// What modfiles.c has beside the files that are read here.
unsigned Port_Sum( unsigned before, const void *data, unsigned size )
{
    return before;
}

int Layer_AddFile( layer_t *to, const char *path, unsigned from, unsigned size )
{
    return -1;
}

int Layer_AddMemory( layer_t *to, unsigned char *bytes, unsigned size )
{
    return -1;
}

static unsigned state;

static unsigned Random( unsigned below )
{
    state = state * 1103515245 + 12345;
    return ( state >> 8 ) % ( below ? below : 1 );
}

static int Info( const char *path )
{
    char                wrong[200];
    soundFile_t         *file = SoundFile_Open( path, wrong, sizeof( wrong ) );
    const soundInfo_t   *info;

    if ( !file ) {
        printf( "%s: %s\n", path, wrong );
        return 1;
    }
    info = SoundFile_Info( file );
    printf( "%s: rate %d sides %d frames %d from %d to %d memory %d\n", path, info->rate, info->sides, info->frames, info->from, info->to, info->memory );
    SoundFile_Close( file );
    return 0;
}

static int Places( const char *path, int count )
{
    char        wrong[200];
    soundFile_t *file = SoundFile_Open( path, wrong, sizeof( wrong ) );
    int         frames, got = 0, n, i, bad = 0;
    short       *all, some[2 * 3000];

    if ( !file ) {
        printf( "%s\n", wrong );
        return 1;
    }
    frames = SoundFile_Info( file )->frames;
    all = malloc( frames * 4 );
    while ( ( n = SoundFile_Read( file, got, all + got * 2, 1000 ) ) > 0 ) {
        got += n;
    }
    bad = got != frames;
    printf( "%d of %d frames\n", got, frames );
    for ( i = 0; i < count; i++ ) {
        int at = i % 8 == 0 ? Random( 20 ) : i % 8 == 1 ? frames - 1 - Random( 20 ) : i % 8 == 2 ? Random( frames / 64 ) * 64 : Random( frames ), want = 1 + Random( 3000 );

        n = SoundFile_Read( file, at, some, want );
        want = want < frames - at ? want : frames - at;
        if ( n != want || memcmp( some, all + at * 2, n * 4 ) ) {
            int k = 0;

            while ( k < n && !memcmp( some + k * 2, all + ( at + k ) * 2, 4 ) ) {
                k++;
            }
            if ( bad++ < 10 ) {
                printf( "from %d: %d of %d frames, another one at %d\n", at, n, want, k );
            }
        }
    }
    printf( "%d places, %d wrong\n", count, bad );
    SoundFile_Close( file );
    free( all );
    return bad != 0;
}

static void Damage( unsigned char *data, int *size )
{
    int times = 1 + Random( 8 ), i, k, at, n;

    if ( Random( 6 ) == 0 ) {
        *size = Random( *size );
    }
    for ( i = 0; i < times && *size > 0; i++ ) {
        // most of what decides stands at the beginning
        at = Random( 3 ) ? Random( *size < 5000 ? *size : 5000 ) : Random( *size );
        switch ( Random( 6 ) ) {
        case 0:
            data[at] = Random( 256 );
            break;
        case 1:
            data[at] ^= 1 << Random( 8 );
            break;
        case 2:                                 // a huge number
            for ( k = 0; k < 4 && at + k < *size; k++ ) {
                data[at + k] = k == 3 && Random( 2 ) ? 0x7F : 0xFF;
            }
            break;
        case 3:
            n = Random( 300 );
            for ( k = 0; k < n && at + k < *size; k++ ) {
                data[at + k] = Random( 2 ) ? 0 : Random( 256 );
            }
            break;
        case 4:                                 // a part of it somewhere else
            n = Random( 2000 );
            k = Random( *size );
            n = n < *size - at ? n : *size - at;
            n = n < *size - k ? n : *size - k;
            memmove( data + at, data + k, n );
            break;
        case 5:                                 // the place that a page of an Ogg file says it has
            for ( k = at; k + 14 < *size && memcmp( data + k, "OggS", 4 ); k++ ) {
            }
            if ( k + 14 < *size ) {
                data[k + 5 + Random( 9 )] = Random( 256 );
            }
            break;
        }
    }
}

// The sums of an Ogg file's pages are set right again, so that a reader that looks at them does not stop at once.
static void MendSums( unsigned char *data, int size )
{
    int at = 0, i, k, end;

    while ( at + 27 < size ) {
        unsigned sum = 0;

        if ( memcmp( data + at, "OggS", 4 ) ) {
            at++;
            continue;
        }
        end = at + 27 + data[at + 26];
        for ( i = at + 27; i < at + 27 + data[at + 26] && i < size; i++ ) {
            end += data[i];
        }
        if ( end > size ) {
            return;
        }
        memset( data + at + 22, 0, 4 );
        for ( i = at; i < end; i++ ) {
            sum ^= (unsigned)data[i] << 24;
            for ( k = 0; k < 8; k++ ) {
                sum = sum << 1 ^ ( sum >> 31 ? 0x04C11DB7 : 0 );
            }
        }
        for ( i = 0; i < 4; i++ ) {
            data[at + 22 + i] = sum >> i * 8;
        }
        at = end;
    }
}

static double Now( void )
{
    struct timespec now;

    clock_gettime( CLOCK_MONOTONIC, &now );
    return now.tv_sec + now.tv_nsec * 1e-9;
}

static int Broken( int count, const char *temp, char **files, int fileCount )
{
    int     run, opened = 0, longest = 0;
    double  worst = 0;

    for ( run = 0; run < count; run++ ) {
        FILE            *from = fopen( files[Random( fileCount )], "rb" ), *to;
        unsigned char   *data;
        int             size, i, all = 0, n;
        unsigned        began = state;
        char            wrong[200];
        short           some[2 * 1000];
        soundFile_t     *file;
        double          start;

        fseek( from, 0, SEEK_END );
        size = ftell( from );
        rewind( from );
        data = malloc( size + 1 );
        size = fread( data, 1, size, from );
        fclose( from );
        Damage( data, &size );
        if ( Random( 4 ) ) {
            MendSums( data, size );
        }
        to = fopen( temp, "wb" );
        fwrite( data, 1, size, to );
        fclose( to );
        free( data );
        printf( "%d: %u\n", run, began );
        fflush( stdout );
        start = Now();
        file = SoundFile_Open( temp, wrong, sizeof( wrong ) );
        if ( file ) {
            int frames = SoundFile_Info( file )->frames;

            opened++;
            for ( i = 0; i < 12; i++ ) {
                int at = i == 0 ? 0 : i == 1 ? (int)SoundFile_Info( file )->from : (int)Random( frames );

                while ( all < 400000 && ( n = SoundFile_Read( file, at, some, 1000 ) ) > 0 && ( i == 0 || Random( 4 ) ) ) {
                    at += n;
                    all += n;
                }
                all = i == 0 ? 0 : all;
            }
            SoundFile_Close( file );
        }
        if ( Now() - start > worst ) {
            worst = Now() - start;
            longest = run;
        }
    }
    printf( "%d damaged files, %d of them could still be opened, the longest took %.2f s (%d)\n", count, opened, worst, longest );
    return 0;
}

int main( int argc, char **argv )
{
    int i, bad = 0;

    if ( argc > 2 && !strcmp( argv[1], "info" ) ) {
        for ( i = 2; i < argc; i++ ) {
            bad += Info( argv[i] );
        }
        return bad != 0;
    }
    if ( argc == 5 && !strcmp( argv[1], "places" ) ) {
        state = atoi( argv[3] );
        return Places( argv[2], atoi( argv[4] ) );
    }
    if ( argc > 5 && !strcmp( argv[1], "broken" ) ) {
        state = strtoul( argv[2], NULL, 10 );
        return Broken( atoi( argv[3] ), argv[4], argv + 5, argc - 5 );
    }
    return 2;
}
