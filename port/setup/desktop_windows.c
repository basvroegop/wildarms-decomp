// desktop_windows.c -- desktop.h for Windows
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define COBJMACROS
#include <windows.h>
#include <shlobj.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "desktop.h"

static wchar_t *Wide( const char *text )
{
    int     size = MultiByteToWideChar( CP_UTF8, 0, text, -1, NULL, 0 );
    wchar_t *wide = malloc( size * sizeof( *wide ) );

    MultiByteToWideChar( CP_UTF8, 0, text, -1, wide, size );
    return wide;
}

static wchar_t *WidePath( const char *path )
{
    wchar_t *wide = Wide( path ), *p;

    for ( p = wide; *p; p++ ) {
        *p = *p == L'/' ? L'\\' : *p;
    }
    return wide;
}

// a path of Windows' as ours
static void Narrow( const wchar_t *wide, char *to )
{
    if ( !WideCharToMultiByte( CP_UTF8, 0, wide, -1, to, PATH_MOST, NULL, NULL ) ) {
        *to = 0;
    }
    for ( ; *to; to++ ) {
        *to = *to == '\\' ? '/' : *to;
    }
}

/* ===== Places ===== */

static int KnownFolder( const GUID *id, char *to )
{
    PWSTR   folder = NULL;
    int     good = SUCCEEDED( SHGetKnownFolderPath( id, 0, NULL, &folder ) );

    if ( good ) {
        Narrow( folder, to );
    }
    CoTaskMemFree( folder );
    return good;
}

int Desktop_Places( place_t *to, int most )
{
    static const struct {
        const GUID  *id;
        const char  *name;
    } folders[] = { { &FOLDERID_Profile, "Home" }, { &FOLDERID_Downloads, "Downloads" }, { &FOLDERID_Desktop, "Desktop" }, { &FOLDERID_Documents, "Documents" } };
    DWORD       drives = GetLogicalDrives();
    unsigned    i;
    int         count = 0;

    for ( i = 0; i < sizeof( folders ) / sizeof( folders[0] ) && count < most; i++ ) {
        if ( KnownFolder( folders[i].id, to[count].path ) ) {
            snprintf( to[count].name, sizeof( to->name ), "%s", folders[i].name );
            to[count++].search = 1;
        }
    }
    for ( i = 0; i < 26 && count < most; i++ ) {
        wchar_t root[] = { L'A' + i, L':', L'\\', 0 }, label[MAX_PATH + 1] = L"";
        UINT    kind = drives >> i & 1 ? GetDriveTypeW( root ) : DRIVE_NO_ROOT_DIR;

        if ( kind == DRIVE_FIXED || kind == DRIVE_REMOVABLE || kind == DRIVE_REMOTE ) {
            char name[MAX_PATH * 3 + 1] = "";

            // a card reader without a card has no name, nor has a drive of the network that is away; that one may take long to say so
            if ( kind != DRIVE_REMOTE && !GetVolumeInformationW( root, label, MAX_PATH, NULL, NULL, NULL, NULL, 0 ) ) {
                continue;
            }
            WideCharToMultiByte( CP_UTF8, 0, label, -1, name, sizeof( name ), NULL, NULL );
            snprintf( to[count].name, sizeof( to->name ), "%.80s%s%c:", *name ? name : kind == DRIVE_FIXED ? "Disk" : "Drive", " ", 'A' + i );
            snprintf( to[count].path, sizeof( to->path ), "%c:/", 'A' + i );
            to[count++].search = kind != DRIVE_REMOTE;
        }
    }
    return count;
}

void Desktop_GameFolder( char *to )
{
    if ( !KnownFolder( &FOLDERID_Profile, to ) ) {
        strcpy( to, "C:/Users/Public" );
    }
    strcat( to, "/Games/Holmcross" );
}

void Desktop_DataFolder( char *to )
{
    const wchar_t *chosen = _wgetenv( L"WILDARMS_DATA" );                   // as the game does

    if ( chosen && *chosen ) {
        Narrow( chosen, to );
    } else if ( KnownFolder( &FOLDERID_SavedGames, to ) ) {
        strcat( to, "/Wild Arms" );
    }
}

int Desktop_Asks( const char *path )
{
    return 0;
}

int Desktop_IsFolder( const char *path )
{
    there_t there = System_Look( path, NULL );

    return there == THERE_FOLDER || there == THERE_LINK;
}

int Desktop_IsHidden( const char *folder, const char *name )
{
    char    path[PATH_MOST];
    wchar_t *wide;
    DWORD   kind;

    if ( *name == '.' || *name == '$' ) {
        return 1;
    }
    snprintf( path, sizeof( path ), "%s/%s", folder, name );
    wide = WidePath( path );
    kind = GetFileAttributesW( wide );
    free( wide );
    return kind != INVALID_FILE_ATTRIBUTES && ( kind & FILE_ATTRIBUTE_HIDDEN );
}

// From "C:/" to the end of the line, or of the name in quotes.
void Desktop_ShowPaths( char *text )
{
    int isPath = 0;

    for ( ; *text; text++ ) {
        isPath = isPath ? *text != '\n' && *text != '"' : text[1] == ':' && text[2] == '/';
        if ( isPath && *text == '/' ) {
            *text = '\\';
        }
    }
}

/* ===== Other programs ===== */

int Desktop_Play( const char *game )
{
    char                path[PATH_MOST];
    wchar_t             *folder = WidePath( game ), *program;
    STARTUPINFOW        start = { .cb = sizeof( start ) };
    PROCESS_INFORMATION made;
    int                 good;

    snprintf( path, sizeof( path ), "%s/Holmcross.exe", game );
    program = WidePath( path );
    good = CreateProcessW( program, NULL, NULL, NULL, FALSE, 0, NULL, folder, &start, &made );
    if ( good ) {
        CloseHandle( made.hThread );
        CloseHandle( made.hProcess );
    }
    free( folder );
    free( program );
    return good;
}

void Desktop_ShowFolder( const char *folder )
{
    wchar_t *wide = WidePath( folder );

    ShellExecuteW( NULL, L"open", wide, NULL, NULL, SW_SHOWNORMAL );
    free( wide );
}

const char *Desktop_EntryName( void )
{
    return "Add to the start menu";
}

int Desktop_MakeEntry( const char *game, char *said, int size )
{
    char            path[PATH_MOST], menu[PATH_MOST];
    wchar_t         *program, *folder = WidePath( game ), *link;
    IShellLinkW     *entry = NULL;
    IPersistFile    *file = NULL;
    int             begun = SUCCEEDED( CoInitializeEx( NULL, COINIT_APARTMENTTHREADED ) ), good;

    snprintf( path, sizeof( path ), "%s/Holmcross.exe", game );
    program = WidePath( path );
    good = KnownFolder( &FOLDERID_Programs, menu );
    snprintf( path, sizeof( path ), "%.4000s/Holmcross.lnk", menu );
    link = WidePath( path );
    good = good && SUCCEEDED( CoCreateInstance( &CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&entry ) )
           && SUCCEEDED( IShellLinkW_SetPath( entry, program ) ) && SUCCEEDED( IShellLinkW_SetWorkingDirectory( entry, folder ) )
           && SUCCEEDED( IShellLinkW_SetDescription( entry, L"Wild Arms (USA), a native port" ) )
           && SUCCEEDED( IShellLinkW_QueryInterface( entry, &IID_IPersistFile, (void **)&file ) ) && SUCCEEDED( IPersistFile_Save( file, link, TRUE ) );
    snprintf( said, size, "%s", good ? "Holmcross is in the start menu now." : "Windows did not let Setup do that. The game is in its folder: Holmcross.exe." );
    if ( file ) {
        IPersistFile_Release( file );
    }
    if ( entry ) {
        IShellLinkW_Release( entry );
    }
    if ( begun ) {
        CoUninitialize();
    }
    free( program );
    free( folder );
    free( link );
    return good;
}

// The entry in the start menu, when it starts the game in this folder.
static int EntryOf( const char *game, char *to )
{
    char            menu[PATH_MOST], path[PATH_MOST], program[PATH_MOST];
    wchar_t         *link, *wanted, leadsTo[MAX_PATH * 4] = L"";
    IShellLinkW     *entry = NULL;
    IPersistFile    *file = NULL;
    int             begun, good;

    if ( !KnownFolder( &FOLDERID_Programs, menu ) ) {
        return 0;
    }
    snprintf( path, sizeof( path ), "%.4000s/Holmcross.lnk", menu );
    snprintf( program, sizeof( program ), "%.4000s/Holmcross.exe", game );
    if ( System_Look( path, NULL ) != THERE_FILE ) {
        return 0;
    }
    link = WidePath( path );
    wanted = WidePath( program );
    begun = SUCCEEDED( CoInitializeEx( NULL, COINIT_APARTMENTTHREADED ) );
    good = SUCCEEDED( CoCreateInstance( &CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&entry ) )
           && SUCCEEDED( IShellLinkW_QueryInterface( entry, &IID_IPersistFile, (void **)&file ) ) && SUCCEEDED( IPersistFile_Load( file, link, STGM_READ ) )
           && SUCCEEDED( IShellLinkW_GetPath( entry, leadsTo, MAX_PATH * 4, NULL, SLGP_RAWPATH ) )
           && CompareStringOrdinal( leadsTo, -1, wanted, -1, TRUE ) == CSTR_EQUAL;
    if ( file ) {
        IPersistFile_Release( file );
    }
    if ( entry ) {
        IShellLinkW_Release( entry );
    }
    if ( begun ) {
        CoUninitialize();
    }
    free( link );
    free( wanted );
    strcpy( to, path );
    return good;
}

int Desktop_FindEntry( const char *game, char *name, int size )
{
    char path[PATH_MOST];

    *name = 0;
    return EntryOf( game, path ) && snprintf( name, size, "The entry in the start menu" );
}

void Desktop_RemoveEntry( const char *game )
{
    char path[PATH_MOST];

    if ( EntryOf( game, path ) ) {
        System_RemoveFile( path );
    }
}

/* ===== Without a window ===== */

int Desktop_HasScreen( void )
{
    USEROBJECTFLAGS flags = {};

    // over ssh, or as a service, there is a desktop that nobody sees
    return !GetUserObjectInformationW( GetProcessWindowStation(), UOI_FLAGS, &flags, sizeof( flags ), NULL ) || ( flags.dwFlags & WSF_VISIBLE );
}

void Desktop_Say( const char *text )
{
    wchar_t *wide = Wide( text );

    if ( Desktop_HasScreen() ) {
        MessageBoxW( NULL, wide, L"Holmcross Setup", MB_OK | MB_ICONERROR );
    }
    free( wide );
}

void *Desktop_Library( const char *path )
{
    wchar_t *wide = WidePath( path );
    HMODULE library = LoadLibraryW( wide );

    free( wide );
    return library;
}

void *Desktop_Function( void *library, const char *name )
{
    return (void *)GetProcAddress( library, name );
}
