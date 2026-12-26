// files.c -- files, folders, clocks and the command line for the inside of the 64-bit program
//
// Inside is WASI's C library (wasi-libc). It asks for these by the functions of "WASI preview 1", whose numbers and structures are written down in
// its header wasi/wasip1.h. A file has the same number inside and here. WASI has no folder to be in and no "/": a program is given folders
// that are open already. Ours is given one, "/", as file 3, and port/wasm/inside/posix.c tells the library in which folder it is.
#define _FILE_OFFSET_BITS 64
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <time.h>
#include <unistd.h>
#ifdef __APPLE__
#include <mach-o/dyld.h>
#endif
#include "outside.h"

#define ROOT            3
#define WASI( name )    u32 w2c_wasi__snapshot__preview1_##name
#define UNUSED          struct w2c_wasi__snapshot__preview1 *unused
#define PATH_ROOM       ( PATH_MAX + 1 )

// "/" has number 3 inside. Here too, as a rule: it is opened before anything else. Should a system's library have been earlier, that one keeps its 3, and
// so no file of ours ever gets that number.
static int  root = ROOT;

// An app on Android may go through "/" and not read it (read in Android's rules, not tried on a device), and to begin a path there no more is needed.
#ifdef __ANDROID__
#define ROOT_HOW    ( O_PATH | O_DIRECTORY | O_CLOEXEC )
#else
#define ROOT_HOW    ( O_RDONLY | O_DIRECTORY | O_CLOEXEC )
#endif

#define Folder( number )    ( (number) == ROOT ? root : (int)( number ) )

__attribute__(( constructor )) static void OpenRoot( void )
{
    root = open( "/", ROOT_HOW );
}

extern char **environ;

/* ===== Their numbers ===== */

static u32 Wrong( void )
{
    static const struct { int ours; u32 theirs; } numbers[] = {
        { E2BIG, 1 }, { EACCES, 2 }, { EAGAIN, 6 }, { EBADF, 8 }, { EBUSY, 10 }, { EEXIST, 20 }, { EFBIG, 22 }, { EINTR, 27 },
        { EINVAL, 28 }, { EIO, 29 }, { EISDIR, 31 }, { ELOOP, 32 }, { EMFILE, 33 }, { ENAMETOOLONG, 37 }, { ENFILE, 41 }, { ENOENT, 44 },
        { ENOLCK, 46 }, { ENOMEM, 48 }, { ENOSPC, 51 }, { ENOSYS, 52 }, { ENOTDIR, 54 }, { ENOTEMPTY, 55 }, { ENOTSUP, 58 }, { EPERM, 63 },
        { EPIPE, 64 }, { EROFS, 69 }, { ESPIPE, 70 }, { ETXTBSY, 74 }, { EXDEV, 75 }
    };
    unsigned i;

    for ( i = 0; i < sizeof( numbers ) / sizeof( *numbers ); i++ ) {
        if ( numbers[i].ours == errno ) {
            return numbers[i].theirs;
        }
    }
    return 29;
}

#define RESULT( done )  ( ( done ) < 0 ? Wrong() : 0 )

static int KindOf( mode_t mode )
{
    return S_ISREG( mode ) ? 4 : S_ISDIR( mode ) ? 3 : S_ISCHR( mode ) ? 2 : S_ISBLK( mode ) ? 1 : S_ISLNK( mode ) ? 7 : S_ISSOCK( mode ) ? 6 : 0;
}

// A path has no 0 behind it. Those from "/" come without it.
static char *Path( u32 text, u32 length, char *to )
{
    snprintf( to, PATH_ROOM, "%.*s", (int)( length < PATH_MAX ? length : PATH_MAX ), (const char *)At( text ) );
    return *to ? to : strcpy( to, "." );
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
WASI( environ_get )( UNUSED, u32 places, u32 room )         { return GiveTexts( environ, places, room ); }
WASI( environ_sizes_get )( UNUSED, u32 count, u32 size )    { return GiveSizes( environ, count, size ); }

void w2c_wasi__snapshot__preview1_proc_exit( UNUSED, u32 code )
{
    _exit( code );                      // other threads may still be at work
}

u32 w2c_env_Host_Folder( struct w2c_env *unused, u32 to, u32 size )
{
    if ( !getcwd( At( to ), size ) ) {
        return 0;
    }
    return strlen( At( to ) );
}

int Files_Program( char *to, int size )
{
#ifdef __APPLE__
    char    path[PATH_MAX];
    u32     room = sizeof( path );
    char    *real = _NSGetExecutablePath( path, &room ) ? NULL : realpath( path, NULL );
    int     length = real && strlen( real ) < size ? strlen( real ) : 0;

    memcpy( to, real, length );
    free( real );
    return length;
#else
    int     length = readlink( "/proc/self/exe", to, size );

    return length > 0 ? length : 0;
#endif
}

u32 w2c_env_Host_ProgramFile( struct w2c_env *unused, u32 to, u32 size )
{
    return Files_Program( At( to ), size );
}

/* ===== Clocks ===== */

// A Mac's CLOCK_MONOTONIC goes on while the machine sleeps, Linux's does not: the game is not to find hours gone by when the lid is opened.
#ifdef __APPLE__
#define CLOCK_AWAKE     CLOCK_UPTIME_RAW
#else
#define CLOCK_AWAKE     CLOCK_MONOTONIC
#endif

static clockid_t ClockOf( u32 number )
{
    static const clockid_t clocks[] = { CLOCK_REALTIME, CLOCK_AWAKE, CLOCK_PROCESS_CPUTIME_ID, CLOCK_THREAD_CPUTIME_ID };

    return clocks[number & 3];
}

static u64 Now( u32 clock )
{
    struct timespec now;

    clock_gettime( ClockOf( clock ), &now );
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
    struct tm   there;

    return localtime_r( &time, &there ) ? there.tm_gmtoff : 0;
}

// Waits for one of several things. Ours only ever waits for a time: the first to come.
WASI( poll_oneoff )( UNUSED, u32 wanted, u32 events, u32 count, u32 happened )
{
    enum { WANTED_SIZE = 48, EVENT_SIZE = 32 };
    u64     least = ~0ull;
    u32     i, first = wanted;

    for ( i = 0; i < count; i++ ) {
        u32 at = wanted + i * WANTED_SIZE;
        u64 time = DoubleWord( at + 24 );

        if ( *(uint8_t *)At( at + 8 ) != 0 ) {
            errno = ENOTSUP;
            return Wrong();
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

        while ( nanosleep( &left, &left ) && errno == EINTR ) {
        }
        memset( At( events ), 0, EVENT_SIZE );
        DoubleWord( events ) = DoubleWord( first );
    }
    Word( happened ) = count > 0;
    return 0;
}

/* ===== Open files ===== */

WASI( fd_close )( UNUSED, u32 file )                        { return RESULT( close( file ) ); }
WASI( fd_renumber )( UNUSED, u32 from, u32 to )             { return dup2( from, to ) < 0 || close( from ) ? Wrong() : 0; }
WASI( fd_advise )( UNUSED, u32 file, u64 at, u64 size, u32 how )      { return 0; }

WASI( fd_sync )( UNUSED, u32 file )
{
#ifdef F_FULLFSYNC
    if ( fcntl( file, F_FULLFSYNC ) >= 0 ) {            // a Mac's fsync leaves it in the disk's own memory
        return 0;
    }
#endif
    return RESULT( fsync( file ) );
}

// a list of pieces: address and size of each
static ssize_t Move( u32 file, u32 list, u32 count, int isWrite, off_t at )
{
    struct iovec    pieces[16];
    u32             i;

    count = count < 16 ? count : 16;
    for ( i = 0; i < count; i++ ) {
        pieces[i].iov_base = At( Word( list + i * 8 ) );
        pieces[i].iov_len = Word( list + i * 8 + 4 );
    }
    if ( count == 0 ) {
        return 0;
    }
    if ( count == 1 && at < 0 ) {
        return isWrite ? write( file, pieces[0].iov_base, pieces[0].iov_len ) : read( file, pieces[0].iov_base, pieces[0].iov_len );
    }
    return at >= 0 ? pread( file, pieces[0].iov_base, pieces[0].iov_len, at ) : isWrite ? writev( file, pieces, count ) : readv( file, pieces, count );
}

static u32 Moved( ssize_t size, u32 to )
{
    Word( to ) = size < 0 ? 0 : size;
    return RESULT( size );
}

WASI( fd_read )( UNUSED, u32 file, u32 list, u32 count, u32 to )                { return Moved( Move( file, list, count, 0, -1 ), to ); }
WASI( fd_write )( UNUSED, u32 file, u32 list, u32 count, u32 to )               { return Moved( Move( file, list, count, 1, -1 ), to ); }
WASI( fd_pread )( UNUSED, u32 file, u32 list, u32 count, u64 at, u32 to )       { return Moved( Move( file, list, count, 0, at ), to ); }

WASI( fd_seek )( UNUSED, u32 file, u64 by, u32 from, u32 to )
{
    static const int    froms[] = { SEEK_SET, SEEK_CUR, SEEK_END };
    off_t               at = lseek( file, by, froms[from % 3] );

    if ( at < 0 ) {
        return Wrong();
    }
    DoubleWord( to ) = at;
    return 0;
}

WASI( fd_fdstat_get )( UNUSED, u32 file, u32 to )
{
    struct stat status;
    int         flags = fcntl( Folder( file ), F_GETFL );

    if ( flags < 0 || fstat( Folder( file ), &status ) ) {
        return Wrong();
    }
    memset( At( to ), 0, 24 );
    *(uint8_t *)At( to ) = KindOf( status.st_mode );
    *(uint16_t *)At( to + 2 ) = ( flags & O_APPEND ? 1 : 0 ) | ( flags & O_NONBLOCK ? 4 : 0 );
    DoubleWord( to + 8 ) = isatty( file ) ? ~0x24ull : ~0ull;               // what may be done with it: all, but no seeking in a terminal
    DoubleWord( to + 16 ) = ~0ull;
    return 0;
}

WASI( fd_fdstat_set_flags )( UNUSED, u32 file, u32 flags )
{
    return RESULT( fcntl( file, F_SETFL, ( flags & 1 ? O_APPEND : 0 ) | ( flags & 4 ? O_NONBLOCK : 0 ) ) );
}

static u64 Nanoseconds( const struct timespec *time )
{
    return time->tv_sec * 1000000000ull + time->tv_nsec;
}

static void GiveStatus( const struct stat *status, u32 to )
{
#ifdef __APPLE__
    const struct timespec *times[] = { &status->st_atimespec, &status->st_mtimespec, &status->st_ctimespec };
#else
    const struct timespec *times[] = { &status->st_atim, &status->st_mtim, &status->st_ctim };
#endif
    int i;

    DoubleWord( to ) = status->st_dev;
    DoubleWord( to + 8 ) = status->st_ino;
    DoubleWord( to + 16 ) = KindOf( status->st_mode );
    DoubleWord( to + 24 ) = status->st_nlink;
    DoubleWord( to + 32 ) = status->st_size;
    for ( i = 0; i < 3; i++ ) {
        DoubleWord( to + 40 + i * 8 ) = Nanoseconds( times[i] );
    }
}

WASI( fd_filestat_get )( UNUSED, u32 file, u32 to )
{
    struct stat status;

    if ( fstat( Folder( file ), &status ) ) {
        return Wrong();
    }
    GiveStatus( &status, to );
    return 0;
}

u32 w2c_env_Host_SetMode( struct w2c_env *unused, u32 file, u32 mode )
{
    return fchmod( file, mode ? mode : 0644 );
}

u32 w2c_env_Host_Lock( struct w2c_env *unused, u32 file, u32 how )
{
    return flock( file, how );                              // LOCK_EX has the same number everywhere
}

/* ===== Folders ===== */

// the folders that are open at the start
WASI( fd_prestat_get )( UNUSED, u32 file, u32 to )
{
    if ( file != ROOT ) {
        errno = EBADF;
        return Wrong();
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
    int             copy = openat( Folder( file ), ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC );
    DIR             *folder = copy < 0 ? NULL : fdopendir( copy );
    struct dirent   *entry;
    u64             number = 0;
    u32             n = 0;

    if ( !folder ) {
        return Wrong();
    }
    while ( n < size && ( entry = readdir( folder ) ) ) {
        uint8_t head[HEAD] = { 0 };
        u32     length = strlen( entry->d_name ), part;

        if ( number++ < from ) {
            continue;
        }
        *(u64 *)&head[0] = number;
        *(u64 *)&head[8] = entry->d_ino;
        *(u32 *)&head[16] = length;
        head[20] = entry->d_type == DT_DIR ? 3 : entry->d_type == DT_REG ? 4 : entry->d_type == DT_LNK ? 7 : 0;
        part = size - n < HEAD ? size - n : HEAD;
        memcpy( At( to + n ), head, part );
        n += part;
        part = size - n < length ? size - n : length;
        memcpy( At( to + n ), entry->d_name, part );
        n += part;
    }
    closedir( folder );
    Word( used ) = n;
    return 0;
}

/* ===== Paths ===== */

WASI( path_open )( UNUSED, u32 folder, u32 follow, u32 path, u32 length, u32 how, u64 rights, u64 inherited, u32 flags, u32 to )
{
    enum { MAY_READ = 1 << 1, MAY_WRITE = 1 << 6 };
    char    name[PATH_ROOM];
    int     file, mode = rights & MAY_WRITE ? rights & MAY_READ ? O_RDWR : O_WRONLY : O_RDONLY;

    mode |= ( how & 1 ? O_CREAT : 0 ) | ( how & 2 ? O_DIRECTORY : 0 ) | ( how & 4 ? O_EXCL : 0 ) | ( how & 8 ? O_TRUNC : 0 );
    mode |= ( flags & 1 ? O_APPEND : 0 ) | ( flags & 4 ? O_NONBLOCK : 0 ) | ( follow & 1 ? 0 : O_NOFOLLOW );
    if ( mode & O_DIRECTORY ) {
        mode = O_RDONLY | O_DIRECTORY;
    }
    file = openat( Folder( folder ), Path( path, length, name ), mode | O_CLOEXEC, 0644 );
    if ( file < 0 ) {
        return Wrong();
    }
    Word( to ) = file;
    return 0;
}

WASI( path_filestat_get )( UNUSED, u32 folder, u32 follow, u32 path, u32 length, u32 to )
{
    char        name[PATH_ROOM];
    struct stat status;

    if ( fstatat( Folder( folder ), Path( path, length, name ), &status, follow & 1 ? 0 : AT_SYMLINK_NOFOLLOW ) ) {
        return Wrong();
    }
    GiveStatus( &status, to );
    return 0;
}

WASI( path_readlink )( UNUSED, u32 folder, u32 path, u32 length, u32 to, u32 size, u32 used )
{
    char name[PATH_ROOM];

    return Moved( readlinkat( Folder( folder ), Path( path, length, name ), At( to ), size ), used );
}

// On Android the group is the device's file managers and a computer at the cable: without the right to write they cannot put a mod into the folder that the game has made for it
#ifdef __ANDROID__
#define FOLDER_MODE     0775
#else
#define FOLDER_MODE     0755
#endif

WASI( path_create_directory )( UNUSED, u32 folder, u32 path, u32 length )
{
    char name[PATH_ROOM];

    return RESULT( mkdirat( Folder( folder ), Path( path, length, name ), FOLDER_MODE ) );
}

WASI( path_unlink_file )( UNUSED, u32 folder, u32 path, u32 length )
{
    char name[PATH_ROOM];

    return RESULT( unlinkat( Folder( folder ), Path( path, length, name ), 0 ) );
}

WASI( path_remove_directory )( UNUSED, u32 folder, u32 path, u32 length )
{
    char name[PATH_ROOM];

    return RESULT( unlinkat( Folder( folder ), Path( path, length, name ), AT_REMOVEDIR ) );
}

WASI( path_rename )( UNUSED, u32 folder, u32 path, u32 length, u32 toFolder, u32 toPath, u32 toLength )
{
    char name[PATH_ROOM], toName[PATH_ROOM];

    return RESULT( renameat( Folder( folder ), Path( path, length, name ), Folder( toFolder ), Path( toPath, toLength, toName ) ) );
}

u32 w2c_env_Host_SameFile( struct w2c_env *unused, u32 from, u32 to )
{
    if ( dup2( from, to ) < 0 ) {
        return Wrong();
    }
    fcntl( to, F_SETFD, FD_CLOEXEC );
    return 0;
}

u32 w2c_env_Host_RealPath( struct w2c_env *unused, u32 path, u32 to, u32 size )
{
    char *real = realpath( At( path ), NULL );

    if ( !real || strlen( real ) >= size ) {
        u32 wrong = real ? 37 : Wrong();

        free( real );
        return wrong;
    }
    strcpy( At( to ), real );
    free( real );
    return 0;
}
