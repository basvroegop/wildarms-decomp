// disc.c -- the disc image: sectors and the ISO 9660 directory
//
// The image is the raw one a dump gives (2352 bytes a sector), because the streamed music needs the subheaders and the
// sound sectors, which hold more than the 2048 bytes a file has.
//
// The image may lie on a memory card or a drive that is away for a moment after the machine has slept, so a read that fails
// is tried again for some seconds, with the file opened anew.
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
#include "../include/mapview.h"

#define RAW_DATA            24          // sync, header and subheader before the data (mode 2)
#define ROOT_SECTOR         16          // the volume descriptor
#define MAX_FILES           128
#define RETRIES             100         // a tenth of a second each
#define GAME_FILE           "\\EXE\\SCUS_946.08;1"    // only the American release has it

typedef struct {
    char    name[64];                   // "\\DIR\\NAME.EXT;1"
    int     sector, size;
} discFile_t;

static int          image = -1;
static char         imagePath[PATH_MAX];
static discFile_t   files[MAX_FILES];
static int          fileCount;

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
}

static void ReadData( int sector, void *data )
{
    off_t   at = (off_t)sector * RAW_SECTOR_BYTES + RAW_DATA;
    int     tries;

    for ( tries = 0; !ReadBytes( at, data, SECTOR_BYTES ); tries++ ) {
        if ( tries == 0 ) {
            Log_Always( "sector %d of the disc image cannot be read: %s", sector, strerror( errno ) );
        }
        if ( tries == RETRIES ) {
            Port_Stop( "The disc image cannot be read any more:\n%s", imagePath );
        }
        usleep( 100000 );
        OpenAgain();
    }
    if ( tries ) {
        Log_Always( "the disc image can be read again" );
    }
}

static int Word( const unsigned char *p )
{
    return p[0] | p[1] << 8 | p[2] << 16 | p[3] << 24;
}

// the files of a directory and of the directories in it
static void ReadDirectory( int sector, int size, const char *path )
{
    unsigned char data[SECTOR_BYTES];

    for ( ; size > 0; size -= SECTOR_BYTES, sector++ ) {
        int at = 0;

        ReadData( sector, data );
        while ( at < SECTOR_BYTES && data[at] ) {
            const unsigned char *entry = &data[at];
            int                 length = entry[32];
            char                name[64];

            at += entry[0];
            if ( length == 1 && entry[33] <= 1 ) {
                continue;               // the directory itself and the one above it
            }
            if ( snprintf( name, sizeof( name ), "%s\\%.*s", path, length, entry + 33 ) >= (int)sizeof( name ) ) {
                continue;
            }
            if ( entry[25] & 2 ) {
                ReadDirectory( Word( entry + 2 ), Word( entry + 10 ), name );
            } else if ( fileCount < MAX_FILES ) {
                strcpy( files[fileCount].name, name );
                files[fileCount].sector = Word( entry + 2 );
                files[fileCount].size = Word( entry + 10 );
                fileCount++;
            }
        }
    }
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
    ReadDirectory( Word( data + 156 + 2 ), Word( data + 156 + 10 ), "" );
    if ( !Disc_FindFile( GAME_FILE, &sector, &size ) ) {
        Port_Stop( "This disc is not the American release of Wild Arms (SCUS-94608):\n%s", path );
    }
    Log_Print( LOG_CD, "%s: %d files", path, fileCount );
}

int Disc_FindFile( const char *name, int *sector, int *size )
{
    int i;

    for ( i = 0; i < fileCount; i++ ) {
        if ( !strcmp( files[i].name, name ) ) {
            *sector = files[i].sector;
            *size = files[i].size;
            return 1;
        }
    }
    return 0;
}

const char *Disc_FileAt( int sector, int *first )
{
    int i;

    for ( i = 0; i < fileCount; i++ ) {
        if ( sector >= files[i].sector && sector < files[i].sector + ( files[i].size + SECTOR_BYTES - 1 ) / SECTOR_BYTES ) {
            *first = files[i].sector;
            return files[i].name;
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

    if ( ReadBytes( (off_t)sector * RAW_SECTOR_BYTES, raw, RAW_SECTOR_BYTES ) ) {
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
