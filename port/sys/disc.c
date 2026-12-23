// disc.c -- the disc image: sectors and the ISO 9660 directory
//
// The image is the raw one a dump gives (2352 bytes a sector), because the streamed music needs the subheaders and the
// sound sectors, which hold more than the 2048 bytes a file has.
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include "port.h"

#define RAW_DATA            24          // sync, header and subheader before the data (mode 2)
#define ROOT_SECTOR         16          // the volume descriptor
#define MAX_FILES           128

typedef struct {
    char    name[64];                   // "\\DIR\\NAME.EXT;1"
    int     sector, size;
} discFile_t;

static FILE         *image;
static discFile_t   files[MAX_FILES];
static int          fileCount;

static void ReadData( int sector, void *data )
{
    if ( fseeko( image, (off_t)sector * RAW_SECTOR_BYTES + RAW_DATA, SEEK_SET )
         || fread( data, SECTOR_BYTES, 1, image ) != 1 ) {
        Port_Stop( "cannot read sector %d of the disc image", sector );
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
    unsigned char data[SECTOR_BYTES];

    image = fopen( path, "rb" );
    if ( !image ) {
        Port_Stop( "cannot open the disc image \"%s\" (--disc=PATH; the .bin of a BIN/CUE dump)", path );
    }
    ReadData( ROOT_SECTOR, data );
    if ( memcmp( data + 1, "CD001", 5 ) ) {
        Port_Stop( "\"%s\" is no raw (2352 bytes a sector) disc image", path );
    }
    ReadDirectory( Word( data + 156 + 2 ), Word( data + 156 + 10 ), "" );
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

int Disc_ReadRaw( int sector, void *raw )
{
    return pread( fileno( image ), raw, RAW_SECTOR_BYTES, (off_t)sector * RAW_SECTOR_BYTES ) == RAW_SECTOR_BYTES;
}

void Disc_ReadAhead( int sector, int count )
{
    posix_fadvise( fileno( image ), (off_t)sector * RAW_SECTOR_BYTES, (off_t)count * RAW_SECTOR_BYTES, POSIX_FADV_WILLNEED );
}
