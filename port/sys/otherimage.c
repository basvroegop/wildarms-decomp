// otherimage.c -- reads the disc image of another game, for music that is on it (othermusic.c)
//
// disc.c is for the one disc that the port plays, and stops the program at any other. This is the little that is wanted of another: an image, raw (the .bin of
// a BIN/CUE, 2352 bytes a sector) or an .iso (2048 bytes), its directory (ISO 9660), and bytes or raw sectors of its files. Nothing the image says is
// taken for true before it has been compared with how much there is.
//
// The image may lie in a .zip. Is it stored there as it is, then it is read at its place. Is it packed, it can only be read from its beginning on: then
// every step back begins anew, and modimage.c takes care that there are few.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "port.h"
#include "modfiles.h"
#include "othermusic.h"
#include "zipfile.h"

#define RAW_DATA_AT     24                      // of a raw sector's RAW_SECTOR_BYTES: from here on...
#define PLAIN_BYTES     2048                    // ...so many are a file's
#define SKIPPED         0x10000                 // bytes at once
#define VOLUME_SECTOR   16
#define ROOT_ENTRY      156                     // in it, the entry of the first folder
#define ENTRY_BYTES     33                      // without the name
#define MOST_FOLDER     0x40000                 // bytes
#define FOLDER_FLAG     2

typedef struct {
    otherDisc_t disc;                           // first: who has the address of this has the image's
    modFile_t   file;                           // or...
    zip_t       *zip;                           // ...packed in this one:
    const zipEntry_t *entry;
    zipStream_t *stream;
    unsigned    at;                             // so far that has been unpacked
    unsigned    size;
    unsigned    sectorBytes, dataAt;
    int         rootSector, rootSize;
} image_t;

static unsigned Word( const unsigned char *at )
{
    return at[0] | at[1] << 8 | at[2] << 16 | (unsigned)at[3] << 24;
}

static int ReadPacked( image_t *of, unsigned at, unsigned char *to, unsigned size )
{
    unsigned char   *skipped;
    int             n = 0;

    if ( !of->stream || at < of->at ) {
        Zip_End( of->stream );
        of->stream = Zip_Begin( of->zip, of->entry );
        of->at = 0;
    }
    skipped = of->stream && at > of->at ? malloc( SKIPPED ) : NULL;
    while ( skipped && at > of->at && ( n = Zip_More( of->stream, skipped, at - of->at < SKIPPED ? at - of->at : SKIPPED ) ) > 0 ) {
        of->at += n;
    }
    free( skipped );
    n = of->stream && at == of->at ? Zip_More( of->stream, to, size ) : -1;
    if ( n > 0 ) {
        of->at += n;
        return n == (int)size;
    }
    Zip_End( of->stream );
    of->stream = NULL;
    return 0;
}

// Bytes of the image.
static int ReadAt( image_t *of, long long at, void *to, unsigned size )
{
    if ( at < 0 || at > of->size || size > of->size - at ) {
        return 0;
    }
    return of->zip ? ReadPacked( of, at, to, size ) : !fseek( of->file.file, (long)( of->file.from + at ), SEEK_SET ) && fread( to, 1, size, of->file.file ) == size;
}

// file: its first sector.
static int Read( otherDisc_t *disc, int file, unsigned at, void *to, unsigned size )
{
    image_t *of = (image_t *)disc;
    char    *next = to;

    while ( size ) {
        unsigned in = at % PLAIN_BYTES, part = PLAIN_BYTES - in < size ? PLAIN_BYTES - in : size;

        if ( file < 0 || !ReadAt( of, ( (long long)file + at / PLAIN_BYTES ) * of->sectorBytes + of->dataAt + in, next, part ) ) {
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

    return file >= 0 && sector >= 0 && of->sectorBytes == RAW_SECTOR_BYTES
           && ReadAt( of, ( (long long)file + sector ) * RAW_SECTOR_BYTES, to, count * RAW_SECTOR_BYTES );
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
                at = ( at / PLAIN_BYTES + 1 ) * PLAIN_BYTES;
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
    image_t *of = (image_t *)disc;

    if ( of ) {
        ModFile_Close( &of->file );
        Zip_End( of->stream );
        Zip_Close( of->zip );
        free( of );
    }
}

int OtherImage_IsPacked( const otherDisc_t *disc )
{
    return ( (const image_t *)disc )->zip != NULL;
}

unsigned OtherImage_Progress( const otherDisc_t *disc )
{
    const image_t *of = (const image_t *)disc;

    return of->size ? (long long)of->at * 100 / of->size : 0;
}

// The two kinds, by where the disc's own name is.
static int FindVolume( image_t *of, unsigned char *volume )
{
    static const struct { unsigned bytes, dataAt; } kinds[2] = { { RAW_SECTOR_BYTES, RAW_DATA_AT }, { PLAIN_BYTES, 0 } };
    int                                             i;

    for ( i = 1; i >= 0; i-- ) {                // in the order of their places
        of->sectorBytes = kinds[i].bytes;
        of->dataAt = kinds[i].dataAt;
        if ( Read( &of->disc, VOLUME_SECTOR, 0, volume, PLAIN_BYTES ) && !memcmp( volume + 1, "CD001", 5 ) ) {
            return 1;
        }
    }
    return 0;
}

otherDisc_t *OtherImage_Open( const char *path, char *why, int size )
{
    unsigned char   volume[PLAIN_BYTES];
    image_t         *of = calloc( 1, sizeof( *of ) );

    if ( !of ) {
        snprintf( why, size, "there is no memory" );
        return NULL;
    }
    of->disc = (otherDisc_t){ Find, Read, ReadRaw };
    if ( ModFile_Open( path, 0, &of->file ) ) {
        of->size = of->file.size;
    } else if ( ( of->zip = ModFile_OpenZip( path, &of->entry ) ) ) {
        of->size = of->entry->size;
    } else {
        snprintf( why, size, "%s", of->file.why );
        OtherImage_Close( &of->disc );
        return NULL;
    }
    if ( !FindVolume( of, volume ) ) {
        snprintf( why, size, "it is no image of a disc: the .bin of a BIN/CUE is wanted, or an .iso" );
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
    char    text[PLAIN_BYTES + 1], *line, *name;
    int     file, bytes, length;

    if ( !disc->find( disc, "SYSTEM.CNF", &file, &bytes ) || bytes <= 0 ) {
        return 0;
    }
    bytes = bytes < PLAIN_BYTES ? bytes : PLAIN_BYTES;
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
