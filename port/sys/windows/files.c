// files.c -- for Windows, in place of port/sys/files.c: files written so that there is never half a file
//
// As on Linux: the new file is written beside the old one, brought to the disk, and then takes its name, while the folder
// is locked for other copies of this program. Windows cannot lock a folder, so a file in it, "lock", stands for it.
#include <windows.h>
#include <errno.h>
#include <fcntl.h>
#include <io.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../port.h"
#include "host.h"

int File_WriteAll( int fd, const void *data, unsigned size )
{
    return _write( fd, data, size ) == (int)size;
}

// The file a path leads to, through links; it may not be there yet.
static void FollowLinks( const char *path, char *target )
{
    HANDLE  file = CreateFileA( path, FILE_READ_ATTRIBUTES, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                                OPEN_EXISTING, 0, NULL );
    DWORD   length = 0;

    if ( file != INVALID_HANDLE_VALUE ) {
        length = GetFinalPathNameByHandleA( file, target, PATH_MAX, FILE_NAME_NORMALIZED );
        CloseHandle( file );
    }
    if ( !length || length >= PATH_MAX ) {
        snprintf( target, PATH_MAX, "%s", path );
    } else if ( !strncmp( target, "\\\\?\\", 4 ) && target[5] == ':' ) {
        memmove( target, target + 4, length - 3 );          // "\\?\C:\...": the plain form
    }
}

// The folder, for flock (posix.c) and close; -1 when nothing can be written there.
int File_OpenFolder( const char *path, char *target )
{
    char    lock[PATH_MAX + 8];
    char    *p, *name;

    FollowLinks( path, target );
    snprintf( lock, sizeof( lock ), "%s", target );
    for ( p = name = lock; *p; p++ ) {
        name = *p == '/' || *p == '\\' ? p + 1 : name;
    }
    strcpy( name, "lock" );
    return _open( lock, _O_RDWR | _O_CREAT | _O_BINARY | _O_NOINHERIT, 0600 );
}

int File_Replace( const char *target, int folder, const void *data, unsigned size )
{
    char    temp[PATH_MAX + 8];
    int     fd, done = 0, wrong;

    snprintf( temp, sizeof( temp ), "%s.tmp", target );
    fd = _open( temp, _O_WRONLY | _O_CREAT | _O_TRUNC | _O_BINARY | _O_NOINHERIT, 0600 );
    if ( fd >= 0 ) {
        done = File_WriteAll( fd, data, size ) && !fsync( fd );
        done = !_close( fd ) && done && !rename( temp, target );
    }
    wrong = errno;
    if ( !done ) {
        _unlink( temp );
    }
    errno = wrong;
    return done;
}

// The player's folder Saved Games is closed to other users, and so is every file that is made in it.
int File_ReplaceSecret( const char *target, int folder, const void *data, unsigned size )
{
    return File_Replace( target, folder, data, size );
}
