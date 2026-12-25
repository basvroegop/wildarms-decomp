// disc.c -- the disc image: sectors and the ISO 9660 directory
//
// The image is the raw one a dump gives (2352 bytes a sector), because the streamed music needs the subheaders and the
// sound sectors, which hold more than the 2048 bytes a file has.
//
// The image may lie on a memory card or a drive that is away for a moment after the machine has slept, so a read that fails
// is tried again for some seconds, with the file opened anew.
//
// With mods (mods.c) everything is read through a list of pieces that they put over the image (layer.c), the directory too. Without one the
// image is read as it is.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "disc.h"
#include "../include/mapview.h"

#define RAW_DATA            24          // sync, header and subheader before the data (mode 2)
#define ROOT_SECTOR         16          // the volume descriptor
#define RETRIES             100         // a tenth of a second each
#define GAME_FILE           "\\EXE\\SCUS_946.08;1"    // only the American release has it

#define DEEPEST             8           // folders within folders
#define DIRECTORY_MOST      1024        // sectors of all of them

static int              image = -1;
static char             imagePath[PATH_MAX];
static unsigned         imageSize;      // bytes
static discList_t       original;       // of the disc as it is
static discList_t       list;           // of the disc as the game sees it
static const layer_t    *layer;         // what the mods put over it, or NULL

static int ReadBytes( off_t at, void *data, int size )
{
    int n;

    do {
        n = pread( image, data, size, at );
    } while ( n < 0 && errno == EINTR );
    return n == size;
}

// Under the same number, because the sound's thread may be reading.
static void OpenAgain( void )
{
    int fd = open( imagePath, O_RDONLY | O_CLOEXEC );

    if ( fd >= 0 ) {
        dup3( fd, image, O_CLOEXEC );
        close( fd );
    }
    if ( layer ) {
        Layer_OpenAgain( layer );
    }
}

unsigned Disc_ImageSize( void )
{
    return imageSize;
}

int Disc_ReadImage( unsigned at, void *to, unsigned size )
{
    unsigned there = at >= imageSize ? 0 : size < imageSize - at ? size : imageSize - at;

    memset( (char *)to + there, 0, size - there );
    return !there || ReadBytes( at, to, there );
}

static int ReadThrough( off_t at, void *data, int size )
{
    return layer ? Layer_Read( layer, at, data, size ) : ReadBytes( at, data, size );
}

static void ReadData( int sector, void *data )
{
    off_t   at = (off_t)sector * RAW_SECTOR_BYTES + RAW_DATA;
    int     tries;

    for ( tries = 0; !ReadThrough( at, data, SECTOR_BYTES ); tries++ ) {
        if ( tries == 0 ) {
            Log_Always( "sector %d of the disc image cannot be read: %s", sector, strerror( errno ) );
        }
        if ( tries == RETRIES ) {
            Port_Stop( "The disc image%s cannot be read any more:\n%s", layer ? " or a mod" : "", imagePath );
        }
        usleep( 100000 );
        OpenAgain();
    }
    if ( tries ) {
        Log_Always( "the disc image can be read again" );
    }
}

/* ===== The directory ===== */

static int Word( const unsigned char *p )
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned)p[3] << 24;
}

typedef struct {
    const layer_t   *through;
    unsigned        sectors;            // of the disc
    int             left;               // sectors of folders that may still be read
    discList_t      *to;
} directory_t;

static int IsOnDisc( const directory_t *of, int sector, int size )
{
    return sector >= 0 && size >= 0 && (unsigned)sector <= of->sectors && ( size + SECTOR_BYTES - 1u ) / SECTOR_BYTES <= of->sectors - sector;
}

// The files of a folder and of the folders in it. 0: something in it makes no sense, for a mod may have changed it. What does is in the list.
static int ReadDirectory( directory_t *of, int sector, int size, const char *path, int depth )
{
    unsigned char   data[SECTOR_BYTES];
    int             isRight = IsOnDisc( of, sector, size ) && depth <= DEEPEST;

    for ( ; isRight && size > 0; size -= SECTOR_BYTES, sector++ ) {
        int at = 0;

        if ( !of->left-- || !Layer_Read( of->through, sector * RAW_SECTOR_BYTES + RAW_DATA, data, SECTOR_BYTES ) ) {
            return 0;
        }
        while ( at < SECTOR_BYTES && data[at] ) {
            const unsigned char *entry = &data[at];
            discFile_t          *file = &of->to->files[of->to->count];
            int                 length, place, bytes;
            char                name[64];

            if ( at + 34 > SECTOR_BYTES || entry[0] < 34 || at + entry[0] > SECTOR_BYTES || entry[32] + 33 > entry[0] ) {
                return 0;
            }
            length = entry[32];
            at += entry[0];
            if ( length == 1 && entry[33] <= 1 ) {
                continue;               // the directory itself and the one above it
            }
            if ( snprintf( name, sizeof( name ), "%s\\%.*s", path, length, entry + 33 ) >= (int)sizeof( name ) ) {
                continue;
            }
            place = Word( entry + 2 );
            bytes = Word( entry + 10 );
            if ( entry[25] & 2 ) {
                isRight &= ReadDirectory( of, place, bytes, name, depth + 1 );
            } else if ( !IsOnDisc( of, place, bytes ) ) {
                isRight = 0;
            } else if ( of->to->count < MAX_FILES ) {
                strcpy( file->name, name );
                file->sector = place;
                file->size = bytes;
                file->record = sector * RAW_SECTOR_BYTES + RAW_DATA + ( entry - data );
                of->to->count++;
            }
        }
    }
    return isRight;
}

int Disc_List( const layer_t *through, unsigned sectors, discList_t *to )
{
    unsigned char   data[SECTOR_BYTES];
    directory_t     of = { through, sectors, DIRECTORY_MOST, to };

    memset( to, 0, sizeof( *to ) );
    return Layer_Read( through, ROOT_SECTOR * RAW_SECTOR_BYTES + RAW_DATA, data, SECTOR_BYTES ) && !memcmp( data + 1, "CD001", 5 )
           && ReadDirectory( &of, Word( data + 156 + 2 ), Word( data + 156 + 10 ), "", 0 );
}

const discList_t *Disc_Original( void )
{
    return &original;
}

void Disc_SetLayer( const layer_t *through, unsigned sectors )
{
    layer = through;
    if ( through ) {
        Disc_List( through, sectors, &list );
    } else {
        list = original;
    }
}

unsigned Disc_LayoutSum( const discList_t *of )
{
    unsigned    sum = 0;
    int         i;

    of = of ? of : &list;
    for ( i = 0; i < of->count; i++ ) {
        sum = Port_Sum( sum, of->files[i].name, strlen( of->files[i].name ) );
        sum = Port_Sum( sum, &of->files[i].sector, sizeof( of->files[i].sector ) );
    }
    return sum;
}

void Disc_Open( const char *path )
{
    unsigned char   data[SECTOR_BYTES];
    struct stat     st;
    int             sector, size;

    errno = 0;
    snprintf( imagePath, sizeof( imagePath ), "%s", path );
    image = open( path, O_RDONLY | O_CLOEXEC );
    if ( image < 0 || !ReadBytes( (off_t)ROOT_SECTOR * RAW_SECTOR_BYTES + RAW_DATA, data, SECTOR_BYTES ) ) {
        Port_Stop( "The disc image cannot be read: %s\n%s", image < 0 || errno ? strerror( errno ) : "it is too short", path );
    }
    if ( memcmp( data + 1, "CD001", 5 ) ) {
        Port_Stop( "This is no raw disc image (the .bin of a BIN/CUE, 2352 bytes a sector):\n%s", path );
    }
    fstat( image, &st );
    if ( st.st_size < (off_t)Word( data + 80 ) * RAW_SECTOR_BYTES ) {
        Port_Stop( "The disc image is not complete: %lld of %lld bytes. Is it still being copied?\n%s",
                   (long long)st.st_size, (long long)Word( data + 80 ) * RAW_SECTOR_BYTES, path );
    }
    imageSize = ( st.st_size < 0x7FFF0000 ? st.st_size : 0x7FFF0000 ) / RAW_SECTOR_BYTES * RAW_SECTOR_BYTES;
    if ( !Disc_List( NULL, imageSize / RAW_SECTOR_BYTES, &original ) ) {
        Log_Always( "the directory of the disc is not quite right" );
    }
    list = original;
    if ( !Disc_FindFile( GAME_FILE, &sector, &size ) ) {
        Port_Stop( "This disc is not the American release of Wild Arms (SCUS-94608):\n%s", path );
    }
    Log_Print( LOG_CD, "%s: %d files", path, list.count );
}

int Disc_FindFile( const char *name, int *sector, int *size )
{
    int i;

    for ( i = 0; i < list.count; i++ ) {
        if ( !strcmp( list.files[i].name, name ) ) {
            *sector = list.files[i].sector;
            *size = list.files[i].size;
            return 1;
        }
    }
    return 0;
}

const char *Disc_FileAt( int sector, int *first )
{
    int i;

    for ( i = 0; i < list.count; i++ ) {
        if ( sector >= list.files[i].sector && sector < list.files[i].sector + ( list.files[i].size + SECTOR_BYTES - 1 ) / SECTOR_BYTES ) {
            *first = list.files[i].sector;
            return list.files[i].name;
        }
    }
    *first = 0;
    return "?";
}

void Disc_ReadSector( int sector, void *data )
{
    ReadData( sector, data );
    Module_PatchSector( sector, data );
}

void Disc_ReadOriginal( int sector, void *data )
{
    ReadData( sector, data );
}

int Disc_ReadPart( const char *file, int offset, void *to, int size )
{
    unsigned char   data[SECTOR_BYTES];
    int             sector, whole, done, n;

    if ( !Disc_FindFile( file, &sector, &whole ) || offset < 0 || offset + size > whole ) {
        return 0;
    }
    for ( done = 0; done < size; done += n ) {
        int first = ( offset + done ) % SECTOR_BYTES;

        n = size - done < SECTOR_BYTES - first ? size - done : SECTOR_BYTES - first;
        ReadData( sector + ( offset + done ) / SECTOR_BYTES, data );
        memcpy( (char *)to + done, data + first, n );
    }
    return 1;
}

int Disc_ReadRaw( int sector, void *raw )
{
    static unsigned triedAt;

    if ( ReadThrough( (off_t)sector * RAW_SECTOR_BYTES, raw, RAW_SECTOR_BYTES ) ) {
        return 1;
    }
    if ( Clock_Microseconds() - triedAt > 1000000 ) {       // for the next sector; this one stays silent
        triedAt = Clock_Microseconds();
        OpenAgain();
    }
    return 0;
}

void Disc_ReadAhead( int sector, int count )
{
    posix_fadvise( image, (off_t)sector * RAW_SECTOR_BYTES, (off_t)count * RAW_SECTOR_BYTES, POSIX_FADV_WILLNEED );
}
