// start.c -- for Windows: what comes before the 64-bit program's main.c, its box, and some small things that threads.c asks for
//
// Most of what is done here the 32-bit program does with the same files, port/sys/windows/shell.c, posix.c and threads.c.
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#include <limits.h>
#include <pthread.h>
#include <sched.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "outside.h"
#include "../../../sys/windows/host.h"

// Whoever starts a program with a window gives it no files 0, 1 and 2, unless its messages are to go somewhere: then they stay so. From a terminal the messages go
// there; else to "NUL", until port/sys/package.c makes a log. Their numbers have to be those: the inside knows no others.
static void OpenFirstFiles( void )
{
    HANDLE      now = GetStdHandle( STD_ERROR_HANDLE );
    const char  *to = "NUL";
    int         i, file;

    if ( now && now != INVALID_HANDLE_VALUE ) {
        for ( i = 0; i < 3; i++ ) {
            if ( _get_osfhandle( i ) < 0 && ( file = _open( "NUL", _O_RDWR ) ) >= 0 && file != i ) {
                _dup2( file, i );
                _close( file );
            }
        }
    } else {
        if ( AttachConsole( ATTACH_PARENT_PROCESS ) ) {
            to = "CONOUT$";
        } else {
            Windows_NeedSdl();
        }
        // "w+", or Windows does not tell files.c that it is a terminal: then a log would be made
        for ( i = 0; i < 3; i++ ) {
            _close( i );                                    // the C library has kept their numbers free
        }
        if ( !freopen( "NUL", "r", stdin ) || !freopen( to, "w+", stdout ) || !freopen( to, "w+", stderr ) || _fileno( stderr ) != 2 ) {
            _dup2( _fileno( stderr ), 2 );
        }
    }
    for ( i = 0; i < 3; i++ ) {
        _setmode( i, _O_BINARY );
    }
    while ( _open( "NUL", _O_RDONLY | _O_NOINHERIT ) < 3 ) {    // inside 3 is "/" (files.c), so no file of ours may get that number
    }
    setvbuf( stderr, NULL, _IONBF, 0 );
}

// "//server/share", also behind the = of an option: the inside takes a path that begins with a / for one on the disk it is on. See files.c.
static void MarkServer( char *text )
{
    char *path = strchr( text, '=' );

    path = path ? path + 1 : text;
    if ( path[0] == '/' && path[1] == '/' ) {
        path[0] = path[1] = '\\';
    }
}

static void SetPath( const char *variable, char *path )
{
    Windows_TurnSlashes( path );
    MarkServer( path );
    _putenv_s( variable, path );
}

void Windows_Start( int argc, char **argv )
{
    char    path[PATH_MAX / 2];
    int     i;

    OpenFirstFiles();
    Windows_TakeOptions( argc, argv );
    for ( i = 1; i < argc; i++ ) {
        MarkServer( argv[i] );
    }
    if ( Windows_DataFolder( path, sizeof( path ) ) ) {
        SetPath( "WILDARMS_DATA", path );                   // port/sys/package.c, inside, finds it there
    }
    if ( getenv( "WILDARMS_DISC" ) ) {
        snprintf( path, sizeof( path ), "%s", getenv( "WILDARMS_DISC" ) );
        SetPath( "WILDARMS_DISC", path );
    }
}

/* ===== The box ===== */

int Say_Box( const char *text )
{
    return Windows_ShowBox( text );
}

void Say_InBox( const char *text, int goesOn )
{
    Windows_Say( text, goesOn );
}

void w2c_env_Host_Say( struct w2c_env *unused, u32 text, u32 goesOn )
{
    Windows_Say( At( text ), goesOn );
}

/* ===== For threads.c ===== */

int pause( void )
{
    Sleep( INFINITE );
    return 0;
}

int sched_yield( void )
{
    SwitchToThread();
    return 0;
}

long sysconf( int unused )
{
    return pthread_num_processors_np();
}
