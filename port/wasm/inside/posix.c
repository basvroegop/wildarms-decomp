// posix.c -- for the 64-bit program: what port/sys/ uses of Linux and WASI does not have, and the program's beginning
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "host.h"
#include "port.h"

// what a clock is in WASI's C library: its number in the calls to the outside (files.c, ClockOf)
struct __clockid {
    unsigned number;
};
const struct __clockid _CLOCK_THREAD_CPUTIME_ID = { 3 };

int Port_OnMac( void )
{
    static int system = -1;

    if ( system < 0 ) {
        system = Host_System();
    }
    return system == SYSTEM_MAC;
}

// WASI starts every program in "/". Relative paths are to mean what they mean to the player.
__attribute__(( constructor )) static void GoToFolder( void )
{
    char folder[PATH_MAX];

    if ( Host_Folder( folder, sizeof( folder ) ) ) {
        chdir( folder );
    }
}

char *realpath( const char *path, char *to )
{
    char    whole[PATH_MAX];
    int     wrong;

    if ( *path != '/' && getcwd( whole, sizeof( whole ) ) && strlen( whole ) + strlen( path ) + 2 <= sizeof( whole ) ) {
        strcat( strcat( whole, "/" ), path );
        path = whole;
    }
    wrong = Host_RealPath( path, to, PATH_MAX );
    if ( wrong ) {
        errno = wrong;
        return NULL;
    }
    return to;
}

int dup3( int from, int to, int flags )
{
    int wrong = Host_SameFile( from, to );

    if ( wrong ) {
        errno = wrong;
        return -1;
    }
    return to;
}

// WASI's library knows no time but UTC,
struct tm *localtime( const time_t *time )
{
    static struct tm    result;
    time_t              there = *time + Host_ZoneOffset( *time );

    return gmtime_r( &there, &result );
}

// and of a machine nothing but how large its pages are.
long sysconf( int what )
{
    if ( what == _SC_NPROCESSORS_ONLN ) {
        return Host_Processors();
    }
    if ( what == _SC_PAGESIZE ) {
        return 0x10000;
    }
    errno = EINVAL;
    return -1;
}

// The two that port/wasm.mk puts in place of instructions of the threads: this keeps the linker from leaving them out.
__attribute__(( export_name( "Inside_Threads" ) )) int Inside_Threads( volatile int *word )
{
    return Host_Wait( word, 0, 0 ) + Host_Wake( word, 0 );
}
