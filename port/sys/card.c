// card.c -- the two memory cards: an image file of 128 KB each, as the console's cards hold it and as emulators keep it
//
// The whole image is in memory. A change writes a new file next to the old one and then puts it in its place, so that a
// crash or a full disk halfway leaves the old card as it was. A file that another program changed counts as a new card
// put into the slot, which the game notices and reads again.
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

static struct {
    char            path[PATH_MAX];
    int             chosen;             // --cardN was given
    int             none;               // the slot stays empty
    int             present;            // the image is in memory
    int             isNew;              // not written to since it was put in the slot
    struct stat     seen;               // the file when it was last read or written
    unsigned char   data[CARD_SECTORS * CARD_SECTOR_BYTES];
} cards[2];

int Card_Choose( int slot, const char *path )
{
    if ( !*path || strlen( path ) >= PATH_MAX - 8 ) {
        return 0;
    }
    cards[slot].chosen = 1;
    cards[slot].none = !strcmp( path, "none" );
    strcpy( cards[slot].path, path );
    return 1;
}

/* ===== The files ===== */

// Makes the folders a file is in.
static void MakeFolders( const char *path )
{
    char    folder[PATH_MAX];
    char    *p;

    strcpy( folder, path );
    for ( p = folder + 1; *p; p++ ) {
        if ( *p == '/' ) {
            *p = 0;
            mkdir( folder, 0755 );
            *p = '/';
        }
    }
}

static int WriteAll( int fd, const unsigned char *data, size_t size )
{
    while ( size ) {
        ssize_t n = write( fd, data, size );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n <= 0 ) {
            return 0;
        }
        data += n;
        size -= n;
    }
    return 1;
}

// Replaces the file of a card by what is in memory; 0 when the disk refuses, and then the old file is still there.
static int SaveImage( int slot )
{
    char        target[PATH_MAX], temp[PATH_MAX + 8], *slash;
    struct stat before;
    int         fd, done;

    // a link stays a link: the file it points to is replaced
    if ( !realpath( cards[slot].path, target ) ) {
        strcpy( target, cards[slot].path );
    }
    snprintf( temp, sizeof( temp ), "%s.tmp", target );
    fd = open( temp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600 );
    if ( fd < 0 ) {
        Log_Always( "memory card %d: %s: %s", slot + 1, temp, strerror( errno ) );
        return 0;
    }
    fchmod( fd, stat( target, &before ) ? 0644 : before.st_mode & 0777 );
    done = WriteAll( fd, cards[slot].data, sizeof( cards[slot].data ) ) && !fsync( fd );
    done = !close( fd ) && done;
    if ( !done || rename( temp, target ) ) {
        Log_Always( "memory card %d: %s: %s", slot + 1, target, strerror( errno ) );
        unlink( temp );
        return 0;
    }
    stat( target, &cards[slot].seen );
    // the folder too, or the new name may be lost when the power fails
    slash = strrchr( target, '/' );
    if ( slash ) {
        slash[slash == target] = 0;
    }
    fd = open( slash ? target : ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC );
    if ( fd >= 0 ) {
        fsync( fd );
        close( fd );
    }
    return 1;
}

static int LoadImage( int slot )
{
    int     fd = open( cards[slot].path, O_RDONLY | O_CLOEXEC );
    size_t  have = 0;

    if ( fd < 0 ) {
        return 0;
    }
    fstat( fd, &cards[slot].seen );
    if ( S_ISREG( cards[slot].seen.st_mode ) && cards[slot].seen.st_size == sizeof( cards[slot].data ) ) {
        while ( have < sizeof( cards[slot].data ) ) {
            ssize_t n = read( fd, cards[slot].data + have, sizeof( cards[slot].data ) - have );

            if ( n < 0 && errno == EINTR ) {
                continue;
            }
            if ( n <= 0 ) {
                break;
            }
            have += n;
        }
    }
    close( fd );
    return have == sizeof( cards[slot].data );
}

// Finds out what is in the slots: called again and again by the game's own look at the cards.
static void Refresh( int slot )
{
    struct stat now;

    if ( cards[slot].none ) {
        return;
    }
    if ( stat( cards[slot].path, &now ) ) {
        if ( cards[slot].present ) {
            Log_Always( "memory card %d is gone: %s", slot + 1, cards[slot].path );
            cards[slot].present = 0;
            memset( &cards[slot].seen, 0, sizeof( cards[slot].seen ) );
        }
        return;
    }
    if ( now.st_ino == cards[slot].seen.st_ino && now.st_size == cards[slot].seen.st_size
         && now.st_mtim.tv_sec == cards[slot].seen.st_mtim.tv_sec
         && now.st_mtim.tv_nsec == cards[slot].seen.st_mtim.tv_nsec ) {
        return;
    }
    cards[slot].present = LoadImage( slot );
    cards[slot].isNew = 1;
    if ( cards[slot].present ) {
        Log_Print( LOG_CARD, "card %d: %s", slot + 1, cards[slot].path );
    } else {
        Log_Always( "memory card %d: %s is not an image of %u bytes", slot + 1, cards[slot].path,
                    (unsigned)sizeof( cards[slot].data ) );
    }
}

// The cards that were not named: $XDG_DATA_HOME/wildarms/card1.mcd and card2.mcd, made when they are not there yet.
void Card_Init( void (*format)( int slot ) )
{
    static int  done;
    int         slot;

    if ( done ) {
        return;                         // the next program starts the cards again
    }
    done = 1;
    for ( slot = 0; slot < 2; slot++ ) {
        if ( !cards[slot].chosen ) {
            const char *data = getenv( "XDG_DATA_HOME" ), *home = getenv( "HOME" );

            if ( data && *data == '/' ) {
                snprintf( cards[slot].path, PATH_MAX - 8, "%s/wildarms/card%d.mcd", data, slot + 1 );
            } else {
                snprintf( cards[slot].path, PATH_MAX - 8, "%s/.local/share/wildarms/card%d.mcd", home ? home : ".",
                          slot + 1 );
            }
        }
        if ( !cards[slot].none && access( cards[slot].path, F_OK ) && errno == ENOENT ) {
            MakeFolders( cards[slot].path );
            cards[slot].present = 1;
            cards[slot].isNew = 1;
            format( slot );             // writes the file
            Log_Print( LOG_CARD, "card %d: a new one, %s", slot + 1, cards[slot].path );
        }
    }
}

/* ===== Sectors ===== */

cardState_t Card_State( int slot )
{
    Refresh( slot );
    return !cards[slot].present ? CARD_ABSENT : cards[slot].isNew ? CARD_IS_NEW : CARD_PRESENT;
}

void Card_ClearNew( int slot )
{
    cards[slot].isNew = 0;
}

int Card_Read( int slot, int sector, int count, void *data )
{
    if ( !cards[slot].present || sector < 0 || count < 0 || sector + count > CARD_SECTORS ) {
        return 0;
    }
    memcpy( data, cards[slot].data + sector * CARD_SECTOR_BYTES, count * CARD_SECTOR_BYTES );
    return 1;
}

int Card_Write( int slot, int sector, int count, const void *data )
{
    unsigned char   *to = cards[slot].data + sector * CARD_SECTOR_BYTES;
    unsigned char   before[CARD_SECTOR_BYTES * 64];
    size_t          size = count * CARD_SECTOR_BYTES;

    if ( !cards[slot].present || sector < 0 || count < 0 || count > 64 || sector + count > CARD_SECTORS ) {
        return 0;
    }
    memcpy( before, to, size );
    memcpy( to, data, size );
    if ( !SaveImage( slot ) ) {
        memcpy( to, before, size );     // memory and file stay the same
        return 0;
    }
    return 1;
}
