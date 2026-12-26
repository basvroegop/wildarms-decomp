// system_windows.c -- system.h for Windows, from 10 on
//
// Every path goes to Windows as \\?\C:\..., so that its length is no matter for Setup itself; the programs it starts may have a limit (System_LongestPath).
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"

static _Thread_local DWORD  lastError;

static int Failed( void )
{
    lastError = GetLastError();
    return 0;
}

static wchar_t *Wide( const char *text )
{
    int     size = MultiByteToWideChar( CP_UTF8, 0, text, -1, NULL, 0 );
    wchar_t *wide = malloc( size * sizeof( *wide ) );

    MultiByteToWideChar( CP_UTF8, 0, text, -1, wide, size );
    return wide;
}

static void Narrow( const wchar_t *wide, char *to, int size )
{
    if ( !WideCharToMultiByte( CP_UTF8, 0, wide, -1, to, size, NULL, NULL ) ) {
        *to = 0;
    }
}

static void Turn( wchar_t *path )
{
    for ( ; *path; path++ ) {
        *path = *path == L'/' ? L'\\' : *path;
    }
}

static wchar_t *WidePath( const char *path )
{
    int     isShare = ( path[0] == '/' || path[0] == '\\' ) && ( path[1] == '/' || path[1] == '\\' );
    char    *whole = malloc( strlen( path ) + 16 );
    wchar_t *wide;

    sprintf( whole, "%s%s", isShare ? "\\\\?\\UNC" : path[1] == ':' ? "\\\\?\\" : "", isShare ? path + 1 : path );
    wide = Wide( whole );
    Turn( wide );
    free( whole );
    return wide;
}

const char *System_Why( void )
{
    static _Thread_local char   text[600];
    wchar_t                     wide[300];
    int                         length;

    if ( !FormatMessageW( FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, lastError, 0, wide, 300, NULL ) ) {
        *wide = 0;
    }
    Narrow( wide, text, sizeof( text ) - 20 );
    for ( length = strlen( text ); length && strchr( "\r\n .", text[length - 1] ); length-- ) {
    }
    sprintf( text + length, " (%lu)", lastError );
    return text;
}

why_t System_WhyKind( void )
{
    switch ( lastError ) {
    case ERROR_DISK_FULL:
    case ERROR_HANDLE_DISK_FULL:
    case ERROR_DISK_QUOTA_EXCEEDED:     return WHY_FULL;
    case ERROR_ACCESS_DENIED:
    case ERROR_WRITE_PROTECT:           return WHY_DENIED;
    case ERROR_SHARING_VIOLATION:
    case ERROR_LOCK_VIOLATION:
    case ERROR_USER_MAPPED_FILE:        return WHY_BUSY;
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND:          return WHY_MISSING;
    default:                            return WHY_OTHER;
    }
}

/* ===== Files ===== */

struct file {
    HANDLE  handle;
};

// A virus scanner or the list of what can be searched may hold a new file for a moment.
static int IsHeld( int try )
{
    DWORD error = GetLastError();

    if ( try >= 20 || ( error != ERROR_SHARING_VIOLATION && error != ERROR_ACCESS_DENIED && error != ERROR_DIR_NOT_EMPTY ) ) {
        return 0;
    }
    Sleep( 10 + try * 10 );
    return 1;
}

static there_t LookWide( const wchar_t *path, long long *size )
{
    WIN32_FILE_ATTRIBUTE_DATA data;

    if ( !GetFileAttributesExW( path, GetFileExInfoStandard, &data ) ) {
        Failed();
        return THERE_NOT;
    }
    if ( size ) {
        *size = (long long)data.nFileSizeHigh << 32 | data.nFileSizeLow;
    }
    // of those that lead elsewhere only the folders matter here; a file that OneDrive keeps is a file
    if ( data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ) {
        return data.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT ? THERE_LINK : THERE_FOLDER;
    }
    return THERE_FILE;
}

there_t System_Look( const char *path, long long *size )
{
    wchar_t *wide = WidePath( path );
    there_t what = LookWide( wide, size );

    free( wide );
    return what;
}

int System_MakeFolders( const char *path )
{
    wchar_t *wide = WidePath( path ), *p;
    int     good = 1;

    // from the top: those that are there already may refuse for another reason than that, so only the last one counts
    for ( p = wide + ( !wcsncmp( wide, L"\\\\?\\", 4 ) ? 4 : 0 ); *p; p++ ) {
        if ( *p == L'\\' ) {
            *p = 0;
            CreateDirectoryW( wide, NULL );
            *p = L'\\';
        }
    }
    if ( !CreateDirectoryW( wide, NULL ) ) {
        Failed();
        if ( GetFileAttributesW( wide ) == INVALID_FILE_ATTRIBUTES || !( GetFileAttributesW( wide ) & FILE_ATTRIBUTE_DIRECTORY ) ) {
            good = 0;
        }
    }
    free( wide );
    return good;
}

static int RemoveWide( const wchar_t *path )
{
    DWORD               kind = GetFileAttributesW( path );
    int                 try, good = 1;
    WIN32_FIND_DATAW    found;
    HANDLE              find;
    wchar_t             *inner;

    if ( kind == INVALID_FILE_ATTRIBUTES ) {
        Failed();
        return System_WhyKind() == WHY_MISSING;
    }
    if ( kind & FILE_ATTRIBUTE_READONLY ) {
        SetFileAttributesW( path, kind & ~FILE_ATTRIBUTE_READONLY );
    }
    if ( !( kind & FILE_ATTRIBUTE_DIRECTORY ) ) {
        for ( try = 0; !DeleteFileW( path ); try++ ) {
            if ( !IsHeld( try ) ) {
                return Failed();
            }
        }
        return 1;
    }
    if ( !( kind & FILE_ATTRIBUTE_REPARSE_POINT ) ) {           // of one that leads elsewhere only itself goes
        inner = malloc( ( wcslen( path ) + MAX_PATH + 4 ) * sizeof( *inner ) );
        wcscat( wcscpy( inner, path ), L"\\*" );
        find = FindFirstFileW( inner, &found );
        if ( find != INVALID_HANDLE_VALUE ) {
            do {
                if ( wcscmp( found.cFileName, L"." ) && wcscmp( found.cFileName, L".." ) ) {
                    wcscat( wcscat( wcscpy( inner, path ), L"\\" ), found.cFileName );
                    good &= RemoveWide( inner );
                }
            } while ( FindNextFileW( find, &found ) );
            FindClose( find );
        }
        free( inner );
    }
    for ( try = 0; good && !RemoveDirectoryW( path ); try++ ) {
        if ( !IsHeld( try ) ) {
            return Failed();
        }
    }
    return good;
}

int System_RemoveTree( const char *path )
{
    wchar_t *wide = WidePath( path );
    int     good = RemoveWide( wide );

    free( wide );
    return good;
}

int System_RemoveFile( const char *path )
{
    there_t there = System_Look( path, NULL );

    if ( there == THERE_FOLDER ) {
        SetLastError( ERROR_ACCESS_DENIED );
        return Failed();
    }
    return there == THERE_NOT ? System_WhyKind() == WHY_MISSING : System_RemoveTree( path );
}

int System_RemoveFolder( const char *path )
{
    wchar_t *wide = WidePath( path );
    int     good = RemoveDirectoryW( wide ) || Failed();

    free( wide );
    return good;
}

int System_Move( const char *from, const char *to )
{
    wchar_t *wideFrom = WidePath( from ), *wideTo = WidePath( to );
    int     good = LookWide( wideTo, NULL ) != THERE_FOLDER || RemoveWide( wideTo ), try;

    for ( try = 0; good && !MoveFileExW( wideFrom, wideTo, MOVEFILE_REPLACE_EXISTING ); try++ ) {
        if ( !IsHeld( try ) ) {
            good = Failed();
        }
    }
    free( wideFrom );
    free( wideTo );
    return good;
}

int System_MakeLink( const char *path, const char *to )
{
    lastError = ERROR_NOT_SUPPORTED;
    return 0;
}

int System_List( const char *folder, void (*each)( const char *name, void *data ), void *data )
{
    char                *inner = malloc( strlen( folder ) + 3 ), name[MAX_PATH * 3];
    wchar_t             *wide;
    WIN32_FIND_DATAW    found;
    HANDLE              find;

    sprintf( inner, "%s%s*", folder, *folder && folder[strlen( folder ) - 1] == '/' ? "" : "/" );        // "C:/" has its stroke already
    wide = WidePath( inner );
    find = FindFirstFileW( wide, &found );
    free( inner );
    free( wide );
    if ( find == INVALID_HANDLE_VALUE ) {
        return Failed();
    }
    do {
        if ( wcscmp( found.cFileName, L"." ) && wcscmp( found.cFileName, L".." ) ) {
            Narrow( found.cFileName, name, sizeof( name ) );
            each( name, data );
        }
    } while ( FindNextFileW( find, &found ) );
    FindClose( find );
    return 1;
}

file_t *System_Open( const char *path, int write, int program )
{
    file_t  *file = malloc( sizeof( *file ) );
    wchar_t *wide = WidePath( path );
    int     try;

    for ( try = 0; ; try++ ) {
        file->handle = write ? CreateFileW( wide, GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL )
                             : CreateFileW( wide, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                                            FILE_FLAG_SEQUENTIAL_SCAN, NULL );
        if ( file->handle != INVALID_HANDLE_VALUE || !IsHeld( write ? try : 20 ) ) {
            break;
        }
    }
    if ( file->handle == INVALID_HANDLE_VALUE ) {
        Failed();
        free( file );
        file = NULL;
    }
    free( wide );
    return file;
}

int System_Read( file_t *file, void *to, int size )
{
    int done = 0;

    while ( done < size ) {
        DWORD n;

        if ( !ReadFile( file->handle, (char *)to + done, size - done, &n, NULL ) ) {
            Failed();
            return -1;
        }
        if ( !n ) {
            break;
        }
        done += n;
    }
    return done;
}

int System_Write( file_t *file, const void *from, int size )
{
    DWORD n;

    return ( WriteFile( file->handle, from, size, &n, NULL ) && (int)n == size ) || Failed();
}

int System_Seek( file_t *file, long long to )
{
    LARGE_INTEGER at = { .QuadPart = to };

    return SetFilePointerEx( file->handle, at, NULL, FILE_BEGIN ) || Failed();
}

int System_Close( file_t *file )
{
    int good = CloseHandle( file->handle ) || Failed();

    free( file );
    return good;
}

file_t *System_Claim( const char *path )
{
    file_t  *file = malloc( sizeof( *file ) );
    wchar_t *wide = WidePath( path );

    file->handle = CreateFileW( wide, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( file->handle == INVALID_HANDLE_VALUE ) {
        Failed();
        free( file );
        file = NULL;
    }
    free( wide );
    return file;
}

long long System_FreeDisk( const char *folder )
{
    wchar_t         *wide = WidePath( folder );
    ULARGE_INTEGER  bytes;
    int             good = GetDiskFreeSpaceExW( wide, &bytes, NULL, NULL ) || Failed();

    free( wide );
    return good ? (long long)bytes.QuadPart : -1;
}

void System_Whole( const char *path, char *to )
{
    wchar_t *wide = Wide( path ), *whole = malloc( 32768 * sizeof( *whole ) );
    DWORD   length = GetFullPathNameW( wide, 32768, whole, NULL );

    snprintf( to, PATH_MOST, "%s", path );
    if ( length && length < 32768 ) {
        Narrow( whole, to, PATH_MOST );
    }
    for ( ; *to; to++ ) {
        *to = *to == '\\' ? '/' : *to;
    }
    free( wide );
    free( whole );
}

int System_LongestPath( void )
{
    return MAX_PATH - 1;
}

int System_Letters( const char *path )
{
    return MultiByteToWideChar( CP_UTF8, 0, path, -1, NULL, 0 ) - 1;
}

// The path as Windows itself has it: without links, and with the long names. "path" may end in folders that are not there yet.
static wchar_t *RealPath( const wchar_t *path )
{
    wchar_t *there = malloc( 32768 * sizeof( *there ) ), *whole = malloc( 32768 * sizeof( *whole ) ), *to = whole;
    HANDLE  folder;
    size_t  length;

    wcscpy( there, path );
    while ( ( folder = CreateFileW( there, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL ) ) == INVALID_HANDLE_VALUE ) {
        wchar_t *stroke = wcsrchr( there, L'\\' );

        if ( !stroke || stroke < there + 7 ) {                       // the drive itself is not there
            break;
        }
        *stroke = 0;
        if ( stroke[-1] == L':' ) {
            wcscpy( stroke, L"\\" );
            folder = CreateFileW( there, 0, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL );
            *stroke = 0;
            break;
        }
    }
    length = wcslen( there );
    if ( folder == INVALID_HANDLE_VALUE || !GetFinalPathNameByHandleW( folder, whole, 32000, FILE_NAME_NORMALIZED ) ) {
        wcscpy( whole, there );
    }
    if ( folder != INVALID_HANDLE_VALUE ) {
        CloseHandle( folder );
    }
    to += wcslen( whole );
    if ( to > whole && to[-1] == L'\\' ) {
        *--to = 0;
    }
    if ( wcslen( path ) > length ) {
        snwprintf( to, 700, L"%ls%ls", path[length] == L'\\' ? L"" : L"\\", path + length );
    }
    free( there );
    return whole;
}

// Windows' own folder and what is beside it for everybody. The folders for programs are not among them: who may write there may have the game there.
int System_IsSystems( const char *path )
{
    static const GUID *const    ids[] = { &FOLDERID_Windows, &FOLDERID_ProgramData };
    wchar_t                     *wide = WidePath( path ), *whole = RealPath( wide );
    size_t                      length = wcslen( whole );
    unsigned                    i;
    int                         isSystems = length < 7 || !whole[6] || !wcscmp( whole + 6, L"\\" );      // \\?\C:, a drive itself

    for ( i = 0; i < sizeof( ids ) / sizeof( ids[0] ); i++ ) {
        PWSTR folder = NULL;

        if ( SUCCEEDED( SHGetKnownFolderPath( ids[i], 0, NULL, &folder ) ) && length >= wcslen( folder ) + 4 ) {
            wchar_t behind = whole[4 + wcslen( folder )];

            isSystems |= !_wcsnicmp( whole + 4, folder, wcslen( folder ) ) && ( !behind || behind == L'\\' );
        }
        CoTaskMemFree( folder );
    }
    // of every drive, for there may be another Windows on it
    if ( length > 7 && whole[5] == L':' ) {
        static const wchar_t *const names[] = { L"Windows", L"$Recycle.Bin", L"System Volume Information", L"Recovery" };

        for ( i = 0; i < sizeof( names ) / sizeof( names[0] ); i++ ) {
            wchar_t behind = length >= 7 + wcslen( names[i] ) ? whole[7 + wcslen( names[i] )] : L'x';

            isSystems |= !_wcsnicmp( whole + 7, names[i], wcslen( names[i] ) ) && ( !behind || behind == L'\\' );
        }
    }
    free( wide );
    free( whole );
    return isSystems;
}

/* ===== The machine ===== */

int System_Processors( void )
{
    int count = GetActiveProcessorCount( ALL_PROCESSOR_GROUPS );

    return count > 0 ? count : 1;
}

long long System_FreeMemory( void )
{
    MEMORYSTATUSEX now = { .dwLength = sizeof( now ) };

    if ( !GlobalMemoryStatusEx( &now ) ) {
        return -1;
    }
    return now.ullAvailPhys < now.ullAvailPageFile ? now.ullAvailPhys : now.ullAvailPageFile;
}

long long System_Memory( void )
{
    MEMORYSTATUSEX now = { .dwLength = sizeof( now ) };

    return GlobalMemoryStatusEx( &now ) ? (long long)now.ullTotalPhys : -1;
}

void System_OwnFolder( char *to )
{
    wchar_t *path = malloc( 32768 * sizeof( *path ) );

    GetModuleFileNameW( NULL, path, 32768 );
    *wcsrchr( path, L'\\' ) = 0;
    Narrow( path, to, PATH_MOST );
    for ( ; *to; to++ ) {
        *to = *to == '\\' ? '/' : *to;
    }
    free( path );
}

char **System_Words( int *count, char **words )
{
    wchar_t **wide = CommandLineToArgvW( GetCommandLineW(), count );
    char    **to = calloc( *count + 1, sizeof( *to ) );
    int     i;

    for ( i = 0; i < *count; i++ ) {
        to[i] = malloc( wcslen( wide[i] ) * 3 + 1 );
        Narrow( wide[i], to[i], wcslen( wide[i] ) * 3 + 1 );
    }
    SetConsoleOutputCP( CP_UTF8 );
    return to;
}

static void (*onStop)( void );

// Windows gives a program whose terminal is closed some seconds; what it has started ends with it in any case (its job).
static BOOL WINAPI Stopped( DWORD kind )
{
    onStop();
    if ( kind != CTRL_C_EVENT && kind != CTRL_BREAK_EVENT ) {
        Sleep( 4000 );
    }
    return TRUE;
}

void System_OnStop( void (*stop)( void ) )
{
    onStop = stop;
    SetConsoleCtrlHandler( NULL, FALSE );                   // whoever has started Setup may have been told to leave Ctrl+C alone, and that is passed on
    SetConsoleCtrlHandler( Stopped, TRUE );
}

const char *System_Name( void )
{
    static char         text[100];
    OSVERSIONINFOW      version = { .dwOSVersionInfoSize = sizeof( version ) };
    LONG                (WINAPI *get)( OSVERSIONINFOW * ) = (void *)GetProcAddress( GetModuleHandleW( L"ntdll" ), "RtlGetVersion" );

    if ( get ) {
        get( &version );
    }
    snprintf( text, sizeof( text ), "Windows %lu.%lu.%lu", version.dwMajorVersion, version.dwMinorVersion, version.dwBuildNumber );
    return text;
}

/* ===== Programs ===== */

struct process {
    HANDLE  handle, job;
};

// One word of a command line, so that the program finds it as it was: Windows gives a program one line, and its start takes that apart by these rules.
static void AddWord( wchar_t **at, const wchar_t *word )
{
    wchar_t *to = *at;

    if ( *word && !wcspbrk( word, L" \t\"" ) ) {
        to += wcslen( wcscpy( to, word ) );
    } else {
        *to++ = L'"';
        for ( ; ; word++ ) {
            int strokes = wcsspn( word, L"\\" ), i;

            word += strokes;
            for ( i = 0; i < ( *word == 0 || *word == L'"' ? strokes * 2 : strokes ); i++ ) {
                *to++ = L'\\';
            }
            if ( !*word ) {
                break;
            }
            if ( *word == L'"' ) {
                *to++ = L'\\';
            }
            *to++ = *word;
        }
        *to++ = L'"';
    }
    *to++ = L' ';
    *to = 0;
    *at = to;
}

static wchar_t *CommandLine( const char *const *words )
{
    size_t          size = 1;
    int             i;
    wchar_t         *line, *at;

    for ( i = 0; words[i]; i++ ) {
        size += strlen( words[i] ) * 2 + 4;
    }
    line = at = malloc( size * sizeof( *line ) );
    for ( i = 0; words[i]; i++ ) {
        wchar_t *wide = Wide( words[i] );

        if ( !i ) {
            Turn( wide );
        }
        AddWord( &at, wide );
        free( wide );
    }
    at[-1] = 0;
    return line;
}

// "NAME=VALUE", a 0 behind each and one more at the end
static wchar_t *Environment( const char *const *variables )
{
    static const wchar_t *const kept[] = { L"SystemRoot", L"SystemDrive", L"windir", L"ComSpec", L"PATH", L"PATHEXT", L"USERPROFILE", L"APPDATA", L"LOCALAPPDATA",
                                           L"ProgramData", L"NUMBER_OF_PROCESSORS", L"PROCESSOR_ARCHITECTURE" };
    wchar_t     *block = malloc( 262144 * sizeof( *block ) ), *at = block;
    unsigned    i;

    for ( i = 0; i < sizeof( kept ) / sizeof( kept[0] ); i++ ) {
        int length = wcslen( kept[i] );
        int size = GetEnvironmentVariableW( kept[i], at + length + 1, 33000 );

        if ( size > 0 && size < 33000 ) {
            wcscpy( at, kept[i] );
            at[length] = L'=';
            at += length + 1 + size + 1;
        }
    }
    for ( ; *variables; variables++ ) {
        wchar_t *wide = Wide( *variables );

        at += wcslen( wcscpy( at, wide ) ) + 1;
        free( wide );
    }
    *at = 0;
    return block;
}

process_t *System_Start( const char *const *words, const char *folder, const char *const *variables, const char *output )
{
    SECURITY_ATTRIBUTES     handedOn = { sizeof( handedOn ), NULL, TRUE };
    STARTUPINFOEXW          start = { .StartupInfo = { .cb = sizeof( start ), .dwFlags = STARTF_USESTDHANDLES } };
    PROCESS_INFORMATION     made;
    JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits = { .BasicLimitInformation = { .LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE } };
    process_t               *process = calloc( 1, sizeof( *process ) );
    char                    *exe = malloc( strlen( words[0] ) + 5 );
    wchar_t                 *program, *line = CommandLine( words ), *where = Wide( folder ), *block = Environment( variables ), *out = WidePath( output );
    HANDLE                  handles[2];
    SIZE_T                  size = 0;
    int                     good;

    sprintf( exe, "%s%s", words[0], strlen( words[0] ) > 4 && !_stricmp( words[0] + strlen( words[0] ) - 4, ".exe" ) ? "" : ".exe" );
    program = WidePath( exe );
    if ( wcslen( program ) < MAX_PATH ) {                       // some programs look for their files from their own path, and do not know that form
        free( program );
        program = Wide( exe );
        Turn( program );
    }
    Turn( where );
    handles[0] = CreateFileW( L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &handedOn, OPEN_EXISTING, 0, NULL );
    handles[1] = CreateFileW( out, FILE_APPEND_DATA | SYNCHRONIZE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, &handedOn, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
    good = handles[1] != INVALID_HANDLE_VALUE;
    if ( !good ) {
        Failed();
    }
    // only these two, not whatever another thread has open just now
    InitializeProcThreadAttributeList( NULL, 1, 0, &size );
    start.lpAttributeList = malloc( size );
    InitializeProcThreadAttributeList( start.lpAttributeList, 1, 0, &size );
    UpdateProcThreadAttribute( start.lpAttributeList, 0, PROC_THREAD_ATTRIBUTE_HANDLE_LIST, handles, sizeof( handles ), NULL, NULL );
    start.StartupInfo.hStdInput = handles[0];
    start.StartupInfo.hStdOutput = start.StartupInfo.hStdError = handles[1];
    // in a job of its own: whatever it starts is in it too, and all of it ends when Setup does, however that happens
    process->job = CreateJobObjectW( NULL, NULL );
    SetInformationJobObject( process->job, JobObjectExtendedLimitInformation, &limits, sizeof( limits ) );
    if ( good && !CreateProcessW( program, line, NULL, NULL, TRUE, CREATE_SUSPENDED | CREATE_NO_WINDOW | BELOW_NORMAL_PRIORITY_CLASS | CREATE_UNICODE_ENVIRONMENT
                                  | EXTENDED_STARTUPINFO_PRESENT, block, where, &start.StartupInfo, &made ) ) {
        good = Failed();
    }
    if ( good ) {
        AssignProcessToJobObject( process->job, made.hProcess );
        ResumeThread( made.hThread );
        CloseHandle( made.hThread );
        process->handle = made.hProcess;
    } else {
        CloseHandle( process->job );
        free( process );
        process = NULL;
    }
    DeleteProcThreadAttributeList( start.lpAttributeList );
    free( start.lpAttributeList );
    CloseHandle( handles[0] );
    CloseHandle( handles[1] );
    free( exe );
    free( program );
    free( line );
    free( where );
    free( block );
    free( out );
    return process;
}

int System_Ended( process_t *process, int *code )
{
    DWORD result;

    if ( WaitForSingleObject( process->handle, 0 ) == WAIT_TIMEOUT ) {
        return 0;
    }
    *code = GetExitCodeProcess( process->handle, &result ) ? (int)result : -1;
    CloseHandle( process->handle );
    CloseHandle( process->job );
    free( process );
    return 1;
}

void System_End( process_t *process )
{
    TerminateJobObject( process->job, 1 );
    WaitForSingleObject( process->handle, 5000 );
    CloseHandle( process->handle );
    CloseHandle( process->job );
    free( process );
}

// Nobody may write to a program that runs, nor to one that another program holds; one that looks at it for a moment is waited for.
int System_IsRunning( const char *program )
{
    wchar_t *wide = WidePath( program );
    HANDLE  file;
    int     try = 0;

    do {
        file = CreateFileW( wide, GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING, 0, NULL );
    } while ( file == INVALID_HANDLE_VALUE && GetLastError() == ERROR_SHARING_VIOLATION && IsHeld( try++ ) );
    free( wide );
    if ( file != INVALID_HANDLE_VALUE ) {
        CloseHandle( file );
        return 0;
    }
    return GetLastError() == ERROR_SHARING_VIOLATION;
}

void System_Wait( process_t *const *processes, int count, int most )
{
    HANDLE  handles[MAXIMUM_WAIT_OBJECTS];
    int     i;

    for ( i = 0; i < count && i < MAXIMUM_WAIT_OBJECTS; i++ ) {
        handles[i] = processes[i]->handle;
    }
    if ( i ) {
        WaitForMultipleObjects( i, handles, FALSE, most );
    } else {
        Sleep( most );
    }
}

/* ===== Threads and time ===== */

struct thread {
    HANDLE  handle;
    void    (*run)( void *data );
    void    *data;
};

struct lock {
    CRITICAL_SECTION section;
};

static DWORD WINAPI RunThread( void *data )
{
    runner_t *thread = data;

    thread->run( thread->data );
    return 0;
}

runner_t *System_StartThread( void (*run)( void *data ), void *data )
{
    runner_t *thread = malloc( sizeof( *thread ) );

    thread->run = run;
    thread->data = data;
    thread->handle = CreateThread( NULL, 1 << 20, RunThread, thread, 0, NULL );
    if ( !thread->handle ) {
        Failed();
        free( thread );
        return NULL;
    }
    return thread;
}

void System_JoinThread( runner_t *thread )
{
    WaitForSingleObject( thread->handle, INFINITE );
    CloseHandle( thread->handle );
    free( thread );
}

lock_t *System_MakeLock( void )
{
    lock_t *lock = malloc( sizeof( *lock ) );

    InitializeCriticalSection( &lock->section );
    return lock;
}

void System_Lock( lock_t *lock )
{
    EnterCriticalSection( &lock->section );
}

void System_Unlock( lock_t *lock )
{
    LeaveCriticalSection( &lock->section );
}

void System_FreeLock( lock_t *lock )
{
    DeleteCriticalSection( &lock->section );
    free( lock );
}

double System_Now( void )
{
    LARGE_INTEGER now, second;

    QueryPerformanceCounter( &now );
    QueryPerformanceFrequency( &second );
    return (double)now.QuadPart / second.QuadPart;
}

void System_Sleep( int milliseconds )
{
    Sleep( milliseconds );
}
