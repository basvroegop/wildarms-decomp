// card.c -- the two memory cards: an image file of 128 KB each, as the console's cards hold it and as emulators keep it
//
// The whole image is in memory, and what the game writes goes there first. The file changes only when the game is through
// with something (libcard.c says when): a save over an older one is an erasing, a new file, two writes and a renaming, a
// sixth of a second in all, and a program that ends in the middle of that leaves the older save as it was. A new
// file is written beside the old one, brought to the disk and then put in its place, so there is never half a card.
//
// The file belongs to more than this program. One that somebody else has changed counts as a new card put into the slot,
// which the game notices and reads again; what is in memory is never written over it. A file that is no card is left
// alone and the slot is empty.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"

#define CARD_BYTES      ( CARD_SECTORS * CARD_SECTOR_BYTES )
#define SOON            30              // vertical blanks: longer than the game waits between two steps of a save

static struct {
    char            path[PATH_MAX];
    int             chosen;             // --cardN was given
    int             none;               // the slot stays empty
    int             present;            // the image is in memory
    int             isNew;              // not written to since it was put in the slot
    int             changed;            // memory holds something the file does not
    int             writeAt;            // the vertical blank to write that at, 0: not by itself
    struct stat     seen;               // the file when it was last read or written
    unsigned char   data[CARD_BYTES];
    unsigned char   filed[CARD_BYTES];  // what the file holds
} cards[2];

int Card_Choose( int slot, const char *path )
{
    if ( !*path || strlen( path ) >= PATH_MAX - 40 ) {
        return 0;
    }
    cards[slot].chosen = 1;
    cards[slot].none = !strcmp( path, "none" );
    strcpy( cards[slot].path, path );
    return 1;
}

/* ===== The files ===== */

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

static int SameFile( const struct stat *a, const struct stat *b )
{
    return a->st_ino == b->st_ino && a->st_size == b->st_size && a->st_mtim.tv_sec == b->st_mtim.tv_sec
           && a->st_mtim.tv_nsec == b->st_mtim.tv_nsec;
}

// The file a path leads to, through links, so that a link stays a link; and the folder it is in, opened.
static int OpenFolder( const char *path, char *target )
{
    char    folder[PATH_MAX], *slash;

    if ( !realpath( path, target ) ) {
        strcpy( target, path );
    }
    strcpy( folder, target );
    slash = strrchr( folder, '/' );
    if ( slash ) {
        slash[slash == folder] = 0;
    }
    return open( slash ? folder : ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC );
}

// Writes a card's memory to the disk beside its file and puts it in its place. With the folder locked: another copy of
// this program does the same, and whoever comes second finds that the file has changed. 0 when nothing was written.
static int SaveImage( int slot )
{
    static const struct stat    absent;
    char                        target[PATH_MAX], temp[PATH_MAX + 8];
    struct stat                 now = absent;
    int                         fd, done = 0, folder = OpenFolder( cards[slot].path, target );

    if ( folder >= 0 ) {
        flock( folder, LOCK_EX );               // where a file system has no locks it goes without
    }
    if ( stat( target, &now ) && errno != ENOENT ) {
        Log_Always( "memory card %d: %s: %s", slot + 1, target, strerror( errno ) );
    } else if ( !SameFile( &now, &cards[slot].seen ) ) {
        Log_Always( "memory card %d: another program has changed %s, so it is not written", slot + 1, target );
    } else {
        snprintf( temp, sizeof( temp ), "%s.tmp", target );
        fd = open( temp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600 );
        if ( fd >= 0 ) {
            fchmod( fd, now.st_mode ? now.st_mode & 0777 : 0644 );
            done = WriteAll( fd, cards[slot].data, CARD_BYTES ) && !fsync( fd );
            done = !close( fd ) && done && !rename( temp, target );
        }
        if ( !done ) {
            Log_Always( "memory card %d: %s: %s", slot + 1, target, strerror( errno ) );
            unlink( temp );
        } else {
            stat( target, &cards[slot].seen );
            if ( folder >= 0 ) {
                fsync( folder );                // or the new name may be lost when the power fails
            }
        }
    }
    if ( folder >= 0 ) {
        close( folder );                        // and with it the lock
    }
    return done;
}

static int LoadImage( int slot )
{
    int     fd = open( cards[slot].path, O_RDONLY | O_NONBLOCK | O_CLOEXEC );
    size_t  have = 0;

    if ( fd < 0 ) {
        return 0;
    }
    fstat( fd, &cards[slot].seen );
    if ( S_ISREG( cards[slot].seen.st_mode ) && cards[slot].seen.st_size == CARD_BYTES ) {
        while ( have < CARD_BYTES ) {
            ssize_t n = read( fd, cards[slot].filed + have, CARD_BYTES - have );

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
    return have == CARD_BYTES;
}

// Memory is what the file holds again.
static void Forget( int slot )
{
    if ( cards[slot].changed ) {
        memcpy( cards[slot].data, cards[slot].filed, CARD_BYTES );
        cards[slot].changed = 0;
        cards[slot].isNew = 1;                  // the game reads it again
    }
    cards[slot].writeAt = 0;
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
            Forget( slot );
            cards[slot].present = 0;
            memset( &cards[slot].seen, 0, sizeof( cards[slot].seen ) );
        }
        return;
    }
    if ( SameFile( &now, &cards[slot].seen ) ) {
        return;
    }
    if ( cards[slot].changed ) {
        Log_Always( "memory card %d: another program has changed %s; what the game was writing is dropped", slot + 1,
                    cards[slot].path );
    }
    cards[slot].seen = now;                     // so that a file that cannot be opened is tried once
    cards[slot].present = LoadImage( slot );
    cards[slot].changed = 1;
    Forget( slot );
    if ( cards[slot].present ) {
        Log_Print( LOG_CARD, "card %d: %s", slot + 1, cards[slot].path );
    } else {
        Log_Always( "memory card %d: %s cannot be read as an image of %d bytes, and is left as it is", slot + 1,
                    cards[slot].path, CARD_BYTES );
    }
}

/* ===== The start ===== */

// A card that was not named is $XDG_DATA_HOME/wildarms/card1.mcd or card2.mcd. The player hears at once, not when he
// wants to save, that a file is no card or that there is no place for one.
void Card_Open( void )
{
    int slot;

    for ( slot = 0; slot < 2; slot++ ) {
        const char  *path = cards[slot].path;
        struct stat st;
        char        target[PATH_MAX];
        int         folder;

        if ( cards[slot].none ) {
            continue;
        }
        if ( !cards[slot].chosen ) {
            Package_DataPath( slot ? "card2.mcd" : "card1.mcd", cards[slot].path );
        }
        if ( !lstat( path, &st ) ) {
            Refresh( slot );
            if ( !cards[slot].present ) {
                Package_Warn( "Memory card %d cannot be used: %s is no card image of %d bytes, or cannot be read.\n\n"
                              "The file is left as it is, and the game finds the slot empty. Move the file away for a new "
                              "card, or put a good one in its place.", slot + 1, path, CARD_BYTES );
            }
            continue;
        }
        Package_MakeFolders( path );
        folder = OpenFolder( path, target );
        if ( folder < 0 || faccessat( folder, ".", W_OK, 0 ) ) {
            Package_Warn( "Memory card %d cannot be made: %s: %s.\n\nThe game can be played, but not saved.", slot + 1,
                          path, strerror( errno ) );
        }
        if ( folder >= 0 ) {
            close( folder );
        }
    }
}

// Called when a program of the disc starts the cards. Makes those that are not there yet; what the last program left
// half done is dropped.
void Card_Init( void (*format)( int slot ) )
{
    static int  done;
    struct stat st;
    int         slot;

    for ( slot = 0; slot < 2; slot++ ) {
        Forget( slot );
        if ( done || cards[slot].none || !lstat( cards[slot].path, &st ) || errno != ENOENT ) {
            continue;                           // also a link to a place that is not there now
        }
        cards[slot].present = 1;
        format( slot );
        cards[slot].present = cards[slot].seen.st_size == CARD_BYTES;
        if ( cards[slot].present ) {
            Log_Print( LOG_CARD, "card %d: a new one, %s", slot + 1, cards[slot].path );
        }
    }
    done = 1;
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
    if ( !cards[slot].present || sector < 0 || count < 0 || sector + count > CARD_SECTORS ) {
        return 0;
    }
    memcpy( cards[slot].data + sector * CARD_SECTOR_BYTES, data, count * CARD_SECTOR_BYTES );
    cards[slot].changed = 1;
    cards[slot].writeAt = 0;
    return 1;
}

int Card_Save( int slot )
{
    if ( !cards[slot].changed ) {
        return cards[slot].present;
    }
    if ( !SaveImage( slot ) ) {
        Forget( slot );
        return 0;
    }
    memcpy( cards[slot].filed, cards[slot].data, CARD_BYTES );
    cards[slot].changed = 0;
    cards[slot].writeAt = 0;
    return 1;
}

void Card_SaveSoon( int slot )
{
    cards[slot].writeAt = Clock_VBlanks() + SOON;
}

void Card_VBlank( void )
{
    int slot;

    for ( slot = 0; slot < 2; slot++ ) {
        if ( cards[slot].writeAt && Clock_VBlanks() >= cards[slot].writeAt ) {
            Refresh( slot );
            Card_Save( slot );
        }
    }
}

// The game formats a card that it finds not to be formatted, when the player says so. That may be a damaged one with saves in
// it, so the file as it was stays beside it: card1.mcd.old, .old2 and so on. 0 when that cannot be done.
int Card_KeepOld( int slot )
{
    char    target[PATH_MAX], copy[PATH_MAX + 16];
    int     i, fd = -1, done, folder;

    for ( i = 1; i < CARD_BYTES && cards[slot].filed[i] == cards[slot].filed[0]; i++ ) {
    }
    if ( i == CARD_BYTES ) {
        return 1;                               // nothing in it, or a new one
    }
    folder = OpenFolder( cards[slot].path, target );
    for ( i = 1; i < 100 && fd < 0; i++ ) {
        snprintf( copy, sizeof( copy ), i == 1 ? "%s.old" : "%s.old%d", target, i );
        fd = open( copy, O_WRONLY | O_CREAT | O_EXCL | O_CLOEXEC, 0644 );
        if ( fd < 0 && errno != EEXIST ) {
            break;
        }
    }
    done = fd >= 0 && WriteAll( fd, cards[slot].filed, CARD_BYTES ) && !fsync( fd );
    Log_Always( "memory card %d: the old one, before it is formatted: %s%s%s", slot + 1, copy, done ? "" : ": ",
                done ? "" : strerror( errno ) );
    if ( fd >= 0 ) {
        close( fd );
        if ( !done ) {
            unlink( copy );                     // half a card
        }
    }
    if ( folder >= 0 ) {
        fsync( folder );
        close( folder );
    }
    return done;
}
