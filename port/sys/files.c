// files.c -- files that a player cannot do without (the memory cards, the settings): written so that there is never half
// a file, whatever happens to the program or the power
//
// The new file is written beside the old one, brought to the disk, and then takes its name. The folder is locked
// meanwhile: another copy of this program does the same, and whoever comes second finds what the first one wrote.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "port.h"

int File_WriteAll( int fd, const void *data, unsigned size )
{
    const char *at = data;

    while ( size ) {
        ssize_t n = write( fd, at, size );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n <= 0 ) {
            return 0;
        }
        at += n;
        size -= n;
    }
    return 1;
}

// The file a path leads to, through links, so that a link stays a link; and the folder it is in, opened.
int File_OpenFolder( const char *path, char *target )
{
    char    folder[PATH_MAX], *slash;

    if ( !realpath( path, target ) ) {
        strcpy( target, path );
    }
    strcpy( folder, target );
    slash = strrchr( folder, '/' );
    if ( slash ) {
        slash[slash == folder] = 0;
    }
    return open( slash ? folder : ".", O_RDONLY | O_DIRECTORY | O_CLOEXEC );
}

// target and folder come from File_OpenFolder. When it returns 0 the old file is as it was, and errno says why.
static int Replace( const char *target, int folder, const void *data, unsigned size, int mode )
{
    char        temp[PATH_MAX + 8];
    int         fd, done = 0, wrong;

    snprintf( temp, sizeof( temp ), "%s.tmp", target );
    fd = open( temp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600 );
    if ( fd >= 0 ) {
        fchmod( fd, mode );
        done = File_WriteAll( fd, data, size ) && !fsync( fd );
        done = !close( fd ) && done && !rename( temp, target );
    }
    wrong = errno;
    if ( !done ) {
        unlink( temp );
    } else if ( folder >= 0 ) {
        fsync( folder );                    // or the new name may be lost when the power fails
    }
    errno = wrong;
    return done;
}

int File_Replace( const char *target, int folder, const void *data, unsigned size )
{
    struct stat old;

    return Replace( target, folder, data, size, stat( target, &old ) ? 0644 : old.st_mode & 0777 );
}

// The same for what nobody but the player may read, whoever could read the old one.
int File_ReplaceSecret( const char *target, int folder, const void *data, unsigned size )
{
    return Replace( target, folder, data, size, 0600 );
}
