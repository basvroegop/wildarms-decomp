// start.c -- for the 32-bit program for Windows: what comes before main.c, and the player's folder (shell.c)
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "../port.h"
#include "host.h"

int Port_Main( int argc, char **argv );         // main of port/sys/main.c

// This compiler begins every function called main with a call of __main. Those of the game's programs find this one (the
// PlayStation's compiler does the same, for C++).
void psx___main( void )
{
}

void Package_DataPath( const char *name, char *path )
{
    static char folder[PATH_MAX / 2];

    if ( !*folder && !Windows_DataFolder( folder, sizeof( folder ) ) ) {
        Port_Stop( "Windows does not say where the folder \"Saved Games\" is." );
    }
    if ( snprintf( path, PATH_MAX, "%s/%s", folder, name ) >= PATH_MAX ) {
        Port_Stop( "the path of %s is too long", name );
    }
}

// A program with a window has no terminal. When it was started from one, and its messages do not go to a file already, they go there.
static void FindTerminal( void )
{
    HANDLE now = GetStdHandle( STD_ERROR_HANDLE );

    if ( ( !now || now == INVALID_HANDLE_VALUE ) && AttachConsole( ATTACH_PARENT_PROCESS ) ) {
        freopen( "CONOUT$", "w", stdout );
        freopen( "CONOUT$", "w", stderr );
    } else if ( !now || now == INVALID_HANDLE_VALUE ) {
        _close( _fileno( stderr ) >= 0 ? _fileno( stderr ) : 2 );   // else the C library says that it is a terminal, and there would be no log (package.c)
        Windows_NeedSdl();
    }
    setvbuf( stderr, NULL, _IONBF, 0 );
}

int main( int argc, char **argv )
{
    if ( argc == 3 && !strcmp( argv[1], "--message" ) ) {
        return Windows_ShowBox( argv[2] );
    }
    _fmode = _O_BINARY;                             // no change of line ends, in any file
    _setmode( _fileno( stdout ), _O_BINARY );
    _setmode( _fileno( stderr ), _O_BINARY );
    FindTerminal();
    Windows_TakeOptions( argc, argv );
    return Port_Main( argc, argv );
}
