// setup_find.c -- which pieces of the game a file has in it, at any place: for port/tests/setup.py contents
//
//     setup_find PIECES < FILE         PIECES has pieces of 32 bytes, one behind another; writes "PLACE NUMBER" for each one that FILE has in it, 1000 at most
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PIECE   32
#define KEYS    ( 1 << 24 )

static unsigned char *Read( FILE *file, size_t *size )
{
    size_t          room = 1 << 20, n;
    unsigned char   *bytes = malloc( room );

    for ( *size = 0; ( n = fread( bytes + *size, 1, room - *size, file ) ) > 0; ) {
        *size += n;
        if ( *size == room ) {
            bytes = realloc( bytes, room *= 2 );
        }
    }
    return bytes;
}

static unsigned KeyOf( const unsigned char *at )
{
    return ( ( at[0] | at[1] << 8 | at[2] << 16 | (unsigned)at[3] << 24 ) * 2654435761u ) >> 8;
}

int main( int argc, char **argv )
{
    size_t          size, count, i;
    FILE            *file = argc == 2 ? fopen( argv[1], "rb" ) : NULL;
    unsigned char   *pieces, *data;
    int             *first = malloc( KEYS * sizeof( int ) ), *next, k, found = 0;

    if ( !file ) {
        return 2;
    }
    pieces = Read( file, &count );
    data = Read( stdin, &size );
    count /= PIECE;
    next = malloc( ( count + 1 ) * sizeof( int ) );
    memset( first, -1, KEYS * sizeof( int ) );
    for ( i = 0; i < count; i++ ) {
        unsigned key = KeyOf( pieces + i * PIECE );

        next[i] = first[key];
        first[key] = i;
    }
    for ( i = 0; i + PIECE <= size && found < 1000; i++ ) {
        for ( k = first[KeyOf( data + i )]; k >= 0; k = next[k] ) {
            if ( !memcmp( data + i, pieces + (size_t)k * PIECE, PIECE ) ) {
                printf( "%zu %d\n", i, k );
                found++;
                break;
            }
        }
    }
    return 0;
}
