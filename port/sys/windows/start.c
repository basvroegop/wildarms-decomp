// start.c -- for Windows: what comes before main.c, the player's folder, and the box that says why the program stopped
#include <windows.h>
#include <shlobj.h>
#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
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

/* ===== Places ===== */

static wchar_t *Wide( const char *text )
{
    int     size = MultiByteToWideChar( CP_ACP, 0, text, -1, NULL, 0 );
    wchar_t *wide = malloc( size * sizeof( *wide ) );

    MultiByteToWideChar( CP_ACP, 0, text, -1, wide, size );
    return wide;
}

// "Saved Games" in the player's own folder: Windows' place for this, which the player can find (AppData is hidden) and which is
// not copied to OneDrive in the middle of a save, as Documents may be. WILDARMS_DATA names another folder.
void Package_DataPath( const char *name, char *path )
{
    static char folder[PATH_MAX / 2];
    const char  *chosen = getenv( "WILDARMS_DATA" );
    PWSTR       wide;
    char        *p;

    if ( !*folder ) {
        if ( chosen && *chosen ) {
            snprintf( folder, sizeof( folder ), "%s", chosen );
        } else if ( SHGetKnownFolderPath( &FOLDERID_SavedGames, KF_FLAG_CREATE, NULL, &wide ) == S_OK ) {
            WideCharToMultiByte( CP_ACP, 0, wide, -1, folder, sizeof( folder ) - 10, NULL, NULL );
            strcat( folder, "/Wild Arms" );
            CoTaskMemFree( wide );
        }
        if ( !*folder ) {
            Port_Stop( "Windows does not say where the folder \"Saved Games\" is." );
        }
        for ( p = folder; *p; p++ ) {
            *p = *p == '\\' ? '/' : *p;
        }
    }
    if ( snprintf( path, PATH_MAX, "%s/%s", folder, name ) >= PATH_MAX ) {
        Port_Stop( "the path of %s is too long", name );
    }
}

/* ===== The box ===== */

// The paths in a message as Windows writes them.
static void ShowPaths( char *text )
{
    int inPath = 0;

    for ( ; *text; text++ ) {
        if ( text[1] == ':' && text[2] == '/' ) {
            inPath = 1;
        } else if ( *text == '\n' || *text == '"' ) {
            inPath = 0;
        }
        if ( inPath && *text == '/' ) {
            *text = '\\';
        }
    }
}

// Whatever state this program is in, a new one starts clean.
void Windows_Say( const char *text, int wait )
{
    static wchar_t      line[32768];                // the most Windows takes
    wchar_t             path[MAX_PATH * 2], *message;
    STARTUPINFOW        start = { .cb = sizeof( start ) };
    PROCESS_INFORMATION box;
    char                *copy = _strdup( text ), *p;

    ShowPaths( copy );
    for ( p = copy; *p; p++ ) {
        *p = *p == '"' ? '\'' : *p;                 // they would end the argument
    }
    message = Wide( copy );
    GetModuleFileNameW( NULL, path, MAX_PATH * 2 );
    _snwprintf( line, 32767, L"\"%ls\" --message \"%ls\"", path, message );
    if ( CreateProcessW( path, line, NULL, NULL, FALSE, 0, NULL, NULL, &start, &box ) ) {
        AllowSetForegroundWindow( box.dwProcessId );
        if ( wait ) {
            WaitForSingleObject( box.hProcess, INFINITE );
        }
        CloseHandle( box.hThread );
        CloseHandle( box.hProcess );
    }
}

/* ===== The start ===== */

// A program with a window has no terminal. When it was started from one, and its messages do not go to a file already, they go there.
static void FindTerminal( void )
{
    HANDLE now = GetStdHandle( STD_ERROR_HANDLE );

    if ( ( !now || now == INVALID_HANDLE_VALUE ) && AttachConsole( ATTACH_PARENT_PROCESS ) ) {
        freopen( "CONOUT$", "w", stdout );
        freopen( "CONOUT$", "w", stderr );
    }
    setvbuf( stderr, NULL, _IONBF, 0 );
}

int main( int argc, char **argv )
{
    char    *p;
    int     i;

    if ( argc == 3 && !strcmp( argv[1], "--message" ) ) {
        MessageBoxW( NULL, Wide( argv[2] ), L"Wild Arms", MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST );
        return 1;
    }
    _fmode = _O_BINARY;                             // no change of line ends, in any file
    _setmode( _fileno( stdout ), _O_BINARY );
    _setmode( _fileno( stderr ), _O_BINARY );
    FindTerminal();
    for ( i = 1; i < argc; i++ ) {                  // paths with /, but not the names of files on the disc
        for ( p = argv[i]; *p && strncmp( argv[i], "--film-twins=", 13 ); p++ ) {
            *p = *p == '\\' ? '/' : *p;
        }
    }
    // SDL's first choice, Direct3D 9, loses its pictures when the screen changes. The player's own choice wins.
    if ( !getenv( "SDL_RENDER_DRIVER" ) ) {
        SetEnvironmentVariableA( "SDL_RENDER_DRIVER", "direct3d11" );
    }
    return Port_Main( argc, argv );
}
