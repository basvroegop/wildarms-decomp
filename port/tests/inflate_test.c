// inflate_test.c -- whether port/sys/inflate.c unpacks what zlib has packed (port/tests/modoptions.py builds it with the compiler's guards)
//
//     inflate_test FILE        packed and unpacked bytes of many pieces, each: both sizes (32 bits), then both
//
// Each one is read in bites of any size, and once more with a byte of it damaged: then it may be wrong, but has to come to its end.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sys/inflate.h"

static const unsigned char  *data;
static unsigned             size, at;

static int More( void *from, unsigned char *to, int most )
{
    unsigned n = 1 + rand() % most;

    n = n < size - at ? n : size - at;
    memcpy( to, data + at, n );
    at += n;
    return n;
}

static int Unpack( unsigned char *to, unsigned most )
{
    inflate_t   *in = Inflate_Open( More, NULL );
    unsigned    got = 0;
    int         n = 0;

    at = 0;
    while ( got < most && ( n = Inflate_Read( in, to + got, 1 + rand() % ( most - got < 5000 ? most - got : 5000 ) ) ) > 0 ) {
        got += n;
    }
    Inflate_Close( in );
    return n < 0 ? -1 : (int)got;
}

int main( int argc, char **argv )
{
    FILE        *file = fopen( argv[1], "rb" );
    unsigned    sizes[2], count = 0, wrong = 0, still = 0;

    while ( fread( sizes, 4, 2, file ) == 2 ) {
        unsigned char *packed = malloc( sizes[0] ), *raw = malloc( sizes[1] + 1 ), *out = malloc( sizes[1] + 1 );

        if ( fread( packed, 1, sizes[0], file ) != sizes[0] || fread( raw, 1, sizes[1], file ) != sizes[1] ) {
            return 2;
        }
        data = packed;
        size = sizes[0];
        wrong += Unpack( out, sizes[1] + 1 ) != (int)sizes[1] || memcmp( out, raw, sizes[1] );
        packed[rand() % size] ^= 1 << rand() % 8;
        still += Unpack( out, sizes[1] + 1 ) >= 0;
        free( packed );
        free( raw );
        free( out );
        count++;
    }
    printf( "%u pieces, %u wrong; of the damaged ones %u came to an end that looks right\n", count, wrong, still );
    return wrong != 0 || !count;
}
