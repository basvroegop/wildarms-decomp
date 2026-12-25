// posix.c -- for the 64-bit program: what port/sys/ uses of Linux and WASI does not have, and the program's beginning
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "host.h"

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

// The two that port/wasm.mk puts in place of instructions of the threads: this keeps the linker from leaving them out.
__attribute__(( export_name( "Inside_Threads" ) )) int Inside_Threads( volatile int *word )
{
    return Host_Wait( word, 0, 0 ) + Host_Wake( word, 0 );
}
