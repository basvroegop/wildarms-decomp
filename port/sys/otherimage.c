// otherimage.c -- reads the disc image of another game, for music that is on it (othermusic.c)
//
// disc.c is for the one disc that the port plays, and stops the program at any other. This is the little that is wanted of another: a raw image (the .bin of
// a BIN/CUE, 2352 bytes a sector), its directory (ISO 9660), and bytes or raw sectors of its files. Nothing the image says is taken for true
// before it has been compared with how much there is.
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "othermusic.h"

#define RAW_BYTES       RAW_SECTOR_BYTES        // of a sector, of which...
#define DATA_AT         24                      // ...from here on...
#define DATA_BYTES      2048                    // ...so many are a file's
#define VOLUME_SECTOR   16
#define ROOT_ENTRY      156                     // in it, the entry of the first folder
#define ENTRY_BYTES     33                      // without the name
#define MOST_FOLDER     0x40000                 // bytes
#define FOLDER_FLAG     2

typedef struct {
    otherDisc_t disc;                           // first: who has the address of this has the image's
    FILE        *file;
    int         rootSector, rootSize;
} image_t;

static unsigned Word( const unsigned char *at )
{
    return at[0] | at[1] << 8 | at[2] << 16 | (unsigned)at[3] << 24;
}

static int Seek( image_t *of, long long place )
{
    return place >= 0 && place <= 0x7FFFFFFF && !fseek( of->file, (long)place, SEEK_SET );
}

// file: its first sector.
static int Read( otherDisc_t *disc, int file, unsigned at, void *to, unsigned size )
{
    image_t *of = (image_t *)disc;
    char    *next = to;

    while ( size ) {
        unsigned in = at % DATA_BYTES, part = DATA_BYTES - in < size ? DATA_BYTES - in : size;

        if ( file < 0 || !Seek( of, ( (long long)file + at / DATA_BYTES ) * RAW_BYTES + DATA_AT + in ) || fread( next, 1, part, of->file ) != part ) {
            return 0;
        }
        next += part;
        at += part;
        size -= part;
    }
    return 1;
}

static int ReadRaw( otherDisc_t *disc, int file, int sector, void *to, int count )
{
    image_t *of = (image_t *)disc;

    return file >= 0 && sector >= 0 && Seek( of, ( (long long)file + sector ) * RAW_BYTES ) && fread( to, RAW_BYTES, count, of->file ) == (size_t)count;
}

// One name in one folder.
static int FindIn( otherDisc_t *disc, int folder, int folderSize, const char *name, int length, int isFolder, int *sector, int *size )
{
    unsigned char   *list;
    int             at = 0, found = 0;

    if ( folderSize <= 0 || folderSize > MOST_FOLDER || !( list = malloc( folderSize ) ) ) {
        return 0;
    }
    if ( Read( disc, folder, 0, list, folderSize ) ) {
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

static int Find( otherDisc_t *disc, const char *name, int *sector, int *size )
{
    int folder = ( (image_t *)disc )->rootSector, folderSize = ( (image_t *)disc )->rootSize;

    for ( ;; ) {
        int length = strcspn( name, "/" ), isFolder = name[length] == '/';

        if ( !FindIn( disc, folder, folderSize, name, length, isFolder, sector, size ) ) {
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

/* ===== Opening ===== */

void OtherImage_Close( otherDisc_t *disc )
{
    if ( disc ) {
        fclose( ( (image_t *)disc )->file );
        free( disc );
    }
}

otherDisc_t *OtherImage_Open( const char *path, char *why, int size )
{
    static const unsigned char  mark[12] = { 0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0 };
    unsigned char               start[12], volume[DATA_BYTES];
    image_t                     *of = calloc( 1, sizeof( *of ) );

    if ( !of || !( of->file = fopen( path, "rb" ) ) ) {
        snprintf( why, size, "it cannot be opened: %s", strerror( errno ) );
        free( of );
        return NULL;
    }
    of->disc = (otherDisc_t){ Find, Read, ReadRaw };
    if ( fread( start, 1, sizeof( start ), of->file ) != sizeof( start ) || memcmp( start, mark, sizeof( mark ) )
         || !Read( &of->disc, VOLUME_SECTOR, 0, volume, sizeof( volume ) ) || memcmp( volume + 1, "CD001", 5 ) ) {
        snprintf( why, size, "it is no raw disc image: the .bin of a BIN/CUE is wanted, with 2352 bytes a sector" );
        OtherImage_Close( &of->disc );
        return NULL;
    }
    of->rootSector = Word( volume + ROOT_ENTRY + 2 ) & 0x7FFFFFFF;
    of->rootSize = Word( volume + ROOT_ENTRY + 10 ) & 0x7FFFFFFF;
    return &of->disc;
}

// "BOOT = cdrom:\SCUS_944.84;1" in SYSTEM.CNF
int OtherDisc_Boot( otherDisc_t *disc, char *to, int size )
{
    char    text[DATA_BYTES + 1], *line, *name;
    int     file, bytes, length;

    if ( !disc->find( disc, "SYSTEM.CNF", &file, &bytes ) || bytes <= 0 ) {
        return 0;
    }
    bytes = bytes < DATA_BYTES ? bytes : DATA_BYTES;
    if ( !disc->read( disc, file, 0, text, bytes ) ) {
        return 0;
    }
    text[bytes] = 0;
    for ( line = text; line; line = strpbrk( line, "\r\n" ) ) {
        line += strspn( line, " \t\r\n" );
        if ( !strncasecmp( line, "BOOT", 4 ) && strchr( " \t=", line[4] ) && ( name = strchr( line, ':' ) ) ) {
            name += 1 + strspn( name + 1, "\\/" );
            length = strcspn( name, "; \t\r\n" );
            if ( length > 0 && length < size ) {
                memcpy( to, name, length );
                to[length] = 0;
                return 1;
            }
        }
    }
    return 0;
}
