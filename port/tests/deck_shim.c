// deck_shim.c -- the rest of the machine, for deck.py: disks that fail, screens of another pace, controllers that come and go
//
// A 32-bit library that is loaded before the port (LD_PRELOAD) and stands between it and the C library and SDL2. What it
// does is chosen with variables:
//
//     SHIM_CARD=kill:N       ends the program, as a flat battery would, before the Nth call that changes a card's file
//     SHIM_CARD=full, sync, name     the disk is full, does not keep what is written, does not put a file in place
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define REAL( name )    static __typeof__( &name ) real; if ( !real ) { real = (__typeof__( &name ))dlsym( RTLD_NEXT, #name ); }

/* ===== The disk ===== */

// The next call that changes a card: ends the program when its turn has come. Returns the error it is to give, or 0.
static int CardFault( const char *kind, int error )
{
    static int  calls;
    const char  *fault = getenv( "SHIM_CARD" );

    if ( !fault ) {
        return 0;
    }
    if ( !strncmp( fault, "kill:", 5 ) && ++calls == atoi( fault + 5 ) ) {
        kill( getpid(), SIGKILL );
        pause();
    }
    return strcmp( fault, kind ) ? 0 : error;
}

static int IsCard( int fd )
{
    char    link[40], path[512];
    ssize_t length;

    snprintf( link, sizeof( link ), "/proc/self/fd/%d", fd );
    length = readlink( link, path, sizeof( path ) - 1 );
    path[length < 0 ? 0 : length] = 0;
    return strstr( path, ".mcd" ) != NULL;
}

ssize_t write( int fd, const void *data, size_t size )
{
    REAL( write );
    if ( size >= 0x4000 && IsCard( fd ) ) {
        // in two halves, so that the program can also end with half a file
        if ( CardFault( "full", 1 ) ) {
            static int half;

            half = !half;
            if ( half ) {
                return real( fd, data, size / 2 );
            }
            errno = ENOSPC;
            return -1;
        }
        if ( size > 0x10000 ) {
            size = 0x10000;
        }
    }
    return real( fd, data, size );
}

int fsync( int fd )
{
    int error = IsCard( fd ) ? CardFault( "sync", EIO ) : 0;

    REAL( fsync );
    if ( error ) {
        errno = error;
        return -1;
    }
    return real( fd );
}

int rename( const char *from, const char *to )
{
    int error = strstr( to, ".mcd" ) ? CardFault( "name", EACCES ) : 0;

    REAL( rename );
    if ( error ) {
        errno = error;
        return -1;
    }
    return real( from, to );
}
