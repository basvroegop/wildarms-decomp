// modimage.c -- the disc images of other games that mods take music from: where they are, and what is packed
//
// A mod says which disc it wants by the file that this one starts (port/MODDING.md). The player puts the image into the mod's folder or .zip, or into the folder
// of the mods, by itself or in a .zip of its own. It may have any name, so every file that is large enough is looked at: for a disc's name in its
// 17th sector, and for what SYSTEM.CNF says. What was found is kept as long as the file stays the same.
//
// An image that is packed in a .zip can only be read from its beginning on, and has 500 MB or more. So the files that the mod's pieces lie in are written to
// the cache, all of them in one way through it, in the order in which they lie on the disc. That folder can be deleted at any time.
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"
#include "modfiles.h"
#include "modimage.h"
#include "mods.h"
#include "../include/state.h"

#define SMALLEST        ( 20 * 2048 )
#define SMALLEST_LOOSE  ( 1 << 20 )             // in the folder of the mods: no text or patch is opened for this
#define MOST_SEEN       512
#define MOST_NAMES      16                      // of files that are in use at a time
#define FILE_BYTES      2048                    // of a sector
#define AT_ONCE         0x40000

/* ===== Which file is an image ===== */

typedef struct {
    char        *path;
    unsigned    stamp;
    char        boot[32];                       // "": it is no image of a disc of the console
} seen_t;

static seen_t   seen[MOST_SEEN];
static int      seenCount;
STATE_OUT( "what is known of files in the folder of the mods", seen, seenCount );

// Of the file itself, or of the zip that it is in.
static unsigned StampOf( const char *path )
{
    char    outer[PATH_MAX];
    size_t  length;

    if ( ModPath_Is( path ) == PATH_FILE && !access( path, F_OK ) ) {
        return ModFile_Stamp( path, 0, 0 );
    }
    snprintf( outer, sizeof( outer ), "%s", path );
    for ( length = strlen( outer ); length && access( outer, F_OK ); outer[length] = 0 ) {
        while ( length && outer[--length] != '/' ) {
        }
    }
    return ModFile_Stamp( outer, 0, 0 );
}

static const char *BootOf( const char *path )
{
    unsigned    stamp = StampOf( path );
    char        why[100];
    otherDisc_t *disc;
    seen_t      *to;
    int         i;

    for ( i = 0; i < seenCount && strcmp( seen[i].path, path ); i++ ) {
    }
    if ( i < seenCount && seen[i].stamp == stamp ) {
        return seen[i].boot;
    }
    i = i == MOST_SEEN ? 0 : i;
    to = &seen[i];
    if ( i == seenCount ) {
        seenCount++;
    } else {
        free( to->path );
    }
    to->path = strdup( path );
    to->stamp = stamp;
    *to->boot = 0;
    disc = OtherImage_Open( path, why, sizeof( why ) );
    if ( disc && !OtherDisc_Boot( disc, to->boot, sizeof( to->boot ) ) ) {
        *to->boot = 0;
    }
    OtherImage_Close( disc );
    if ( *to->boot ) {
        Log_Always( "mods: %s is a disc that starts %s", path, to->boot );
    }
    return to->boot;
}

// boot: NULL: any. depth: folders in it that are looked at too.
static int LookIn( const char *folder, const char *boot, int depth, unsigned smallest, char *to )
{
    found_t *list;
    int     count = Folder_List( folder, &list ), i, found = 0;

    for ( i = 0; i < count && !found; i++ ) {
        int isZip = ModPath_Is( list[i].path ) == PATH_ZIP;

        if ( list[i].isFolder || isZip ) {
            found = depth && LookIn( list[i].path, boot, depth - 1, smallest, to );
        } else if ( ModFile_Size( list[i].path ) >= smallest ) {
            const char *starts = BootOf( list[i].path );

            found = *starts && ( !boot || !strcasecmp( starts, boot ) );
            if ( found ) {
                snprintf( to, PATH_MAX, "%s", list[i].path );
            }
        }
    }
    free( list );
    return found;
}

int ModImage_IsIn( const char *path )
{
    char found[PATH_MAX];

    return LookIn( path, NULL, 1, SMALLEST_LOOSE, found );
}

int ModImage_Find( const char *boot, const char *mod, char *to )
{
    return LookIn( mod, boot, 2, SMALLEST, to ) || ( *Mods_Folder() && LookIn( Mods_Folder(), boot, 2, SMALLEST_LOOSE, to ) );
}

unsigned ModImage_Sum( const char *path )
{
    const char          *leaf = strrchr( path, '/' ) ? strrchr( path, '/' ) + 1 : path;
    const zipEntry_t    *entry;
    zip_t               *zip = ModFile_OpenZip( path, &entry );

    if ( zip ) {                                // whatever else is in the zip may change
        unsigned sum = Port_Sum( entry->sum, &entry->size, sizeof( entry->size ) );

        Zip_Close( zip );
        return sum;
    }
    return Port_Sum( StampOf( path ), leaf, strlen( leaf ) );
}

/* ===== The files of a packed one, in the cache ===== */

typedef struct {
    otherDisc_t disc;                           // first
    char        folder[PATH_MAX];
    char        names[MOST_NAMES][128];         // of files on the disc: "file" is the number of one, going round
    int         found;
    char        opened[PATH_MAX];
    FILE        *file;
} unpacked_t;

// "disc-1234ABCD/STG_STGMAP.BIN"; with raw sectors "...raw".
static void NameOf( const char *folder, const char *name, int isRaw, char *to )
{
    size_t  at = snprintf( to, PATH_MAX, "%s/", folder );

    for ( ; *name && at < PATH_MAX - 8; name++ ) {
        int letter = *name >= 'a' && *name <= 'z' ? *name - 'a' + 'A' : *name;

        to[at++] = ( letter >= 'A' && letter <= 'Z' ) || ( letter >= '0' && letter <= '9' ) || letter == '.' ? letter : '_';
    }
    strcpy( to + at, isRaw ? ".raw" : "" );
}

static int GoTo( unpacked_t *of, int file, int isRaw )
{
    char path[PATH_MAX];

    if ( file < 0 || file >= MOST_NAMES ) {
        return 0;
    }
    NameOf( of->folder, of->names[file], isRaw, path );
    if ( of->file && !strcmp( of->opened, path ) ) {
        return 1;
    }
    if ( of->file ) {
        fclose( of->file );
    }
    strcpy( of->opened, path );
    of->file = fopen( path, "rb" );
    return of->file != NULL;
}

static int FindUnpacked( otherDisc_t *disc, const char *name, int *file, int *size )
{
    unpacked_t  *of = (unpacked_t *)disc;
    char        path[PATH_MAX];
    struct stat st;
    int         isRaw;

    for ( isRaw = 0; isRaw < 2; isRaw++ ) {
        NameOf( of->folder, name, isRaw, path );
        if ( !stat( path, &st ) && st.st_size > 0 && st.st_size < 0x7FFFFFFF ) {
            *file = of->found++ % MOST_NAMES;
            snprintf( of->names[*file], sizeof( of->names[0] ), "%s", name );
            *size = isRaw ? st.st_size / RAW_SECTOR_BYTES * FILE_BYTES : st.st_size;
            return 1;
        }
    }
    return 0;
}

static int ReadUnpacked( otherDisc_t *disc, int file, unsigned at, void *to, unsigned size )
{
    unpacked_t *of = (unpacked_t *)disc;

    return GoTo( of, file, 0 ) && at < 0x7FFFFFFF && !fseek( of->file, at, SEEK_SET ) && fread( to, 1, size, of->file ) == size;
}

static int ReadRawUnpacked( otherDisc_t *disc, int file, int sector, void *to, int count )
{
    unpacked_t *of = (unpacked_t *)disc;

    return GoTo( of, file, 1 ) && sector >= 0 && sector < 0x7FFFFFFF / RAW_SECTOR_BYTES && !fseek( of->file, (long)sector * RAW_SECTOR_BYTES, SEEK_SET )
           && fread( to, RAW_SECTOR_BYTES, count, of->file ) == (size_t)count;
}

typedef struct {
    const imageNeed_t   *need;
    int                 file, size;
} place_t;

static int ComparePlaces( const void *a, const void *b )
{
    const place_t *one = a, *other = b;

    return one->file != other->file ? one->file - other->file : one->need->isRaw - other->need->isRaw;
}

// 0, and why. What is there in the end is whole: it gets its name last.
static int CopyFile( otherDisc_t *from, const place_t *of, const char *to, char *buffer, volatile int *percent, const volatile int *stop, char *why, int whySize )
{
    char    path[PATH_MAX + 8];
    FILE    *file;
    int     at = 0, all = of->size, step = AT_ONCE, done = 1;

    if ( of->need->isRaw ) {
        all = ( all + FILE_BYTES - 1 ) / FILE_BYTES;
        step = AT_ONCE / RAW_SECTOR_BYTES;
    }
    snprintf( path, sizeof( path ), "%s.part", to );
    file = fopen( path, "wb" );
    while ( file && done && at < all && !*stop ) {
        int n = all - at < step ? all - at : step;

        if ( !( of->need->isRaw ? from->readRaw( from, of->file, at, buffer, n ) : from->read( from, of->file, at, buffer, n ) ) ) {
            snprintf( why, whySize, "%.40s cannot be read from the disc image: is it whole?", of->need->file );
            fclose( file );
            unlink( path );
            return 0;
        }
        done = fwrite( buffer, of->need->isRaw ? RAW_SECTOR_BYTES : 1, n, file ) == (size_t)n;
        at += n;
        *percent = OtherImage_Progress( from );
    }
    if ( file ) {
        done = !fclose( file ) && done;
    }
    if ( !file || !done || *stop || rename( path, to ) ) {
        snprintf( why, whySize, "%.60s cannot be written: %s", to, strerror( errno ) );
        unlink( path );
        return 0;
    }
    return 1;
}

static int Unpack( otherDisc_t *from, const char *folder, const imageNeed_t *needs, int count, volatile int *percent, const volatile int *stop, char *why, int size )
{
    place_t *places = calloc( count + 1, sizeof( *places ) );
    char    *buffer = malloc( AT_ONCE ), path[PATH_MAX];
    int     found = 0, done = 1, i;
    struct stat st;

    if ( !places || !buffer ) {
        snprintf( why, size, "there is no memory" );
        free( places );
        free( buffer );
        return 0;
    }
    for ( i = 0; i < count; i++ ) {
        place_t *to = &places[found];

        // one that the disc does not have is a mistake of the mod, and costs only its own piece
        if ( !from->find( from, needs[i].file, &to->file, &to->size ) || to->size <= 0 ) {
            continue;
        }
        to->need = &needs[i];
        NameOf( folder, needs[i].file, needs[i].isRaw, path );
        found += stat( path, &st ) || st.st_size != ( needs[i].isRaw ? ( to->size + FILE_BYTES - 1LL ) / FILE_BYTES * RAW_SECTOR_BYTES : to->size );
    }
    qsort( places, found, sizeof( *places ), ComparePlaces );
    NameOf( folder, "x", 0, path );
    Package_MakeFolders( path );
    for ( i = 0; i < found && done; i++ ) {
        NameOf( folder, places[i].need->file, places[i].need->isRaw, path );
        done = CopyFile( from, &places[i], path, buffer, percent, stop, why, size );
        if ( done ) {
            Log_Always( "mods: %s of the packed disc image is in the cache", places[i].need->file );
        }
    }
    free( places );
    free( buffer );
    return done;
}

otherDisc_t *ModImage_Open( const char *path, const char *cache, const imageNeed_t *needs, int count, volatile int *percent, const volatile int *stop,
                            char *why, int size )
{
    otherDisc_t *disc = OtherImage_Open( path, why, size );
    unpacked_t  *of;
    int         done;

    if ( !disc || !OtherImage_IsPacked( disc ) ) {
        return disc;
    }
    of = calloc( 1, sizeof( *of ) );
    if ( !of ) {
        snprintf( why, size, "there is no memory" );
        OtherImage_Close( disc );
        return NULL;
    }
    of->disc = (otherDisc_t){ FindUnpacked, ReadUnpacked, ReadRawUnpacked };
    snprintf( of->folder, sizeof( of->folder ), "%s/disc-%08X", cache, ModImage_Sum( path ) );
    *percent = 0;
    done = Unpack( disc, of->folder, needs, count, percent, stop, why, size );
    *percent = -1;
    OtherImage_Close( disc );
    if ( !done ) {
        ModImage_Close( &of->disc );
        return NULL;
    }
    return &of->disc;
}

void ModImage_Close( otherDisc_t *disc )
{
    unpacked_t *of = (unpacked_t *)disc;

    if ( !disc || disc->find != FindUnpacked ) {
        OtherImage_Close( disc );
        return;
    }
    if ( of->file ) {
        fclose( of->file );
    }
    free( of );
}
