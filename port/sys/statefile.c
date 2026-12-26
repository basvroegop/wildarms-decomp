// statefile.c -- save states as files (what is in one: state.c)
//
// They lie in the folder "states" beside the memory cards, or where --states says: state-01.wastate to state-40.wastate, and
// quick.wastate, which a button writes (quicksave.c), and resume.wastate, for who goes away without ending the game (leave.c). Like the player's settings they are only for a run with a window, unless
// --states names a folder. Each is written beside its place and then takes the name (files.c), so there is never half a state, and
// one that is written over is there until the new one is.
//
// A file: stateHead_t; a small picture, three bytes a dot; and the packed body (pack.c). The head says what the page of the menu shows, so that
// one need not read all of a file for it. Who is in the party is not in there: that is read from the game's memory in the state, when the cursor
// comes to it, so it is there for states of older ports too. Everything in the head is numbers of 32 bits, on every system the same way round. There is a sum over
// the head, and one over all that follows: a file that is cut off, changed or no state at all is not taken up.
//
// A state belongs to a disc: the head has a sum over that one's description of itself. And to the port's own version, but that is for
// state.c to say, part by part.
//
// With mods (mods.c) the head says 2 for its version, and stateMods_t comes after it. What the game has loaded is in its memory and so in the state: with
// other mods than then, or without, that stays as it was until the game loads it anew. That does no harm, so such a state can be taken up, but the
// player is told. One thing would: at its start the game notes in its memory where on the disc every file is. A state for which
// the files are in other places than now is refused.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "port.h"
#include "pack.h"
#include "state.h"
#include "disc.h"
#include "mods.h"
#include "statefile.h"

#define MARK            "WASTATE\n"
#define VERSION         1
#define VERSION_MODS    2                       // the head has more behind it
#define MOST_BODY       0x4000000               // bytes; one has about 0x3A0000
#define DESCRIPTION     16                      // the sector of the disc's

typedef struct {
    char        mark[8];
    unsigned    version, size;                  // of this head
    unsigned    disc;                           // the sum of its description
    unsigned    keptAt;                         // the computer's clock: seconds since 1970
    moment_t    moment;
    unsigned    pictureW, pictureH;
    unsigned    body, packed;                   // bytes
    unsigned    restSum;                        // of the picture and the packed body
    unsigned    headSum;                        // of all before this
} stateHead_t;

typedef struct {
    unsigned    mods;                           // Mods_Sum
    unsigned    layout;                         // Disc_LayoutSum
    char        names[240];                     // for who looks for the reason of something
    unsigned    ownSum;                         // of all before this
} stateMods_t;

static char     folder[PATH_MAX - 40];
static int      isChosen;

int StateFiles_Choose( const char *name )
{
    if ( !*name || strlen( name ) >= sizeof( folder ) ) {
        return 0;
    }
    isChosen = 1;
    strcpy( folder, name );
    return 1;
}

void StateFiles_Init( int playerFile )
{
    char path[PATH_MAX];

    if ( !isChosen && playerFile ) {
        Package_DataPath( "states", path );
        if ( strlen( path ) < sizeof( folder ) ) {
            strcpy( folder, path );
        }
    }
}

static const char *PathOf( int number )
{
    static char path[PATH_MAX];

    if ( number > STATE_FILES ) {
        snprintf( path, sizeof( path ), "%s/%s.wastate", folder, number == STATE_QUICK ? "quick" : number == STATE_RESUME ? "resume" : "resumed" );
    } else {
        snprintf( path, sizeof( path ), "%s/state-%02d.wastate", folder, number );
    }
    return path;
}

int StateFile_IsThere( int number )
{
    return *folder && !access( PathOf( number ), F_OK );
}

static unsigned DiscSum( void )
{
    static unsigned sum;
    unsigned char   sector[SECTOR_BYTES];

    if ( !sum ) {
        Disc_ReadImage( DESCRIPTION * RAW_BYTES + RAW_HEAD, sector, sizeof( sector ) );      // the disc's own, whatever mods there are
        sum = Port_Sum( 0, sector, sizeof( sector ) );
    }
    return sum;
}

/* ===== Reading ===== */

static int ReadAll( int fd, void *to, unsigned size )
{
    char *at = to;

    while ( size ) {
        ssize_t n = read( fd, at, size );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n <= 0 ) {
            errno = n ? errno : 0;
            return 0;
        }
        at += n;
        size -= n;
    }
    return 1;
}

static const char   damaged[] = "This file is damaged.";

// The head and the picture; the file goes on with the packed body. NULL, or what is wrong. A picture is the caller's to free, also then.
static const char *ReadHead( int fd, stateHead_t *head, stateMods_t *mods, unsigned char **picture )
{
    struct stat file;
    unsigned    more;

    *picture = NULL;
    memset( mods, 0, sizeof( *mods ) );
    if ( !ReadAll( fd, head, sizeof( *head ) ) ) {
        return errno ? strerror( errno ) : damaged;
    }
    if ( memcmp( head->mark, MARK, 8 ) ) {
        return "This file is not a save state.";
    }
    if ( head->version != VERSION && head->version != VERSION_MODS ) {
        return "It is from a newer port than this.";
    }
    more = head->version == VERSION_MODS ? sizeof( *mods ) : 0;
    if ( head->size != sizeof( *head ) || head->headSum != Port_Sum( 0, head, offsetof( stateHead_t, headSum ) )
         || head->pictureW > PICTURE_MOST_W || head->pictureH > PICTURE_MOST_H || !head->body || head->body > MOST_BODY
         || head->packed > Pack_Most( head->body ) || fstat( fd, &file )
         || file.st_size != sizeof( *head ) + more + head->pictureW * head->pictureH * 3 + head->packed ) {
        return damaged;
    }
    if ( more && ( !ReadAll( fd, mods, more ) || mods->ownSum != Port_Sum( 0, mods, offsetof( stateMods_t, ownSum ) ) ) ) {
        return damaged;
    }
    *picture = malloc( head->pictureW * head->pictureH * 3 + 1 );
    if ( !*picture || !ReadAll( fd, *picture, head->pictureW * head->pictureH * 3 ) ) {
        return damaged;
    }
    if ( head->disc != DiscSum() ) {
        return "It belongs to another disc.";
    }
    return ( more ? mods->layout : Disc_LayoutSum( Disc_Original() ) ) != Disc_LayoutSum( NULL ) ? "Its mods had the files elsewhere." : NULL;
}

void StateFile_Look( int number, stateFile_t *to )
{
    stateHead_t head;
    stateMods_t mods;
    int         fd = *folder ? open( PathOf( number ), O_RDONLY | O_NONBLOCK | O_CLOEXEC ) : -1;

    free( to->picture );
    memset( to, 0, sizeof( *to ) );
    if ( fd < 0 ) {
        if ( *folder && errno != ENOENT && errno != ENOTDIR ) {
            to->number = number;
            to->wrong = strerror( errno );
        }
        return;
    }
    to->number = number;
    to->wrong = ReadHead( fd, &head, &mods, &to->picture );
    to->otherMods = mods.mods != Mods_Sum();
    close( fd );
    if ( to->wrong ) {
        Log_Always( "state: %s: %s", PathOf( number ), to->wrong );
    }
    if ( to->picture ) {
        to->keptAt = head.keptAt;
        to->moment = head.moment;
        to->pictureW = head.pictureW;
        to->pictureH = head.pictureH;
    }
}

static const char *ReadBody( int number, stateBody_t *to, stateMods_t *mods )
{
    int             fd = open( PathOf( number ), O_RDONLY | O_NONBLOCK | O_CLOEXEC );
    unsigned char   *picture, *packed = NULL;
    const char      *wrong;
    stateHead_t     head;

    if ( fd < 0 ) {
        return strerror( errno );
    }
    wrong = ReadHead( fd, &head, mods, &picture );
    if ( !wrong ) {
        packed = malloc( head.packed );
        to->data = realloc( to->data, head.body );
        to->room = to->size = head.body;
        if ( !packed || !to->data ) {
            Port_Stop( "no memory for a save state" );
        }
        if ( !ReadAll( fd, packed, head.packed )
             || Port_Sum( Port_Sum( 0, picture, head.pictureW * head.pictureH * 3 ), packed, head.packed ) != head.restSum
             || !Pack_Undo( packed, head.packed, to->data, head.body ) ) {
            wrong = damaged;
        }
    }
    close( fd );
    free( picture );
    free( packed );
    return wrong;
}

const char *StateFile_Read( int number, stateBody_t *to )
{
    stateMods_t     mods;
    const char      *wrong = ReadBody( number, to, &mods );

    if ( wrong ) {
        return wrong;
    }
    if ( mods.mods != Mods_Sum() ) {
        mods.names[sizeof( mods.names ) - 1] = 0;
        Log_Always( "state: %s was made with %s%s", PathOf( number ), *mods.names ? "other mods: " : "no mods", mods.names );
    }
    return State_Objection( to );
}

int StateFile_ReadParty( int number, momentMember_t to[3] )
{
    static stateBody_t  body;
    stateMods_t         mods;
    unsigned            began = Clock_Microseconds();
    const unsigned char *memory = ReadBody( number, &body, &mods ) ? NULL : State_Memory( &body );

    if ( memory ) {
        Moment_ReadParty( memory, to );
        Log_Print( LOG_SYS, "state: the party of state %d is read, %u ms", number, ( Clock_Microseconds() - began ) / 1000 );
    }
    return memory != NULL;
}

/* ===== Writing ===== */

int StateFiles_Free( void )
{
    struct stat file;
    int         number;

    for ( number = 1; number <= STATE_FILES; number++ ) {
        if ( lstat( PathOf( number ), &file ) ) {
            return number;
        }
    }
    return 0;
}

const char *StateFiles_Folder( void )
{
    return folder;
}

struct stateOrder_s {
    char                path[PATH_MAX];
    const stateBody_t   *body;
    stateHead_t         head;
    stateMods_t         mods;                   // only with any
    unsigned char       picture[];
};

stateOrder_t *StateFile_Order( int number, const stateBody_t *body, const unsigned char *picture, int w, int h )
{
    stateOrder_t    *order = calloc( 1, sizeof( *order ) + w * h * 3 );

    if ( !order ) {
        Port_Stop( "no memory for a save state" );
    }
    strcpy( order->path, PathOf( number ) );
    order->body = body;
    memcpy( order->head.mark, MARK, 8 );
    order->head.version = Mods_Sum() ? VERSION_MODS : VERSION;
    if ( Mods_Sum() ) {
        order->mods.mods = Mods_Sum();
        order->mods.layout = Disc_LayoutSum( NULL );
        Mods_NamesInForce( order->mods.names, sizeof( order->mods.names ) );
        order->mods.ownSum = Port_Sum( 0, &order->mods, offsetof( stateMods_t, ownSum ) );
    }
    order->head.size = sizeof( order->head );
    order->head.disc = DiscSum();
    order->head.keptAt = time( NULL );
    State_ReadMoment( body, &order->head.moment );
    order->head.pictureW = w;
    order->head.pictureH = h;
    order->head.body = body->size;
    memcpy( order->picture, picture, w * h * 3 );
    return order;
}

const char *StateFile_Carry( stateOrder_t *order )
{
    unsigned        more = order->head.version == VERSION_MODS ? sizeof( stateMods_t ) : 0;
    unsigned        pictureSize = order->head.pictureW * order->head.pictureH * 3, pictureAt = sizeof( stateHead_t ) + more;
    unsigned        began = Clock_Microseconds();
    unsigned char   *file = malloc( pictureAt + pictureSize + Pack_Most( order->body->size ) );
    unsigned char   *packed = file + pictureAt + pictureSize;
    stateHead_t     *head = &order->head;
    char            target[PATH_MAX];
    int             inFolder, done, wrong;

    if ( !file ) {
        Port_Stop( "no memory for a save state" );
    }
    memcpy( file + pictureAt, order->picture, pictureSize );
    head->packed = Pack( order->body->data, order->body->size, packed );
    head->restSum = Port_Sum( 0, file + pictureAt, pictureSize + head->packed );
    head->headSum = Port_Sum( 0, head, offsetof( stateHead_t, headSum ) );
    memcpy( file, head, sizeof( *head ) );
    memcpy( file + sizeof( *head ), &order->mods, more );

    Package_MakeFolders( order->path );
    inFolder = File_OpenFolder( order->path, target );
    done = inFolder >= 0 && !flock( inFolder, LOCK_EX )
           && File_Replace( target, inFolder, file, packed + head->packed - file );
    wrong = done ? 0 : errno;
    Log_Always( "state: %s %s%s, %u bytes, %u ms", target, done ? "written" : "cannot be written: ", done ? "" : strerror( wrong ),
                (unsigned)( packed + head->packed - file ), ( Clock_Microseconds() - began ) / 1000 );
    if ( inFolder >= 0 ) {
        close( inFolder );
    }
    free( file );
    free( order );
    return done ? NULL : strerror( wrong );
}

const char *StateFile_Write( int number, const stateBody_t *body, const unsigned char *picture, int w, int h )
{
    return StateFile_Carry( StateFile_Order( number, body, picture, w, h ) );
}

const char *StateFile_Remove( int number )
{
    int failed = unlink( PathOf( number ) );

    Log_Always( "state: %s %s%s", PathOf( number ), failed ? "cannot be deleted: " : "deleted", failed ? strerror( errno ) : "" );
    return failed ? strerror( errno ) : NULL;
}

const char *StateFile_Move( int from, int to )
{
    char path[PATH_MAX];

    strcpy( path, PathOf( from ) );
    return rename( path, PathOf( to ) ) ? strerror( errno ) : NULL;
}
