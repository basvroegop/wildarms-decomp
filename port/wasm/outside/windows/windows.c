// windows.c -- a first version of the 64-bit program's outside for Windows: what block.c, files.c, crash.c, say.c and network.c are elsewhere
//
// It is enough to play without a window and to compare what comes out (port/STUDY-INSTALLER.md). Still to do, most of it from port/sys/windows/, which has it for
// the 32-bit program: names of files that are not ASCII, a lock on the cards, names instead of numbers after a fault, the box with a message, questions to a
// server, being told to end, and a clock that stops in sleep.
#define WIN32_LEAN_AND_MEAN
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <pthread.h>
#include <direct.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include "outside.h"

/* ===== The block (block.c) ===== */

#define HALF            0x100000000ull
#define PAGE            0x10000u
#define OWN_MOST        0x20000000u
#define SCRATCHPAD      0x1F800000u

uint8_t *block;

// As in block.c, but nothing may lie over something else here, so our own memory is in two pieces with the scratchpad between them.
static const struct {
    u32         address, size, inFile;
} parts[] = {
    { 0,                    0x200000,                       0 },
    { 0x80000000,           0x200000,                       0 },
    { 0x200000,             SCRATCHPAD - 0x200000,          0x200000 },
    { SCRATCHPAD,           PAGE,                           OWN_MOST },
    { SCRATCHPAD + PAGE,    OWN_MOST - SCRATCHPAD - PAGE,   SCRATCHPAD + PAGE },
    { 0xBFC00000,           PAGE,                           OWN_MOST + PAGE }
};

typedef PVOID (WINAPI *alloc2_t)( HANDLE, PVOID, SIZE_T, ULONG, ULONG, void *, ULONG );
typedef PVOID (WINAPI *map3_t)( HANDLE, HANDLE, PVOID, ULONG64, SIZE_T, ULONG, ULONG, void *, ULONG );

// All 8 GB are asked for as a "placeholder", which can be cut into pieces; each piece is then replaced by memory, without a moment in which anybody else
// could take the place.
void Block_Make( void )
{
    HMODULE     base = GetModuleHandleA( "kernelbase.dll" );
    alloc2_t    alloc2 = (alloc2_t)GetProcAddress( base, "VirtualAlloc2" );
    map3_t      map3 = (map3_t)GetProcAddress( base, "MapViewOfFile3" );
    HANDLE      file = CreateFileMappingA( INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, OWN_MOST + 2 * PAGE, NULL );
    unsigned    i, half;

    block = alloc2 && map3 ? alloc2( GetCurrentProcess(), NULL, 2 * HALF, MEM_RESERVE | MEM_RESERVE_PLACEHOLDER, PAGE_NOACCESS, NULL, 0 ) : NULL;
    if ( !block ) {                                         // older than Windows 10 of 2018, or Wine: find a place, let go of it, and be quick
        map3 = NULL;
        block = VirtualAlloc( NULL, 2 * HALF, MEM_RESERVE, PAGE_NOACCESS );
        VirtualFree( block, 0, MEM_RELEASE );
    }
    if ( !block || !file ) {
        Crash_Stop( "no room for the console's memory: %lu", GetLastError() );
    }
    for ( half = 0; half < 2; half++ ) {
        for ( i = 0; i < sizeof( parts ) / sizeof( *parts ); i++ ) {
            uint8_t *at = block + half * HALF + parts[i].address, *is;

            if ( map3 ) {
                VirtualFree( at, parts[i].size, MEM_RELEASE | MEM_PRESERVE_PLACEHOLDER );      // cut out of what is around it; it may be a piece already
                is = map3( file, GetCurrentProcess(), at, parts[i].inFile, parts[i].size, MEM_REPLACE_PLACEHOLDER, PAGE_READWRITE, NULL, 0 );
            } else {
                is = MapViewOfFileEx( file, FILE_MAP_WRITE, 0, parts[i].inFile, parts[i].size, at );
            }
            if ( is != at ) {
                Crash_Stop( "no memory at 0x%08X: %lu", parts[i].address, GetLastError() );
            }
        }
    }
    env.memory.data = block;
    env.memory.data_end = block + HALF;
    env.memory.page_size = PAGE;
    env.memory.pages = wasm2c_game_min_env_memory;
    env.memory.max_pages = SCRATCHPAD / PAGE;
    env.memory.size = HALF;
}

int Block_Has( const void *p, u32 *address )
{
    if ( (const uint8_t *)p < block || (const uint8_t *)p >= block + 2 * HALF ) {
        return 0;
    }
    *address = (const uint8_t *)p - block;
    return 1;
}

uint64_t wasm_rt_grow_memory( wasm_rt_memory_t *memory, uint64_t more )
{
    static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
    uint64_t                before;

    pthread_mutex_lock( &lock );
    before = memory->pages;
    if ( more > memory->max_pages - before ) {
        before = (u32)-1;
    } else {
        memory->pages += more;
    }
    pthread_mutex_unlock( &lock );
    return before;
}

/* ===== Files, clocks, the command line (files.c) ===== */

#define ROOT            3
#define FOLDERS_FROM    0x4000
#define FOLDERS         16
#define ROOM            ( 2 * MAX_PATH )
#define WASI( name )    u32 w2c_wasi__snapshot__preview1_##name
#define UNUSED          struct w2c_wasi__snapshot__preview1 *unused
#define RESULT( done )  ( ( done ) < 0 ? Wrong() : 0 )

static char folders[FOLDERS][ROOM];         // those that are open: Windows' C library has no numbers for them, so they get FOLDERS_FROM and up

__attribute__(( constructor )) static void Begin( void )
{
    while ( _open( "NUL", _O_RDONLY ) < ROOT ) {            // 3 is "/"
    }
    _setmode( 0, _O_BINARY );
    _setmode( 1, _O_BINARY );
    _setmode( 2, _O_BINARY );
}

static u32 Wrong( void )
{
    static const struct { int ours; u32 theirs; } numbers[] = {
        { EACCES, 2 }, { EBADF, 8 }, { EEXIST, 20 }, { EINVAL, 28 }, { EISDIR, 31 }, { EMFILE, 33 }, { ENOENT, 44 }, { ENOMEM, 48 }, { ENOSPC, 51 },
        { ENOTDIR, 54 }, { ENOTEMPTY, 55 }, { ENOTSUP, 58 }, { EPERM, 63 }, { ESPIPE, 70 }
    };
    unsigned i;

    for ( i = 0; i < sizeof( numbers ) / sizeof( *numbers ); i++ ) {
        if ( numbers[i].ours == errno ) {
            return numbers[i].theirs;
        }
    }
    return 29;
}

static u32 WrongOfWindows( void )
{
    DWORD e = GetLastError();

    return e == ERROR_FILE_NOT_FOUND || e == ERROR_PATH_NOT_FOUND || e == ERROR_INVALID_NAME ? 44 : e == ERROR_ACCESS_DENIED || e == ERROR_SHARING_VIOLATION ? 2
        : e == ERROR_ALREADY_EXISTS || e == ERROR_FILE_EXISTS ? 20 : e == ERROR_DIR_NOT_EMPTY ? 55 : 29;
}

// "/C:/folder/name" inside is "C:/folder/name" here
static char *Path( u32 folder, u32 text, u32 length, char *to )
{
    char part[ROOM];

    snprintf( part, sizeof( part ), "%.*s", (int)length, (const char *)At( text ) );
    if ( folder >= FOLDERS_FROM ) {
        snprintf( to, ROOM, "%s/%s", folders[folder - FOLDERS_FROM], part );
    } else {
        snprintf( to, ROOM, "%s", *part ? part : "." );
    }
    return to;
}

static u32 GiveTexts( char **texts, u32 places, u32 room )
{
    for ( ; *texts; texts++, places += 4 ) {
        Word( places ) = room;
        strcpy( At( room ), *texts );
        room += strlen( *texts ) + 1;
    }
    return 0;
}

static u32 GiveSizes( char **texts, u32 count, u32 size )
{
    Word( count ) = Word( size ) = 0;
    for ( ; *texts; texts++ ) {
        Word( count )++;
        Word( size ) += strlen( *texts ) + 1;
    }
    return 0;
}

WASI( args_get )( UNUSED, u32 places, u32 room )            { return GiveTexts( args, places, room ); }
WASI( args_sizes_get )( UNUSED, u32 count, u32 size )       { return GiveSizes( args, count, size ); }
WASI( environ_get )( UNUSED, u32 places, u32 room )         { return GiveTexts( _environ, places, room ); }
WASI( environ_sizes_get )( UNUSED, u32 count, u32 size )    { return GiveSizes( _environ, count, size ); }

void w2c_wasi__snapshot__preview1_proc_exit( UNUSED, u32 code )
{
    TerminateProcess( GetCurrentProcess(), code );
}

static u32 AsInside( const char *path, char *to, u32 size )
{
    u32 n = snprintf( to, size, "/%s", path );

    for ( ; *to; to++ ) {
        if ( *to == '\\' ) {
            *to = '/';
        }
    }
    return n;
}

u32 w2c_env_Host_Folder( struct w2c_env *unused, u32 to, u32 size )
{
    char path[ROOM];

    return _getcwd( path, sizeof( path ) ) ? AsInside( path, At( to ), size ) : 0;
}

int Files_Program( char *to, int size )
{
    char path[ROOM];

    return GetModuleFileNameA( NULL, path, sizeof( path ) ) ? AsInside( path, to, size ) : 0;
}

u32 w2c_env_Host_ProgramFile( struct w2c_env *unused, u32 to, u32 size )
{
    return Files_Program( At( to ), size );
}

static u64 FileTime( const FILETIME *time )
{
    return ( (u64)time->dwHighDateTime << 32 | time->dwLowDateTime ) * 100;
}

#define FROM_1601       11644473600000000000ull

static u64 Now( u32 clock )
{
    FILETIME        time, made, ended, system, user;
    LARGE_INTEGER   now, second;

    if ( clock == 0 ) {
        GetSystemTimePreciseAsFileTime( &time );
        return FileTime( &time ) - FROM_1601;
    }
    if ( clock == 1 ) {
        QueryPerformanceCounter( &now );
        QueryPerformanceFrequency( &second );
        return now.QuadPart / second.QuadPart * 1000000000ull + now.QuadPart % second.QuadPart * 1000000000ull / second.QuadPart;
    }
    if ( clock == 2 ) {
        GetProcessTimes( GetCurrentProcess(), &made, &ended, &system, &user );
    } else {
        GetThreadTimes( GetCurrentThread(), &made, &ended, &system, &user );
    }
    return FileTime( &system ) + FileTime( &user );
}

WASI( clock_time_get )( UNUSED, u32 clock, u64 precision, u32 to )
{
    DoubleWord( to ) = Now( clock & 3 );
    return 0;
}

u32 w2c_env_Host_ZoneOffset( struct w2c_env *unused, u64 at )
{
    time_t      time = at;
    struct tm   there = *localtime( &time );

    return _mkgmtime( &there ) - time;
}

WASI( poll_oneoff )( UNUSED, u32 wanted, u32 events, u32 count, u32 happened )
{
    enum { WANTED_SIZE = 48, EVENT_SIZE = 32 };
    static _Thread_local HANDLE timer;
    LARGE_INTEGER   due;
    u64             least = ~0ull;
    u32             i, first = wanted;

    for ( i = 0; i < count; i++ ) {
        u32 at = wanted + i * WANTED_SIZE;
        u64 time = DoubleWord( at + 24 );

        if ( Word( at + 40 ) & 1 ) {
            u64 now = Now( Word( at + 16 ) );

            time = time > now ? time - now : 0;
        }
        if ( time < least ) {
            least = time;
            first = at;
        }
    }
    if ( !timer ) {
        timer = CreateWaitableTimerExW( NULL, NULL, 2 /* high resolution */, TIMER_ALL_ACCESS );
    }
    due.QuadPart = -(s64)( least / 100 );
    if ( timer && SetWaitableTimer( timer, &due, 0, NULL, NULL, FALSE ) ) {
        WaitForSingleObject( timer, INFINITE );
    } else {
        Sleep( least / 1000000 );
    }
    memset( At( events ), 0, EVENT_SIZE );
    DoubleWord( events ) = DoubleWord( first );
    Word( happened ) = count > 0;
    return 0;
}

WASI( fd_close )( UNUSED, u32 file )
{
    if ( file >= FOLDERS_FROM ) {
        folders[file - FOLDERS_FROM][0] = 0;
        return 0;
    }
    return RESULT( _close( file ) );
}

WASI( fd_renumber )( UNUSED, u32 from, u32 to )             { return _dup2( from, to ) < 0 || _close( from ) ? Wrong() : 0; }
WASI( fd_advise )( UNUSED, u32 file, u64 at, u64 size, u32 how )      { return 0; }
WASI( fd_sync )( UNUSED, u32 file )                         { return file >= FOLDERS_FROM || file == ROOT ? 0 : RESULT( _commit( file ) ); }

static u32 Move( u32 file, u32 list, u32 count, int isWrite, u32 to )
{
    u32 all = 0, i;

    for ( i = 0; i < count; i++ ) {
        u32 size = Word( list + i * 8 + 4 );
        int n = isWrite ? _write( file, At( Word( list + i * 8 ) ), size ) : _read( file, At( Word( list + i * 8 ) ), size );

        if ( n < 0 ) {
            return Wrong();
        }
        all += n;
        if ( n < (int)size ) {
            break;
        }
    }
    Word( to ) = all;
    return 0;
}

WASI( fd_read )( UNUSED, u32 file, u32 list, u32 count, u32 to )                { return Move( file, list, count, 0, to ); }
WASI( fd_write )( UNUSED, u32 file, u32 list, u32 count, u32 to )               { return Move( file, list, count, 1, to ); }

WASI( fd_pread )( UNUSED, u32 file, u32 list, u32 count, u64 at, u32 to )
{
    OVERLAPPED  where = { .Offset = (DWORD)at, .OffsetHigh = at >> 32 };
    HANDLE      handle = (HANDLE)_get_osfhandle( file );
    u64         before = _telli64( file );
    DWORD       n = 0;
    BOOL        done = ReadFile( handle, At( Word( list ) ), Word( list + 4 ), &n, &where );

    _lseeki64( file, before, SEEK_SET );                    // ReadFile has moved it
    Word( to ) = n;
    return done || GetLastError() == ERROR_HANDLE_EOF ? 0 : WrongOfWindows();
}

WASI( fd_seek )( UNUSED, u32 file, u64 by, u32 from, u32 to )
{
    s64 at = _lseeki64( file, by, from );

    if ( at < 0 ) {
        return Wrong();
    }
    DoubleWord( to ) = at;
    return 0;
}

WASI( fd_fdstat_get )( UNUSED, u32 file, u32 to )
{
    int isFolder = file == ROOT || file >= FOLDERS_FROM;

    if ( !isFolder && _get_osfhandle( file ) == -1 ) {
        return 8;
    }
    memset( At( to ), 0, 24 );
    *(uint8_t *)At( to ) = isFolder ? 3 : GetFileType( (HANDLE)_get_osfhandle( file ) ) == FILE_TYPE_DISK ? 4 : 2;
    DoubleWord( to + 8 ) = !isFolder && _isatty( file ) ? ~0x24ull : ~0ull;
    DoubleWord( to + 16 ) = ~0ull;
    return 0;
}

WASI( fd_fdstat_set_flags )( UNUSED, u32 file, u32 flags )  { return 0; }

static u32 GiveStatus( HANDLE file, u32 to )
{
    BY_HANDLE_FILE_INFORMATION  info;
    const FILETIME              *times[] = { &info.ftLastAccessTime, &info.ftLastWriteTime, &info.ftLastWriteTime };
    int                         i;

    memset( At( to ), 0, 64 );
    if ( GetFileType( file ) != FILE_TYPE_DISK ) {
        DoubleWord( to + 16 ) = 2;
        return 0;
    }
    if ( !GetFileInformationByHandle( file, &info ) ) {
        return WrongOfWindows();
    }
    DoubleWord( to ) = info.dwVolumeSerialNumber;
    DoubleWord( to + 8 ) = (u64)info.nFileIndexHigh << 32 | info.nFileIndexLow;
    DoubleWord( to + 16 ) = info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? 3 : 4;
    DoubleWord( to + 24 ) = info.nNumberOfLinks;
    DoubleWord( to + 32 ) = (u64)info.nFileSizeHigh << 32 | info.nFileSizeLow;
    for ( i = 0; i < 3; i++ ) {
        DoubleWord( to + 40 + i * 8 ) = FileTime( times[i] ) - FROM_1601;
    }
    return 0;
}

static u32 PathStatus( const char *path, u32 to )
{
    HANDLE  file = CreateFileA( path, 0, 7, NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL );
    u32     result = file == INVALID_HANDLE_VALUE ? WrongOfWindows() : GiveStatus( file, to );

    if ( file != INVALID_HANDLE_VALUE ) {
        CloseHandle( file );
    }
    return result;
}

WASI( fd_filestat_get )( UNUSED, u32 file, u32 to )
{
    return file >= FOLDERS_FROM ? PathStatus( folders[file - FOLDERS_FROM], to ) : GiveStatus( (HANDLE)_get_osfhandle( file ), to );
}

u32 w2c_env_Host_SetMode( struct w2c_env *unused, u32 file, u32 mode )  { return 0; }
u32 w2c_env_Host_Lock( struct w2c_env *unused, u32 file, u32 how )      { return 0; }

WASI( fd_prestat_get )( UNUSED, u32 file, u32 to )
{
    if ( file != ROOT ) {
        return 8;
    }
    Word( to ) = 0;
    Word( to + 4 ) = 1;
    return 0;
}

WASI( fd_prestat_dir_name )( UNUSED, u32 file, u32 to, u32 size )
{
    *(char *)At( to ) = '/';
    return 0;
}

WASI( fd_readdir )( UNUSED, u32 file, u32 to, u32 size, u64 from, u32 used )
{
    enum { HEAD = 24 };
    WIN32_FIND_DATAA    entry;
    char                pattern[ROOM + 2];
    HANDLE              folder;
    u64                 number = 0;
    u32                 n = 0;

    if ( file < FOLDERS_FROM ) {
        return 54;
    }
    snprintf( pattern, sizeof( pattern ), "%s/*", folders[file - FOLDERS_FROM] );
    folder = FindFirstFileA( pattern, &entry );
    if ( folder == INVALID_HANDLE_VALUE ) {
        return WrongOfWindows();
    }
    do {
        uint8_t head[HEAD] = { 0 };
        u32     length = strlen( entry.cFileName ), part;

        if ( number++ < from ) {
            continue;
        }
        *(u64 *)&head[0] = number;
        *(u64 *)&head[8] = number;
        *(u32 *)&head[16] = length;
        head[20] = entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? 3 : 4;
        part = size - n < HEAD ? size - n : HEAD;
        memcpy( At( to + n ), head, part );
        n += part;
        part = size - n < length ? size - n : length;
        memcpy( At( to + n ), entry.cFileName, part );
        n += part;
    } while ( n < size && FindNextFileA( folder, &entry ) );
    FindClose( folder );
    Word( used ) = n;
    return 0;
}

WASI( path_open )( UNUSED, u32 folder, u32 follow, u32 path, u32 length, u32 how, u64 rights, u64 inherited, u32 flags, u32 to )
{
    enum { MAY_READ = 1 << 1, MAY_WRITE = 1 << 6 };
    char    name[ROOM];
    DWORD   is = GetFileAttributesA( Path( folder, path, length, name ) );
    int     file, i, mode = rights & MAY_WRITE ? rights & MAY_READ ? _O_RDWR : _O_WRONLY : _O_RDONLY;

    if ( how & 2 || ( is != INVALID_FILE_ATTRIBUTES && is & FILE_ATTRIBUTE_DIRECTORY ) ) {
        if ( is == INVALID_FILE_ATTRIBUTES || !( is & FILE_ATTRIBUTE_DIRECTORY ) ) {
            return is == INVALID_FILE_ATTRIBUTES ? 44 : 54;
        }
        for ( i = 0; i < FOLDERS && folders[i][0]; i++ ) {
        }
        if ( i == FOLDERS ) {
            return 33;
        }
        strcpy( folders[i], name );
        Word( to ) = FOLDERS_FROM + i;
        return 0;
    }
    mode |= ( how & 1 ? _O_CREAT : 0 ) | ( how & 4 ? _O_EXCL : 0 ) | ( how & 8 ? _O_TRUNC : 0 ) | ( flags & 1 ? _O_APPEND : 0 );
    file = _open( name, mode | _O_BINARY | _O_NOINHERIT, _S_IREAD | _S_IWRITE );
    if ( file < 0 ) {
        return Wrong();
    }
    Word( to ) = file;
    return 0;
}

WASI( path_filestat_get )( UNUSED, u32 folder, u32 follow, u32 path, u32 length, u32 to )
{
    char name[ROOM];

    return PathStatus( Path( folder, path, length, name ), to );
}

WASI( path_create_directory )( UNUSED, u32 folder, u32 path, u32 length )
{
    char name[ROOM];

    return RESULT( _mkdir( Path( folder, path, length, name ) ) );
}

WASI( path_unlink_file )( UNUSED, u32 folder, u32 path, u32 length )
{
    char name[ROOM];

    return RESULT( _unlink( Path( folder, path, length, name ) ) );
}

WASI( path_remove_directory )( UNUSED, u32 folder, u32 path, u32 length )
{
    char name[ROOM];

    return RESULT( _rmdir( Path( folder, path, length, name ) ) );
}

WASI( path_rename )( UNUSED, u32 folder, u32 path, u32 length, u32 toFolder, u32 toPath, u32 toLength )
{
    char name[ROOM], toName[ROOM];

    return MoveFileExA( Path( folder, path, length, name ), Path( toFolder, toPath, toLength, toName ), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH ) ? 0
        : WrongOfWindows();
}

u32 w2c_env_Host_SameFile( struct w2c_env *unused, u32 from, u32 to )
{
    return RESULT( _dup2( from, to ) );
}

u32 w2c_env_Host_RealPath( struct w2c_env *unused, u32 path, u32 to, u32 size )
{
    char whole[ROOM];

    if ( GetFileAttributesA( (char *)At( path ) + 1 ) == INVALID_FILE_ATTRIBUTES || !_fullpath( whole, (char *)At( path ) + 1, sizeof( whole ) ) ) {
        return 44;
    }
    AsInside( whole, At( to ), size );
    return 0;
}

/* ===== Faults, messages, questions (crash.c, say.c, network.c) ===== */

void Crash_PrintCalls( void )
{
    void    *calls[40];
    int     i, n = RtlCaptureStackBackTrace( 0, 40, calls, NULL );

    for ( i = 0; i < n; i++ ) {
        fprintf( stderr, "    0x%llX\n", (unsigned long long)calls[i] );
    }
    fflush( stderr );
}

void w2c_env_Host_PrintCalls( struct w2c_env *unused )      { Crash_PrintCalls(); }

void Crash_Stop( const char *format, ... )
{
    va_list list;

    va_start( list, format );
    fprintf( stderr, "STOP " );
    vfprintf( stderr, format, list );
    va_end( list );
    fprintf( stderr, ", in\n" );
    Crash_PrintCalls();
    TerminateProcess( GetCurrentProcess(), 3 );
    for ( ;; ) {
    }
}

void wasm_rt_trap( wasm_rt_trap_t trap )                    { Crash_Stop( "trap %d", (int)trap ); }
bool wasm_rt_is_initialized( void )                         { return true; }

static LONG WINAPI OnFault( EXCEPTION_POINTERS *fault )
{
    u32 address = 0;

    if ( fault->ExceptionRecord->ExceptionCode >= 0xC0000000 && fault->ExceptionRecord->ExceptionCode < 0xC0000400 ) {
        Block_Has( (void *)fault->ExceptionRecord->ExceptionInformation[1], &address );
        Crash_Stop( "fault 0x%08lX at address 0x%08X (%llX)", fault->ExceptionRecord->ExceptionCode, address, (unsigned long long)fault->ContextRecord->Rip );
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

void Crash_InitThread( void )                               { }
void Crash_Init( void )                                     { AddVectoredExceptionHandler( 1, OnFault ); }
void w2c_env_Host_HoldSignals( struct w2c_env *unused )     { }
void w2c_env_Host_WaitForSignal( struct w2c_env *unused, u32 name, u32 size )   { Sleep( INFINITE ); }
int  Say_Box( const char *text )                            { fprintf( stderr, "%s\n", text ); return 1; }
void w2c_env_Host_Say( struct w2c_env *unused, u32 text, u32 goesOn )           { Say_Box( At( text ) ); }
void w2c_env_Host_Ask( struct w2c_env *unused, u32 agent, u32 url, u32 post, u32 type, u32 status, u32 body, u32 size )
{
    Word( status ) = Word( body ) = Word( size ) = 0;
}

/* ===== For threads.c (before.h) ===== */

int pause( void )
{
    Sleep( INFINITE );
    return 0;
}

long sysconf( int unused )
{
    SYSTEM_INFO info;

    GetSystemInfo( &info );
    return info.dwNumberOfProcessors;
}
