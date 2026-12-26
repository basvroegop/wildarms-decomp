// desktop_unix.c -- desktop.h for Linux and for a Mac
#define _GNU_SOURCE
#define _DARWIN_C_SOURCE
#include <dirent.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include "desktop.h"

/* ===== Places ===== */

typedef struct {
    place_t *to;
    int     count, most;
} places_t;

static const char *Home( void )
{
    const char *home = getenv( "HOME" );

    return home && *home == '/' ? home : "/";
}

#ifndef __APPLE__
static void DataHome( char *to )
{
    const char *data = getenv( "XDG_DATA_HOME" );

    data && *data == '/' ? snprintf( to, PATH_MOST - 200, "%s", data ) : snprintf( to, PATH_MOST - 200, "%s/.local/share", Home() );
}
#endif

static void Add( places_t *places, const char *name, const char *path, int search )
{
    place_t     *to = places->to + places->count;
    struct stat st;
    int         i;

    if ( places->count >= places->most || stat( path, &st ) || !S_ISDIR( st.st_mode ) ) {
        return;
    }
    for ( i = 0; i < places->count; i++ ) {
        if ( !strcmp( places->to[i].path, path ) ) {
            return;
        }
    }
    snprintf( to->name, sizeof( to->name ), "%s", name );
    snprintf( to->path, sizeof( to->path ), "%s", path );
    to->search = search;
    places->count++;
}

// Drives and memory cards: folders in "folder" that are another disk than it.
static void AddDisks( places_t *places, const char *folder )
{
    DIR             *dir = opendir( folder );
    struct dirent   *entry;
    struct stat     here, there;

    while ( dir && ( entry = readdir( dir ) ) ) {
        char path[PATH_MOST];

        if ( *entry->d_name != '.' && snprintf( path, sizeof( path ), "%s/%s", folder, entry->d_name ) < (int)sizeof( path ) && !stat( folder, &here )
             && !lstat( path, &there ) && S_ISDIR( there.st_mode ) && here.st_dev != there.st_dev ) {
            Add( places, entry->d_name, path, 1 );
        }
    }
    if ( dir ) {
        closedir( dir );
    }
}

#ifdef __APPLE__
int Desktop_Places( place_t *to, int most )
{
    // A Mac asks the player for each of these folders before a program may look into it: so it is looked for in the one where it most likely is, and on drives.
    static const char *const    names[] = { "Downloads", "Desktop", "Documents" };
    places_t                    places = { to, 0, most };
    char                        path[PATH_MOST];
    int                         i;

    Add( &places, "Home", Home(), 0 );
    for ( i = 0; i < 3; i++ ) {
        snprintf( path, sizeof( path ), "%s/%s", Home(), names[i] );
        Add( &places, names[i], path, !i );
    }
    snprintf( path, sizeof( path ), "%s/Library/Application Support/Wild Arms/disc", Home() );      // where the game itself looks for one too
    Add( &places, "Wild Arms", path, 1 );
    AddDisks( &places, "/Volumes" );
    Add( &places, "Computer", "/", 0 );
    return places.count;
}

void Desktop_GameFolder( char *to )
{
    snprintf( to, PATH_MOST, "%s/Applications/Holmcross", Home() );
}
#else
// The names of the player's folders are in their own language: XDG_DOWNLOAD_DIR="$HOME/Downloads"
static void AddUserFolder( places_t *places, const char *key, const char *usual )
{
    char    file[PATH_MOST], line[PATH_MOST], path[PATH_MOST], *end;
    FILE    *from;
    int     length = strlen( key );

    snprintf( path, sizeof( path ), "%s/%s", Home(), usual );
    snprintf( file, sizeof( file ), "%s/.config/user-dirs.dirs", Home() );
    from = fopen( file, "r" );
    while ( from && fgets( line, sizeof( line ), from ) ) {
        if ( !strncmp( line, key, length ) && !strncmp( line + length, "=\"", 2 ) && ( end = strrchr( line, '"' ) ) > line + length + 1 ) {
            const char *value = line + length + 2;

            *end = 0;
            if ( !strncmp( value, "$HOME", 5 ) ) {
                snprintf( path, sizeof( path ), "%s%s", Home(), value + 5 );
            } else if ( *value == '/' ) {
                snprintf( path, sizeof( path ), "%s", value );
            }
        }
    }
    if ( from ) {
        fclose( from );
    }
    length = strlen( path );
    if ( length > 1 && path[length - 1] == '/' ) {
        path[length - 1] = 0;                               // "$HOME/" stands for none of its own
    }
    if ( strcmp( path, Home() ) ) {
        Add( places, strrchr( path, '/' ) + 1, path, 1 );
    }
}

int Desktop_Places( place_t *to, int most )
{
    static const char *const    folders[] = { "/run/media", "/media" };
    places_t                    places = { to, 0, most };
    char                        path[PATH_MOST];
    int                         i;

    Add( &places, "Home", Home(), 1 );
    AddUserFolder( &places, "XDG_DOWNLOAD_DIR", "Downloads" );
    AddUserFolder( &places, "XDG_DESKTOP_DIR", "Desktop" );
    AddUserFolder( &places, "XDG_DOCUMENTS_DIR", "Documents" );
    for ( i = 0; i < 2; i++ ) {
        DIR             *dir = opendir( folders[i] );
        struct dirent   *entry;

        AddDisks( &places, folders[i] );
        while ( dir && ( entry = readdir( dir ) ) ) {       // most systems have a folder for each user there
            if ( *entry->d_name != '.' ) {
                snprintf( path, sizeof( path ), "%s/%s", folders[i], entry->d_name );
                AddDisks( &places, path );
            }
        }
        if ( dir ) {
            closedir( dir );
        }
    }
    AddDisks( &places, "/mnt" );
    Add( &places, "Computer", "/", 0 );
    return places.count;
}

void Desktop_GameFolder( char *to )
{
    snprintf( to, PATH_MOST, "%s/Games/Holmcross", Home() );
}
#endif

void Desktop_DataFolder( char *to )
{
#ifdef __APPLE__
    snprintf( to, PATH_MOST, "%s/Library/Application Support/Wild Arms", Home() );
#else
    DataHome( to );
    strcat( to, "/wildarms" );
#endif
}

// A Mac does so for these; where a test wants to see what follows from it, so does Linux.
int Desktop_Asks( const char *path )
{
    static const char *const    names[] = { "Downloads", "Desktop", "Documents" };
    char                        folder[PATH_MOST];
    int                         i, length;

#ifndef __APPLE__
    if ( !getenv( "SETUP_LIKE_MAC" ) ) {
        return 0;
    }
#endif
    for ( i = 0; i < 3; i++ ) {
        length = snprintf( folder, sizeof( folder ), "%s/%s", Home(), names[i] );
        if ( !strncmp( path, folder, length ) && ( !path[length] || path[length] == '/' ) ) {
            return 1;
        }
    }
    return !strncmp( path, "/Volumes/", 9 );
}

int Desktop_IsFolder( const char *path )
{
    struct stat st;

    return !stat( path, &st ) && S_ISDIR( st.st_mode );
}

int Desktop_IsHidden( const char *folder, const char *name )
{
    return *name == '.';
}

void Desktop_ShowPaths( char *text )
{
}

/* ===== Other programs ===== */

// With the variables of the player's desktop, but without what Steam puts there for games. output: a file descriptor, or -1
static pid_t Start( char *const *words, int output )
{
    pid_t child = fork();

    if ( !child ) {
        int null = open( "/dev/null", O_RDWR );

        setsid();
        signal( SIGPIPE, SIG_DFL );
        signal( SIGINT, SIG_DFL );
        signal( SIGHUP, SIG_DFL );
        signal( SIGTERM, SIG_DFL );
        dup2( null, 0 );
        dup2( output >= 0 ? output : null, 1 );
        dup2( output >= 0 ? output : null, 2 );
        execvp( words[0], words );
        _exit( 127 );
    }
    return child;
}

static void ForgetSteam( void )
{
    unsetenv( "LD_PRELOAD" );
    unsetenv( "LD_LIBRARY_PATH" );
}

int Desktop_Play( const char *game )
{
    char        path[PATH_MOST];
#ifdef __APPLE__
    char *const words[] = { "/usr/bin/open", path, NULL };

    snprintf( path, sizeof( path ), "%s/Holmcross.app", game );
#else
    char *const words[] = { path, NULL };                   // and all that Steam wants for a game stays

    snprintf( path, sizeof( path ), "%s/Holmcross", game );
#endif
    return !access( path, X_OK ) && Start( words, -1 ) > 0;
}

void Desktop_ShowFolder( const char *folder )
{
#ifdef __APPLE__
    char *const words[] = { "/usr/bin/open", (char *)folder, NULL };
#else
    char *const words[] = { "xdg-open", (char *)folder, NULL };

    ForgetSteam();
#endif
    signal( SIGCHLD, SIG_DFL );
    Start( words, -1 );
}

#ifdef __APPLE__
const char *Desktop_EntryName( void )
{
    return NULL;                                            // an app is found where it lies
}

int Desktop_MakeEntry( const char *game, char *said, int size )
{
    return 0;
}

int Desktop_FindEntry( const char *game, char *name, int size )
{
    return 0;
}

void Desktop_RemoveEntry( const char *game )
{
}
#else
const char *Desktop_EntryName( void )
{
    return "Add to Steam";
}

// add-to-steam.sh, which lies beside the game, does it, and says what it has done.
int Desktop_MakeEntry( const char *game, char *said, int size )
{
    char        script[PATH_MOST];
    char *const words[] = { "/bin/sh", script, "--quiet", NULL };
    int         pipes[2], length = 0, status = -1;
    ssize_t     n;
    pid_t       child;

    snprintf( script, sizeof( script ), "%s/add-to-steam.sh", game );
    snprintf( said, size, "This did not work. In Steam's desktop mode: Games, Add a Non-Steam Game, Browse, and choose Holmcross in the game's folder." );
    if ( pipe( pipes ) ) {
        return 0;
    }
    fcntl( pipes[0], F_SETFD, FD_CLOEXEC );
    fcntl( pipes[1], F_SETFD, FD_CLOEXEC );
    ForgetSteam();
    child = Start( words, pipes[1] );
    close( pipes[1] );
    while ( child > 0 && length < size - 1 && ( n = read( pipes[0], said + length, size - 1 - length ) ) > 0 ) {
        length += n;
        said[length] = 0;
    }
    close( pipes[0] );
    while ( length && said[length - 1] == '\n' ) {
        said[--length] = 0;
    }
    return child > 0 && waitpid( child, &status, 0 ) == child && WIFEXITED( status ) && !WEXITSTATUS( status );
}
#endif

#ifndef __APPLE__
// The entry that add-to-steam.sh has made for the game in this folder: its line "Path=" says which it is, with every backslash twice.
static int EntryOf( const char *game, char *to )
{
    static const char *const    names[] = { "holmcross.desktop", "wildarms.desktop" };
    char                        line[2 * PATH_MOST], data[PATH_MOST], *whole = realpath( game, NULL );     // the script has written it without links
    int                         i, found = 0;

    DataHome( data );
    for ( i = 0; i < 2 && !found; i++ ) {
        FILE *file;

        snprintf( to, PATH_MOST, "%s/applications/%s", data, names[i] );
        file = System_Look( to, NULL ) == THERE_FILE ? fopen( to, "r" ) : NULL;
        while ( file && !found && fgets( line, sizeof( line ), file ) ) {
            const char *from = line + 5, *path = whole ? whole : game;

            if ( strncmp( line, "Path=", 5 ) ) {
                continue;
            }
            for ( ; *path && *from == *path; from++, path++ ) {
                from += *from == '\\' && from[1] == '\\';
            }
            found = !*path && ( *from == '\n' || !*from );
        }
        if ( file ) {
            fclose( file );
        }
    }
    free( whole );
    return found;
}

int Desktop_FindEntry( const char *game, char *name, int size )
{
    char path[PATH_MOST];

    *name = 0;
    return EntryOf( game, path ) && snprintf( name, size, "The entry in the application menu" );
}

void Desktop_RemoveEntry( const char *game )
{
    char path[PATH_MOST];

    if ( EntryOf( game, path ) ) {
        System_RemoveFile( path );
    }
}
#endif

/* ===== Without a window ===== */

int Desktop_HasScreen( void )
{
#ifdef __APPLE__
    return !getenv( "SSH_CONNECTION" );
#else
    const char *x = getenv( "DISPLAY" ), *wayland = getenv( "WAYLAND_DISPLAY" );

    return ( x && *x ) || ( wayland && *wayland );
#endif
}

void Desktop_Say( const char *text )
{
#ifdef __APPLE__
    char *const programs[][10] = { { "/usr/bin/osascript", "-e", "on run argv", "-e", "display alert \"Holmcross Setup\" message (item 1 of argv)", "-e", "end run", (char *)text, NULL } };
#else
    char *const programs[][10] = { { "kdialog", "--title", "Holmcross Setup", "--error", (char *)text, NULL },
                                   { "zenity", "--error", "--title", "Holmcross Setup", "--no-markup", "--text", (char *)text, NULL } };
#endif
    unsigned    i;

    fprintf( stderr, "%s\n", text );
    ForgetSteam();
    for ( i = 0; Desktop_HasScreen() && i < sizeof( programs ) / sizeof( programs[0] ); i++ ) {
        int     status = 0;
        pid_t   child = Start( programs[i], -1 );

        if ( child > 0 && waitpid( child, &status, 0 ) == child && WIFEXITED( status ) && WEXITSTATUS( status ) != 127 ) {
            return;
        }
    }
}

void *Desktop_Library( const char *path )
{
    return dlopen( path, RTLD_NOW | RTLD_LOCAL );
}

void *Desktop_Function( void *library, const char *name )
{
    return dlsym( library, name );
}
