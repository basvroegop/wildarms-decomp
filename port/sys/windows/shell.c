// shell.c -- for Windows: the player's folder, the box that says why the program stopped, and its options. Of the 32-bit program (start.c) and
// the outside of the 64-bit one (port/wasm/outside/windows/start.c) alike
#include <windows.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../places.h"
#include "host.h"

#define WIDE( text )        WIDER( text )
#define WIDER( text )       L##text

static wchar_t *Wide( const char *text )
{
    int     size = MultiByteToWideChar( CP_ACP, 0, text, -1, NULL, 0 );
    wchar_t *wide = malloc( size * sizeof( *wide ) );

    MultiByteToWideChar( CP_ACP, 0, text, -1, wide, size );
    return wide;
}

/* ===== Places ===== */

// "Saved Games" in the player's own folder: Windows' place for this, which the player can find (AppData is hidden) and which is
// not copied to OneDrive in the middle of a save, as Documents may be. WILDARMS_DATA names another folder.
int Windows_DataFolder( char *folder, int size )
{
    const char  *chosen = getenv( "WILDARMS_DATA" );
    PWSTR       wide;

    *folder = 0;
    if ( chosen && *chosen ) {
        snprintf( folder, size, "%s", chosen );
    } else if ( SHGetKnownFolderPath( &FOLDERID_SavedGames, KF_FLAG_CREATE, NULL, &wide ) == S_OK ) {
        if ( WideCharToMultiByte( CP_ACP, 0, wide, -1, folder, size - 10, NULL, NULL ) ) {
            strcat( folder, "/Wild Arms" );
        }
        CoTaskMemFree( wide );
    }
    Windows_TurnSlashes( folder );
    return *folder != 0;
}

void Windows_TurnSlashes( char *path )
{
    for ( ; *path; path++ ) {
        *path = *path == '\\' ? '/' : *path;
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

int Windows_ShowBox( const char *text )
{
    MessageBoxW( NULL, Wide( text ), WIDE( GAME_TITLE ), MB_OK | MB_ICONERROR | MB_SETFOREGROUND | MB_TOPMOST );
    return 1;
}

// For who starts it in the Explorer: a program inside a zip is started there without what lies beside it, and nobody would see why nothing comes.
void Windows_NeedSdl( void )
{
    wchar_t path[MAX_PATH * 2], *name;

    if ( GetModuleFileNameW( NULL, path, MAX_PATH ) && ( name = wcsrchr( path, L'\\' ) ) != NULL ) {
        wcscpy( name + 1, WIDE( WINDOWS_SDL ) );
        if ( GetFileAttributesW( path ) == INVALID_FILE_ATTRIBUTES ) {
            Windows_ShowBox( WINDOWS_SDL " is not beside the program. Unpack the whole zip into a folder, and start wildarms.exe there." );
            exit( 2 );
        }
    }
}

/* ===== The options ===== */

void Windows_TakeOptions( int argc, char **argv )
{
    int i;

    for ( i = 1; i < argc; i++ ) {                  // paths with /, but not the names of files on the disc
        if ( strncmp( argv[i], "--film-twins=", 13 ) ) {
            Windows_TurnSlashes( argv[i] );
        }
    }
    // SDL's first choice, Direct3D 9, loses its pictures when the screen changes. The player's own choice wins.
    if ( !getenv( "SDL_RENDER_DRIVER" ) ) {
        SetEnvironmentVariableA( "SDL_RENDER_DRIVER", "direct3d11" );
    }
}
