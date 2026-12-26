// find.c -- find.h: folder after folder, those that lie highest first, until there is a .bin file of the right size, or it has looked long enough
//
// Only names and sizes are looked at. What the player keeps deep down, or on a drive that is slow, is for the player to choose.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "build.h"
#include "find.h"
#include "installed.h"
#include "../sys/places.h"

#define MOST_SECONDS    8
#define MOST_FOLDERS    20000
#define MOST_DEEP       7                       // folders below a place: a memory card's Emulation/roms/psx/Wild Arms/...
#define MOST_PLACES     40

typedef struct folder {
    struct folder   *next;
    int             deep;
    char            path[];
} folder_t;

static struct {
    lock_t      *lock;                          // over the next one
    found_t     found;
    folder_t    *first, **last;                 // to be looked at
    int         waiting;
    const char  *folder;                        // the one it is in
    int         deep;
    char        likely[PATH_MOST];              // of the right size, but its name says nothing of the game
    double      begun;
    char        download[PATH_MOST], game[PATH_MOST];
    int         mayAsk;
} find;

void Find_Join( char *to, const char *folder, const char *name )
{
    int length = strlen( folder );

    snprintf( to, PATH_MOST, "%.*s/%s", length && folder[length - 1] == '/' ? length - 1 : length, folder, name );
}

static int IsOver( void )
{
    return *find.found.disc || find.found.looked >= MOST_FOLDERS || System_Now() - find.begun > MOST_SECONDS;
}

static void Add( const char *path, int deep )
{
    folder_t *folder;

    if ( !find.mayAsk && Desktop_Asks( path ) ) {
        System_Lock( find.lock );
        find.found.left = 1;
        System_Unlock( find.lock );
        return;
    }
    folder = malloc( sizeof( *folder ) + strlen( path ) + 1 );
    folder->next = NULL;
    folder->deep = deep;
    strcpy( folder->path, path );
    *find.last = folder;
    find.last = &folder->next;
    find.waiting++;
}

static int Has( const char *text, const char *word )
{
    int length = strlen( word ), i;

    for ( ; *text; text++ ) {
        for ( i = 0; i < length && ( text[i] | 0x20 ) == ( word[i] | 0x20 ); i++ ) {
        }
        if ( i == length ) {
            return 1;
        }
    }
    return 0;
}

static void Take( const char *path )
{
    System_Lock( find.lock );
    strcpy( find.found.disc, path );
    System_Unlock( find.lock );
}

static void LookAt( const char *name, void *data )
{
    // much in them, and never this; and on a Mac folders for which it would ask the player
    static const char *const    skipped[] = { "Windows", "Program Files", "Program Files (x86)", "ProgramData", "AppData", "node_modules", "steamapps", "Library", "System",
#ifdef __APPLE__
                                              "Desktop", "Documents", "Pictures", "Music", "Movies", "Photos Library.photoslibrary",
#endif
                                              "setup-work", "setup-new", "setup-old", "lost+found" };
    char                        path[PATH_MOST];
    const char                  *end = strrchr( name, '.' );
    long long                   size = 0;
    unsigned                    i;

    if ( IsOver() || *name == '.' || *name == '$' ) {
        return;
    }
    for ( i = 0; i < sizeof( skipped ) / sizeof( skipped[0] ); i++ ) {
        if ( !strcmp( name, skipped[i] ) ) {
            return;
        }
    }
    Find_Join( path, find.folder, name );
    if ( end && strlen( end ) == 4 && Has( end, ".bin" ) ) {
        if ( System_Look( path, &size ) == THERE_FILE && size == DISC_BYTES ) {
            if ( Has( name, "wild" ) && Has( name, "arms" ) ) {
                Take( path );
            } else if ( !*find.likely ) {
                strcpy( find.likely, path );
            }
        }
    } else if ( find.deep < MOST_DEEP && find.waiting < MOST_FOLDERS && System_Look( path, NULL ) == THERE_FOLDER ) {
        Add( path, find.deep + 1 );
    }
}

// The place that an older game was told: the last line of its disc.txt.
static void LookAtRemembered( void )
{
    static const char *const    files[] = { DISC_FILE, "Holmcross.app/Contents/Resources/" DISC_FILE };
    char                        path[PATH_MOST], disc[PATH_MOST], message[1000];
    unsigned                    i;

    for ( i = 0; i < 2; i++ ) {
        Find_Join( path, find.game, files[i] );
        if ( !Installed_LastLine( path, disc ) ) {
            continue;
        }
        if ( !find.mayAsk && Desktop_Asks( disc ) ) {
            find.found.left = 1;
        } else if ( Build_DiscLooksRight( disc, message, sizeof( message ) ) ) {
            Take( disc );
        }
    }
}

static void Run( void *data )
{
    static place_t  places[MOST_PLACES];
    char            path[PATH_MOST];
    folder_t        *next;
    int             i, count = Desktop_Places( places, MOST_PLACES );

    LookAtRemembered();
    Add( find.game, MOST_DEEP );
    Find_Join( path, find.game, "disc" );
    Add( path, MOST_DEEP );
    Add( find.download, MOST_DEEP - 1 );
    strcpy( path, find.download );
    if ( strrchr( path, '/' ) && strrchr( path, '/' ) > path ) {
        *strrchr( path, '/' ) = 0;
        Add( path, MOST_DEEP - 1 );
    }
    for ( i = 0; i < count; i++ ) {
        if ( places[i].search ) {
            Add( places[i].path, 0 );
        }
    }
    while ( find.first && !IsOver() ) {
        folder_t *folder = find.first;

        find.folder = folder->path;
        find.deep = folder->deep;
        System_List( folder->path, LookAt, NULL );
        find.first = folder->next;
        if ( !find.first ) {
            find.last = &find.first;
        }
        find.waiting--;
        free( folder );
        System_Lock( find.lock );
        find.found.looked++;
        System_Unlock( find.lock );
    }
    if ( !*find.found.disc && *find.likely ) {
        Take( find.likely );
    }
    for ( ; find.first; find.first = next ) {
        next = find.first->next;
        free( find.first );
    }
    System_Lock( find.lock );
    find.found.runs = 0;
    System_Unlock( find.lock );
}

void Find_Start( const char *download, const char *game, int mayAsk )
{
    if ( find.found.runs ) {
        return;
    }
    if ( !find.lock ) {
        find.lock = System_MakeLock();
    }
    find.last = &find.first;
    find.waiting = 0;
    *find.likely = 0;
    find.found = (found_t){ .runs = 1 };
    find.mayAsk = mayAsk;
    find.begun = System_Now();
    snprintf( find.download, PATH_MOST, "%s", download );
    snprintf( find.game, PATH_MOST, "%s", game );
    if ( !System_StartThread( Run, NULL ) ) {
        find.found.runs = 0;
    }
}

void Find_Look( found_t *to )
{
    System_Lock( find.lock );
    *to = find.found;
    System_Unlock( find.lock );
}
