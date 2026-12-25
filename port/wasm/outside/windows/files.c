// files.c -- for Windows, in place of port/wasm/outside/files.c, which says what WASI is: files, folders, clocks and the command line for the inside
//
// Paths. Inside they are as the 32-bit program for Windows has them, "C:/folder/name" or, on another machine, "\\server/folder/name". WASI's library knows only paths
// that begin with a / as whole ones, and puts the folder it is in before all others: "C:/games/C:/folder/name". Windows allows no : in a name, so the last disk in a path
// is where it begins (Path). The folder it is in at first is Host_Folder's.
//
// Files have the same numbers inside and here. A folder has none in Windows' C library, so those that are open get FOLDERS_FROM and up. A lock on a folder is one on
// the file "lock" in it, as the 32-bit program has it (port/sys/windows/files.c): both can run beside each other.
#include <windows.h>
#include <ctype.h>
#include <direct.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <limits.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "outside.h"
#include "../../../sys/windows/host.h"

#define ROOT            3
#define FOLDERS_FROM    0x4000
#define FOLDERS         32
#define ROOM            PATH_MAX
#define WASI( name )    u32 w2c_wasi__snapshot__preview1_##name
#define UNUSED          struct w2c_wasi__snapshot__preview1 *unused
#define RESULT( done )  ( ( done ) < 0 ? Wrong() : 0 )

static struct {
    char    path[ROOM];                         // "": free
    int     lock;                               // a file, or 0: none
} folders[FOLDERS];
static pthread_mutex_t  taking = PTHREAD_MUTEX_INITIALIZER;

#define IsFolder( file )    ( ( file ) >= FOLDERS_FROM && ( file ) < FOLDERS_FROM + FOLDERS )
#define FolderOf( file )    ( &folders[( file ) - FOLDERS_FROM] )

/* ===== Their numbers ===== */

static u32 Wrong( void )
{
    static const struct { int ours; u32 theirs; } numbers[] = {
        { EACCES, 2 }, { EBADF, 8 }, { EEXIST, 20 }, { EINVAL, 28 }, { EIO, 29 }, { EISDIR, 31 }, { EMFILE, 33 }, { ENAMETOOLONG, 37 }, { ENOENT, 44 }, { ENOMEM, 48 },
        { ENOSPC, 51 }, { ENOTDIR, 54 }, { ENOTEMPTY, 55 }, { ENOTSUP, 58 }, { EPERM, 63 }, { EPIPE, 64 }, { ESPIPE, 70 }
    };
    unsigned i;

    for ( i = 0; i < sizeof( numbers ) / sizeof( *numbers ); i++ ) {
        if ( numbers[i].ours == errno ) {
            return numbers[i].theirs;
        }
    }
    return 29;
}

static u32 No( int number )
{
    errno = number;
    return Wrong();
}

/* ===== Paths ===== */

static int IsDisk( const char *at )
{
    return ( isalpha( (unsigned char)at[0] ) && at[1] == ':' && ( at[2] == '/' || !at[2] ) ) || ( at[0] == '\\' && at[1] == '\\' );
}

static char *Path( u32 folder, u32 text, u32 length, char *to )
{
    char    whole[2 * ROOM + 2];
    int     from;

    snprintf( whole, sizeof( whole ), "%s/%.*s", IsFolder( folder ) ? FolderOf( folder )->path : "", (int)( length < ROOM ? length : ROOM ), (const char *)At( text ) );
    for ( from = strlen( whole ) - 1; from > 0 && !( whole[from - 1] == '/' && IsDisk( whole + from ) ); from-- ) {
    }
    snprintf( to, ROOM, "%s%s", whole + from, whole[from] != '\\' && whole[from + 1] == ':' && !whole[from + 2] ? "/" : "" );
    return to;
}

// Windows' own spelling of a path, for the inside; its length
static u32 GivePath( const char *path, char *to, u32 size )
{
    char spelt[ROOM];

    if ( !strncmp( path, "\\\\?\\UNC\\", 8 ) ) {
        snprintf( spelt, sizeof( spelt ), "\\\\%s", path + 8 );
    } else {
        snprintf( spelt, sizeof( spelt ), "%s", path + ( strncmp( path, "\\\\?\\", 4 ) ? 0 : 4 ) );
    }
    if ( strlen( spelt ) >= size ) {
        return 0;
    }
    strcpy( to, spelt );
    Windows_TurnSlashes( to + ( to[0] == '\\' && to[1] == '\\' ? 2 : 0 ) );
    return strlen( to );
}

u32 w2c_env_Host_Folder( struct w2c_env *unused, u32 to, u32 size )
{
    char path[ROOM];

    return _getcwd( path, sizeof( path ) ) ? GivePath( path, At( to ), size ) : 0;
}

int Files_Program( char *to, int size )
{
    char    path[ROOM];
    DWORD   length = GetModuleFileNameA( NULL, path, sizeof( path ) );

    return length && length < sizeof( path ) ? GivePath( path, to, size ) : 0;
}

u32 w2c_env_Host_ProgramFile( struct w2c_env *unused, u32 to, u32 size )
{
    return Files_Program( At( to ), size );
}

// where links lead
u32 w2c_env_Host_RealPath( struct w2c_env *unused, u32 path, u32 to, u32 size )
{
    char    name[ROOM], real[ROOM];
    HANDLE  file = CreateFileA( Path( ROOT, path, strlen( At( path ) ), name ), FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                                OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL );
    DWORD   length;

    if ( file == INVALID_HANDLE_VALUE ) {
        return RESULT( Windows_Failed() );
    }
    length = GetFinalPathNameByHandleA( file, real, sizeof( real ), FILE_NAME_NORMALIZED );
    CloseHandle( file );
    if ( !length || length >= sizeof( real ) ) {            // some disks have no such name: then it is the one that was asked for
        strcpy( real, name );
    }
    return GivePath( real, At( to ), size ) ? 0 : No( ENAMETOOLONG );
}

/* ===== The program's beginning and end ===== */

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
    _exit( code );                              // posix.c: at once
}

/* ===== Clocks: port/sys/windows/threads.c ===== */

// 0: the clock on the wall; all others: the time the machine was awake. What a thread has worked Windows counts in steps of 15 ms, so that is not given.
static u64 Now( u32 clock )
{
    struct timespec now;

    clock_gettime( clock ? CLOCK_MONOTONIC : CLOCK_REALTIME, &now );
    return now.tv_sec * 1000000000ull + now.tv_nsec;
}

WASI( clock_time_get )( UNUSED, u32 clock, u64 precision, u32 to )
{
    DoubleWord( to ) = Now( clock );
    return 0;
}

// seconds that the clock on the wall is ahead of UTC at that time
u32 w2c_env_Host_ZoneOffset( struct w2c_env *unused, u64 at )
{
    time_t      time = at;
    struct tm   *there = localtime( &time );

    return there ? _mkgmtime( there ) - time : 0;
}

// Waits for the first to come of several times: port/wasm/outside/files.c.
WASI( poll_oneoff )( UNUSED, u32 wanted, u32 events, u32 count, u32 happened )
{
    enum { WANTED_SIZE = 48, EVENT_SIZE = 32 };
    u64     least = ~0ull;
    u32     i, first = wanted;

    for ( i = 0; i < count; i++ ) {
        u32 at = wanted + i * WANTED_SIZE;
        u64 time = DoubleWord( at + 24 );

        if ( *(uint8_t *)At( at + 8 ) != 0 ) {
            return No( ENOTSUP );
        }
        if ( Word( at + 40 ) & 1 ) {                        // the time at which, not how long
            u64 now = Now( Word( at + 16 ) );

            time = time > now ? time - now : 0;
        }
        if ( time < least ) {
            least = time;
            first = at;
        }
    }
    if ( count ) {
        struct timespec left = { .tv_sec = least / 1000000000, .tv_nsec = least % 1000000000 };

        if ( least ) {
            nanosleep( &left, NULL );
        }
        memset( At( events ), 0, EVENT_SIZE );
        DoubleWord( events ) = DoubleWord( first );
    }
    Word( happened ) = count > 0;
    return 0;
}

/* ===== Open files ===== */

WASI( fd_close )( UNUSED, u32 file )
{
    if ( IsFolder( file ) ) {
        if ( FolderOf( file )->lock ) {
            close( FolderOf( file )->lock );                // and with it the lock
        }
        FolderOf( file )->path[0] = 0;
        return 0;
    }
    return RESULT( close( file ) );
}

WASI( fd_renumber )( UNUSED, u32 from, u32 to )             { return _dup2( from, to ) < 0 || close( from ) ? Wrong() : 0; }
WASI( fd_advise )( UNUSED, u32 file, u64 at, u64 size, u32 how )      { return 0; }
WASI( fd_sync )( UNUSED, u32 file )                         { return IsFolder( file ) ? 0 : RESULT( fsync( file ) ); }

u32 w2c_env_Host_SameFile( struct w2c_env *unused, u32 from, u32 to )
{
    return RESULT( _dup2( from, to ) );
}

// a list of pieces: address and size of each
static u32 Move( u32 file, u32 list, u32 count, int isWrite, u32 to )
{
    u32 all = 0, i;

    for ( i = 0; i < count; i++ ) {
        void    *piece = At( Word( list + i * 8 ) );
        u32     size = Word( list + i * 8 + 4 );
        int     n = !size ? 0 : isWrite ? _write( file, piece, size ) : _read( file, piece, size );

        if ( n < 0 ) {
            if ( all ) {
                break;
            }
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
    ssize_t n = count ? pread( file, At( Word( list ) ), Word( list + 4 ), at ) : 0;

    Word( to ) = n < 0 ? 0 : n;
    return RESULT( n );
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

static int KindOf( u32 file )                   // 3: a folder, 4: a file, 2: something else, such as a terminal
{
    return file == ROOT || IsFolder( file ) ? 3 : GetFileType( (HANDLE)_get_osfhandle( file ) ) == FILE_TYPE_DISK ? 4 : 2;
}

// Whether files can be made in it. "/", from which all paths go, passes.
static int MayWrite( u32 file )
{
    HANDLE  folder;

    if ( !IsFolder( file ) ) {
        return 1;
    }
    folder = CreateFileA( FolderOf( file )->path, FILE_ADD_FILE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                          FILE_FLAG_BACKUP_SEMANTICS, NULL );
    if ( folder == INVALID_HANDLE_VALUE ) {
        return 0;
    }
    CloseHandle( folder );
    return 1;
}

WASI( fd_fdstat_get )( UNUSED, u32 file, u32 to )
{
    enum { SEEK = 1 << 2, TELL = 1 << 5, WRITE = 1 << 6 };
    int     kind = KindOf( file );
    DWORD   mode;

    if ( kind != 3 && _get_osfhandle( file ) == -1 ) {
        return 8;
    }
    memset( At( to ), 0, 24 );
    *(uint8_t *)At( to ) = kind;
    // what may be done with it: all, but no seeking in a terminal; and with files in it
    DoubleWord( to + 8 ) = kind == 2 && GetConsoleMode( (HANDLE)_get_osfhandle( file ), &mode ) ? ~(u64)( SEEK | TELL ) : ~0ull;
    DoubleWord( to + 16 ) = MayWrite( file ) ? ~0ull : ~(u64)WRITE;
    return 0;
}

WASI( fd_fdstat_set_flags )( UNUSED, u32 file, u32 flags )  { return 0; }

static u32 GiveStatus( const struct stat *status, u32 to )
{
    int i;

    memset( At( to ), 0, 64 );
    DoubleWord( to + 8 ) = status->st_ino;
    DoubleWord( to + 16 ) = S_ISDIR( status->st_mode ) ? 3 : 4;
    DoubleWord( to + 24 ) = 1;
    DoubleWord( to + 32 ) = status->st_size;
    for ( i = 0; i < 3; i++ ) {
        DoubleWord( to + 40 + i * 8 ) = status->st_mtim.tv_sec * 1000000000ull + status->st_mtim.tv_nsec;
    }
    return 0;
}

WASI( fd_filestat_get )( UNUSED, u32 file, u32 to )
{
    struct stat status;

    if ( KindOf( file ) == 2 ) {
        memset( At( to ), 0, 64 );
        DoubleWord( to + 16 ) = 2;
        return 0;
    }
    return ( IsFolder( file ) ? stat( FolderOf( file )->path, &status ) : fstat( file, &status ) ) ? Wrong() : GiveStatus( &status, to );
}

u32 w2c_env_Host_SetMode( struct w2c_env *unused, u32 file, u32 mode )
{
    return 0;                                   // the player's folder Saved Games is closed to other users, and so is every file that is made in it
}

// Of a folder: the inside locks nothing else. It is held until the folder is closed.
u32 w2c_env_Host_Lock( struct w2c_env *unused, u32 file, u32 how )
{
    char    name[ROOM + 8];
    int     lock;

    if ( !IsFolder( file ) ) {
        return flock( file, how );
    }
    snprintf( name, sizeof( name ), "%s/lock", FolderOf( file )->path );
    lock = _open( name, _O_RDWR | _O_CREAT | _O_BINARY | _O_NOINHERIT, 0600 );
    if ( lock < 0 ) {
        return -1;
    }
    if ( flock( lock, how ) ) {
        close( lock );
        return -1;
    }
    FolderOf( file )->lock = lock;
    return 0;
}

/* ===== Folders ===== */

// the folders that are open at the start
WASI( fd_prestat_get )( UNUSED, u32 file, u32 to )
{
    if ( file != ROOT ) {
        return 8;
    }
    Word( to ) = 0;                                         // a folder
    Word( to + 4 ) = 1;                                     // so long is its name
    return 0;
}

WASI( fd_prestat_dir_name )( UNUSED, u32 file, u32 to, u32 size )
{
    *(char *)At( to ) = '/';
    return 0;
}

// The entries of a folder from number "from" on, as many as fit: the last one may be cut off, and is asked for again then.
WASI( fd_readdir )( UNUSED, u32 file, u32 to, u32 size, u64 from, u32 used )
{
    enum { HEAD = 24 };
    WIN32_FIND_DATAW    entry;
    wchar_t             pattern[ROOM];
    HANDLE              folder;
    u64                 number = 0;
    u32                 n = 0;

    if ( !IsFolder( file ) ) {
        return No( ENOTDIR );
    }
    if ( !MultiByteToWideChar( CP_ACP, 0, FolderOf( file )->path, -1, pattern, ROOM - 2 ) ) {
        return No( ENAMETOOLONG );
    }
    wcscat( pattern, L"/*" );
    folder = FindFirstFileW( pattern, &entry );
    if ( folder == INVALID_HANDLE_VALUE ) {
        return RESULT( Windows_Failed() );
    }
    do {
        uint8_t head[HEAD] = { 0 };
        char    name[4 * MAX_PATH];
        int     length = WideCharToMultiByte( CP_ACP, 0, entry.cFileName, -1, name, sizeof( name ), NULL, NULL ) - 1;
        u32     part;

        if ( length < 0 || number++ < from ) {
            continue;
        }
        *(u64 *)&head[0] = number;
        *(u64 *)&head[8] = number;
        *(u32 *)&head[16] = length;
        head[20] = entry.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? 3 : 4;
        part = size - n < HEAD ? size - n : HEAD;
        memcpy( At( to + n ), head, part );
        n += part;
        part = size - n < (u32)length ? size - n : (u32)length;
        memcpy( At( to + n ), name, part );
        n += part;
    } while ( n < size && FindNextFileW( folder, &entry ) );
    FindClose( folder );
    Word( used ) = n;
    return 0;
}

static u32 OpenFolder( const char *name, u32 to )
{
    int i;

    pthread_mutex_lock( &taking );
    for ( i = 0; i < FOLDERS && folders[i].path[0]; i++ ) {
    }
    if ( i < FOLDERS ) {
        strcpy( folders[i].path, name );
        folders[i].lock = 0;
    }
    pthread_mutex_unlock( &taking );
    if ( i == FOLDERS ) {
        return No( EMFILE );
    }
    Word( to ) = FOLDERS_FROM + i;
    return 0;
}

/* ===== By their names ===== */

WASI( path_open )( UNUSED, u32 folder, u32 follow, u32 path, u32 length, u32 how, u64 rights, u64 inherited, u32 flags, u32 to )
{
    enum { MAY_READ = 1 << 1, MAY_WRITE = 1 << 6 };
    char        name[ROOM];
    struct stat status;
    int         file, is, mode = rights & MAY_WRITE ? rights & MAY_READ ? _O_RDWR : _O_WRONLY : _O_RDONLY;

    is = !stat( Path( folder, path, length, name ), &status );
    if ( is && S_ISDIR( status.st_mode ) ) {
        return OpenFolder( name, to );
    }
    if ( how & 2 ) {                                        // it had to be a folder
        return is ? No( ENOTDIR ) : Wrong();
    }
    mode |= ( how & 1 ? _O_CREAT : 0 ) | ( how & 4 ? _O_EXCL : 0 ) | ( how & 8 ? _O_TRUNC : 0 ) | ( flags & 1 ? _O_APPEND : 0 );
    file = _open( name, mode | _O_BINARY | _O_NOINHERIT, 0600 );
    if ( file < 0 ) {
        return Wrong();
    }
    Word( to ) = file;
    return 0;
}

WASI( path_filestat_get )( UNUSED, u32 folder, u32 follow, u32 path, u32 length, u32 to )
{
    char        name[ROOM];
    struct stat status;

    return stat( Path( folder, path, length, name ), &status ) ? Wrong() : GiveStatus( &status, to );
}

WASI( path_readlink )( UNUSED, u32 folder, u32 path, u32 length, u32 to, u32 size, u32 used )
{
    return No( EINVAL );                                    // Windows follows them by itself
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

    return RESULT( rename( Path( folder, path, length, name ), Path( toFolder, toPath, toLength, toName ) ) );     // posix.c: again, when a scanner holds it
}
