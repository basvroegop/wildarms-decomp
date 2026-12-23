// unistd.h -- for Windows: what its C library lacks (windows/posix.c)
#ifndef PORT_WINDOWS_UNISTD_H
#define PORT_WINDOWS_UNISTD_H

#include_next <unistd.h>
#include <sys/types.h>

ssize_t pread( int file, void *data, size_t size, off_t at );
int     fsync( int file );
int     dup3( int from, int to, int flags );
int     faccessat( int folder, const char *name, int mode, int flags );
ssize_t readlink( const char *link, char *path, size_t size );  // only "/proc/self/exe": this program

// ends the program at once: Windows' own _exit asks every library to clean up, and a driver may wait there for ever
#define _exit           Windows_Exit
void    Windows_Exit( int code ) __attribute__(( noreturn ));

#endif
