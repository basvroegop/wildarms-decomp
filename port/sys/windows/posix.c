// posix.c -- for Windows: the functions of Linux that port/sys/ uses and Windows lacks (their headers are in include/)
//
// Paths are UTF-8 with / between the folders. wildarms.manifest makes UTF-8 the program's code page, so Windows' own
// functions and its C library take them as they are.
#include <windows.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include "host.h"

#define UNIX_EPOCH      116444736000000000ULL   // 1970, from 1601 in 100 nanoseconds

int Windows_Failed( void )
{
    switch ( GetLastError() ) {
    case ERROR_FILE_NOT_FOUND:
    case ERROR_PATH_NOT_FOUND:
    case ERROR_INVALID_NAME:
    case ERROR_BAD_NETPATH:
        errno = ENOENT;
        break;
    case ERROR_ACCESS_DENIED:
    case ERROR_SHARING_VIOLATION:
    case ERROR_LOCK_VIOLATION:
    case ERROR_WRITE_PROTECT:
        errno = EACCES;
        break;
    case ERROR_DISK_FULL:
    case ERROR_HANDLE_DISK_FULL:
        errno = ENOSPC;
        break;
    case ERROR_FILE_EXISTS:
    case ERROR_ALREADY_EXISTS:
        errno = EEXIST;
        break;
    default:
        errno = EIO;
    }
    return -1;
}

static HANDLE HandleOf( int file )
{
    return (HANDLE)_get_osfhandle( file );
}

/* ===== Files ===== */

static int FillStatus( HANDLE file, struct stat *status )
{
    BY_HANDLE_FILE_INFORMATION  info;
    unsigned long long          time;

    if ( !GetFileInformationByHandle( file, &info ) ) {
        return Windows_Failed();
    }
    time = ( (unsigned long long)info.ftLastWriteTime.dwHighDateTime << 32 | info.ftLastWriteTime.dwLowDateTime ) - UNIX_EPOCH;
    status->st_ino = (unsigned long long)info.nFileIndexHigh << 32 | info.nFileIndexLow;
    status->st_size = (long long)info.nFileSizeHigh << 32 | info.nFileSizeLow;
    status->st_mode = info.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY ? S_IFDIR : S_IFREG;
    status->st_mtim.tv_sec = time / 10000000;
    status->st_mtim.tv_nsec = time % 10000000 * 100;
    return 0;
}

int fileStatus( const char *path, struct stat *status )
{
    HANDLE  file = CreateFileA( path, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                                OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL );      // that flag: folders too
    int     result;

    if ( file == INVALID_HANDLE_VALUE ) {
        return Windows_Failed();
    }
    result = FillStatus( file, status );
    CloseHandle( file );
    return result;
}

int Windows_OpenStatus( int file, struct stat *status )
{
    return FillStatus( HandleOf( file ), status );
}

ssize_t pread( int file, void *data, size_t size, off_t at )
{
    OVERLAPPED  place = { .Offset = (DWORD)at, .OffsetHigh = (DWORD)( at >> 32 ) };
    DWORD       done = 0;

    if ( !ReadFile( HandleOf( file ), data, size, &done, &place ) && GetLastError() != ERROR_HANDLE_EOF ) {
        return Windows_Failed();
    }
    return done;
}

int fsync( int file )
{
    return FlushFileBuffers( HandleOf( file ) ) ? 0 : Windows_Failed();
}

int dup3( int from, int to, int flags )
{
    return _dup2( from, to );
}

// Whether something can be written in a folder: File_OpenFolder (files.c) has just done that.
int faccessat( int folder, const char *name, int mode, int flags )
{
    return 0;
}

// Windows reads ahead by itself.
int posix_fadvise( int file, off_t at, off_t size, int advice )
{
    return 0;
}

int flock( int file, int kind )
{
    OVERLAPPED place = { 0 };

    return LockFileEx( HandleOf( file ), LOCKFILE_EXCLUSIVE_LOCK, 0, 1, 0, &place ) ? 0 : Windows_Failed();
}

// A program that looks at every new file (against viruses, for a backup) can hold it for a moment: then it is tried again.
#undef rename
int Windows_Rename( const char *from, const char *to )
{
    int tries;

    for ( tries = 0; !MoveFileExA( from, to, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH ); tries++ ) {
        if ( Windows_Failed(), errno != EACCES || tries == 50 ) {
            return -1;
        }
        Sleep( 20 );
    }
    return 0;
}

ssize_t readlink( const char *link, char *path, size_t size )
{
    DWORD   length = GetModuleFileNameA( NULL, path, size );
    char    *p;

    if ( !length || length == size ) {
        return -1;
    }
    for ( p = path; *p; p++ ) {
        *p = *p == '\\' ? '/' : *p;
    }
    return length;
}

/* ===== Text ===== */

int Windows_PrintList( FILE *to, const char *format, va_list args )
{
    char    text[8192];
    int     length = vsnprintf( text, sizeof( text ), format, args );

    fwrite( text, 1, length < (int)sizeof( text ) ? length : (int)sizeof( text ) - 1, to );
    return length;
}

int Windows_Print( FILE *to, const char *format, ... )
{
    va_list args;
    int     length;

    va_start( args, format );
    length = Windows_PrintList( to, format, args );
    va_end( args );
    return length;
}

// What asks for a buffer of lines gets none (include/stdio.h).
#undef setvbuf
int Windows_SetBuffer( FILE *file, char *buffer, int kind, size_t size )
{
    return setvbuf( file, buffer, kind == _IOLBF ? _IONBF : kind, size );
}

// A file in the folder for temporary ones, which is read back when it is closed and then goes away.
static struct {
    FILE    *file;
    char    **text;
    size_t  *size;
} memory;

FILE *open_memstream( char **text, size_t *size )
{
    char folder[MAX_PATH + 1], path[MAX_PATH + 1];

    memory.text = text;
    memory.size = size;
    memory.file = GetTempPathA( sizeof( folder ), folder ) && GetTempFileNameA( folder, "wa", 0, path )
                  ? fopen( path, "w+bTD" ) : NULL;
    return memory.file;
}

#undef fclose
int Windows_CloseFile( FILE *file )
{
    if ( file && file == memory.file ) {
        long size = ftell( file );

        *memory.text = calloc( 1, size + 1 );
        rewind( file );
        *memory.size = fread( *memory.text, 1, size, file );
        memory.file = NULL;
    }
    return fclose( file );
}

/* ===== Memory ===== */

static DWORD Protection( int prot )
{
    return prot & PROT_EXEC ? PAGE_EXECUTE_READWRITE : prot & PROT_WRITE ? PAGE_READWRITE : PAGE_READONLY;
}

void *mmap( void *at, size_t size, int prot, int flags, int file, long offset )
{
    void *got = VirtualAlloc( at, size, MEM_RESERVE | MEM_COMMIT, Protection( prot ) );

    if ( !got ) {
        Windows_Failed();
        errno = GetLastError() == ERROR_INVALID_ADDRESS ? EEXIST : ENOMEM;
    }
    return got ? got : MAP_FAILED;
}

int mprotect( void *at, size_t size, int prot )
{
    DWORD old;

    return VirtualProtect( at, size, Protection( prot ), &old ) ? 0 : Windows_Failed();
}

/* ===== Libraries ===== */

static DWORD libraryError;

void *dlopen( const char *path, int flags )
{
    char    native[MAX_PATH * 3];
    char    *p;
    void    *library;

    snprintf( native, sizeof( native ), "%s", path );
    for ( p = native; *p; p++ ) {
        *p = *p == '/' ? '\\' : *p;
    }
    library = LoadLibraryA( native );
    libraryError = GetLastError();
    return library;
}

void *dlsym( void *library, const char *name )
{
    return (void *)GetProcAddress( library, name );
}

char *dlerror( void )
{
    static char text[300];
    size_t      length;

    if ( libraryError == ERROR_MOD_NOT_FOUND ) {
        return "SDL2.dll is not beside the program";
    }
    length = FormatMessageA( FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, libraryError, 0, text,
                             sizeof( text ), NULL );
    while ( length && strchr( "\r\n .", text[length - 1] ) ) {
        text[--length] = 0;
    }
    return text;
}

/* ===== The end ===== */

void Windows_Exit( int code )
{
    fflush( stderr );
    TerminateProcess( GetCurrentProcess(), code );
    for ( ;; ) {
        Sleep( INFINITE );
    }
}
