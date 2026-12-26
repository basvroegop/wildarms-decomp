// otherimage.c -- reads files from the disc image of another game, for --make-music (makemusic.c)
//
// disc.c is for the one disc that the port plays, and stops the program at any other. This is the little that is wanted of another: a raw image (the .bin of
// a BIN/CUE, 2352 bytes a sector), its directory (ISO 9660), and whole files. Nothing the image says is taken for true before it has been compared
// with how much there is.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "makemusic.h"
#include "../include/state.h"

#define RAW_BYTES       2352                    // of a sector, of which...
#define DATA_AT         24                      // ...from here on...
#define DATA_BYTES      2048                    // ...so many are a file's
#define VOLUME_SECTOR   16
#define ROOT_ENTRY      156                     // in it, the entry of the first folder
#define ENTRY_BYTES     33                      // without the name
#define MOST_FOLDER     0x40000                 // bytes
#define MOST_FILE       0x8000000
#define FOLDER_FLAG     2

static FILE     *image;
static int      rootSector, rootSize;

STATE_OUT( "no game runs with --make-music", image, rootSector, rootSize );

static unsigned Word( const unsigned char *at )
{
    return at[0] | at[1] << 8 | at[2] << 16 | (unsigned)at[3] << 24;
}

int OtherImage_Read( int sector, unsigned at, void *to, unsigned size )
{
    char *next = to;

    if ( sector < 0 ) {
        return 0;
    }
    while ( size ) {
        unsigned    in = at % DATA_BYTES, part = DATA_BYTES - in < size ? DATA_BYTES - in : size;
        long long   place = ( (long long)sector + at / DATA_BYTES ) * RAW_BYTES + DATA_AT + in;

        if ( !image || place > 0x7FFFFFFF || fseek( image, (long)place, SEEK_SET ) || fread( next, 1, part, image ) != part ) {
            return 0;
        }
        next += part;
        at += part;
        size -= part;
    }
    return 1;
}

int OtherImage_Open( const char *path, char *why, int size )
{
    static const unsigned char  mark[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    unsigned char               start[12], volume[DATA_BYTES];

    if ( image ) {
        fclose( image );
    }
    image = fopen( path, "rb" );
    if ( !image ) {
        snprintf( why, size, "it cannot be opened: %s", strerror( errno ) );
        return 0;
    }
    if ( fread( start, 1, sizeof( start ), image ) != sizeof( start ) || memcmp( start, mark, sizeof( mark ) )
         || !OtherImage_Read( VOLUME_SECTOR, 0, volume, sizeof( volume ) ) || memcmp( volume + 1, "CD001", 5 ) ) {
        snprintf( why, size, "it is no raw disc image: the .bin of a BIN/CUE is wanted, with 2352 bytes a sector" );
        return 0;
    }
    rootSector = Word( volume + ROOT_ENTRY + 2 ) & 0x7FFFFFFF;
    rootSize = Word( volume + ROOT_ENTRY + 10 ) & 0x7FFFFFFF;
    return 1;
}

// One name in one folder.
static int FindIn( int folder, int folderSize, const char *name, int length, int isFolder, int *sector, int *size )
{
    unsigned char   *list;
    int             at = 0, found = 0;

    if ( folderSize <= 0 || folderSize > MOST_FOLDER || !( list = malloc( folderSize ) ) ) {
        return 0;
    }
    if ( OtherImage_Read( folder, 0, list, folderSize ) ) {
        while ( !found && at < folderSize ) {
            const unsigned char *entry = &list[at];
            int                 bytes = entry[0], letters;

            if ( bytes < ENTRY_BYTES ) {                // no entry goes over the end of a sector
                at = ( at / DATA_BYTES + 1 ) * DATA_BYTES;
                continue;
            }
            if ( at + bytes > folderSize || ENTRY_BYTES + entry[32] > bytes ) {
                break;
            }
            for ( letters = 0; letters < entry[32] && entry[ENTRY_BYTES + letters] != ';'; letters++ ) {
            }
            if ( letters == length && !strncasecmp( (const char *)&entry[ENTRY_BYTES], name, length ) && !( entry[25] & FOLDER_FLAG ) == !isFolder ) {
                *sector = Word( entry + 2 ) & 0x7FFFFFFF;
                *size = Word( entry + 10 ) & 0x7FFFFFFF;
                found = 1;
            }
            at += bytes;
        }
    }
    free( list );
    return found;
}

int OtherImage_Find( const char *name, int *sector, int *size )
{
    int folder = rootSector, folderSize = rootSize;

    for ( ;; ) {
        int length = strcspn( name, "/" ), isFolder = name[length] == '/';

        if ( !FindIn( folder, folderSize, name, length, isFolder, sector, size ) ) {
            return 0;
        }
        if ( !isFolder ) {
            return 1;
        }
        folder = *sector;
        folderSize = *size;
        name += length + 1;
    }
}

void *OtherImage_Load( const char *name, int *size, char *why, int whySize )
{
    void    *file;
    int     sector;

    if ( !OtherImage_Find( name, &sector, size ) || *size <= 0 || *size > MOST_FILE ) {
        snprintf( why, whySize, "there is no %s on it", name );
        return NULL;
    }
    file = malloc( *size );
    if ( file && OtherImage_Read( sector, 0, file, *size ) ) {
        return file;
    }
    snprintf( why, whySize, "%s cannot be read from it: is the image whole?", name );
    free( file );
    return NULL;
}
