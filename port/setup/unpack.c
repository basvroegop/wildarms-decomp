// unpack.c -- unpacks the archives of a download: tar, packed with xz (port/sys/unxz.c, which the game has for mods)
//
// The archives are our own (setup.mk): plain files, folders and links, in the form "ustar". Still nothing in one can lead out of the folder.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../sys/layer.h"
#include "parts.h"

#define DICTIONARY      ( 64 << 20 )            // as far as "xz -9" looks back
#define ENOUGH          ( 32 << 20 )            // more than that before what is done with goes: moving it costs time
#define BLOCK           512
#define MB              1048576

typedef struct {
    build_t         *build;
    const char      *folder, *game;             // what is in "game/" goes to the second
    unsigned char   head[BLOCK];
    int             headSize;
    char            path[PATH_MOST];
    file_t          *file;                      // the one that is being written
    long long       left, padding;              // of its bytes; and of the block behind them
    int             isAtEnd;
} tar_t;

static long long Number( const unsigned char *text, int size )
{
    long long number = 0;

    for ( ; size && *text; text++, size-- ) {
        if ( *text >= '0' && *text <= '7' ) {
            number = number * 8 + *text - '0';
        }
    }
    return number;
}

// One of the archive's names is in two parts. It may not go up, nor begin anywhere else.
static int TakePath( tar_t *tar )
{
    char        whole[260], *name = whole;
    const char  *at;

    snprintf( whole, sizeof( whole ), "%.155s%s%.100s", tar->head[345] ? (char *)&tar->head[345] : "", tar->head[345] ? "/" : "", (char *)tar->head );
    while ( !strncmp( name, "./", 2 ) ) {
        name += 2;
    }
    for ( at = name; at; at = strchr( at, '/' ) ) {
        at += *at == '/';
        if ( !strncmp( at, "..", 2 ) && ( !at[2] || at[2] == '/' ) ) {
            return 0;
        }
    }
    if ( !*name ) {                                     // "./", the folder itself
        return snprintf( tar->path, sizeof( tar->path ), "%s", tar->folder ) < (int)sizeof( tar->path );
    }
    if ( *name == '/' || strpbrk( name, ":\\" ) ) {
        return 0;
    }
    if ( name[strlen( name ) - 1] == '/' ) {
        name[strlen( name ) - 1] = 0;
    }
    if ( !strncmp( name, "game/", 5 ) ) {
        return snprintf( tar->path, sizeof( tar->path ), "%s/%s", tar->game, name + 5 ) < (int)sizeof( tar->path );
    }
    return snprintf( tar->path, sizeof( tar->path ), "%s/%s", tar->folder, name ) < (int)sizeof( tar->path );
}

static int TakeHead( tar_t *tar )
{
    int         i, sum = 0;
    char        link[101], kind = tar->head[156];
    static const char damaged[] = "The download is damaged. Please load it once more.";

    if ( !*tar->head ) {
        tar->isAtEnd = 1;
        return 1;
    }
    for ( i = 0; i < BLOCK; i++ ) {
        sum += i >= 148 && i < 156 ? ' ' : tar->head[i];
    }
    if ( sum != Number( &tar->head[148], 8 ) || !TakePath( tar ) ) {
        return Build_Fail( tar->build, damaged );
    }
    switch ( kind ) {
    case '0':
        tar->left = Number( &tar->head[124], 12 );
        tar->padding = -tar->left & ( BLOCK - 1 );
        tar->file = System_Open( tar->path, 1, Number( &tar->head[100], 8 ) & 0100 );
        if ( !tar->file && System_WhyKind() == WHY_MISSING ) {              // an archive need not name its folders
            *strrchr( tar->path, '/' ) = 0;
            System_MakeFolders( tar->path );
            TakePath( tar );
            tar->file = System_Open( tar->path, 1, Number( &tar->head[100], 8 ) & 0100 );
        }
        return tar->file || Build_FailFile( tar->build, "cannot be written", tar->path );
    case '5':
        return System_MakeFolders( tar->path ) || Build_FailFile( tar->build, "cannot be made", tar->path );
    case '2':
        snprintf( link, sizeof( link ), "%.100s", (char *)&tar->head[157] );
        if ( *link == '/' || strstr( link, ".." ) ) {
            return Build_Fail( tar->build, damaged );
        }
        return System_MakeLink( tar->path, link ) || Build_FailFile( tar->build, "cannot be made", tar->path );
    default:
        return Build_Fail( tar->build, damaged );
    }
}

static int CloseFile( tar_t *tar )
{
    file_t *file = tar->file;

    tar->file = NULL;
    return System_Close( file ) || Build_FailFile( tar->build, "cannot be written", tar->path );
}

static int Take( tar_t *tar, const unsigned char *bytes, int size )
{
    while ( size && !tar->isAtEnd ) {
        int n;

        if ( tar->file ) {
            n = tar->left < size ? tar->left : size;
            if ( n && !System_Write( tar->file, bytes, n ) ) {
                Build_FailFile( tar->build, "cannot be written", tar->path );
                return 0;
            }
            tar->left -= n;
            if ( !tar->left && !CloseFile( tar ) ) {
                return 0;
            }
        } else if ( tar->padding ) {
            n = tar->padding < size ? tar->padding : size;
            tar->padding -= n;
        } else {
            n = BLOCK - tar->headSize < size ? BLOCK - tar->headSize : size;
            memcpy( tar->head + tar->headSize, bytes, n );
            tar->headSize += n;
            if ( tar->headSize == BLOCK ) {
                tar->headSize = 0;
                if ( !TakeHead( tar ) || ( tar->file && !tar->left && !CloseFile( tar ) ) ) {
                    return 0;
                }
            }
        }
        bytes += n;
        size -= n;
    }
    return 1;
}

int Unpack( build_t *build, const char *archive, const char *folder, const char *game, int before, int whole )
{
    tar_t           tar = { .build = build, .folder = folder, .game = game };
    long long       size = 0;
    file_t          *file;
    unsigned char   *packed;
    int             good = 0, n = 0;
    unsigned        have;
    unxz_t          *of;

    if ( System_Look( archive, &size ) != THERE_FILE || size > 0x40000000 || !( file = System_Open( archive, 0, 0 ) ) ) {
        return Build_FailFile( build, "cannot be read", archive );
    }
    packed = malloc( size );
    if ( !packed || System_Read( file, packed, size ) != size ) {
        System_Close( file );
        free( packed );
        return Build_FailFile( build, "cannot be read", archive );
    }
    System_Close( file );

    of = Unxz_Open();
    {
        const unsigned char *at = packed, *end = packed + size;

        while ( !Build_IsStopped( build ) && ( n = Unxz_Next( of, &at, end ) ) > 0 && ( Unxz_Bytes( of, &have ), Take( &tar, Unxz_Bytes( of, &have ) + have - n, n ) ) ) {
            if ( have > DICTIONARY + ENOUGH ) {
                Unxz_Forget( of, DICTIONARY );
            }
            Build_Count( build, before + ( at - packed ) / MB, whole );
        }
    }
    if ( n < 0 || ( !n && !tar.isAtEnd ) ) {
        Build_Fail( build, "The download is damaged, or there is too little memory. Please close other programs and try again; if that does not help, load it once more." );
    } else {
        good = !n && !Build_IsStopped( build );
    }
    if ( tar.file ) {
        System_Close( tar.file );
    }
    Unxz_Close( of, 0 );
    free( packed );
    return good;
}
