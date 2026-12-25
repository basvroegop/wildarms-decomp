// say.c -- messages in a box for the 64-bit program
//
// As with the 32-bit one the box comes from a new run of the program, "wildarms --message TEXT": whatever state this one is in, that one starts clean.
#include <errno.h>
#include <limits.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>
#include "outside.h"

extern char **environ;

int Say_Box( const char *text )
{
    if ( Sdl_ShowBox( text ) ) {
        return 1;
    }
    unsetenv( "LD_PRELOAD" );                   // Steam's, for games; these are programs of the system
    unsetenv( "LD_LIBRARY_PATH" );
#ifdef __APPLE__
    execlp( "osascript", "osascript", "-e", "on run words", "-e", "display alert \"Wild Arms\" message (item 1 of words)", "-e", "end run", text, NULL );
#else
    execlp( "kdialog", "kdialog", "--title", "Wild Arms", "--error", text, NULL );
    execlp( "zenity", "zenity", "--error", "--title", "Wild Arms", "--text", text, NULL );
#endif
    return 1;
}

// goesOn: waits until the player has read it. If not, the caller ends right after.
void w2c_env_Host_Say( struct w2c_env *unused, u32 text, u32 goesOn )
{
    char                path[PATH_MAX];
    char *const         words[] = { "wildarms", "--message", At( text ), NULL };
    int                 length = Files_Program( path, sizeof( path ) - 1 );
    posix_spawnattr_t   how;
    sigset_t            none;
    pid_t               child;

    if ( !length ) {
        return;
    }
    path[length] = 0;
    fflush( stderr );
    sigemptyset( &none );
#ifndef __APPLE__                               // there a program that has a window cannot become another one
    if ( !goesOn ) {
        sigprocmask( SIG_SETMASK, &none, NULL );
        execv( path, words );                   // whoever waits for the game, Steam for one, waits for the box too
    }
#endif
    posix_spawnattr_init( &how );
    posix_spawnattr_setsigmask( &how, &none );
    posix_spawnattr_setflags( &how, POSIX_SPAWN_SETSIGMASK );
    if ( !posix_spawn( &child, path, NULL, &how, words, environ ) && goesOn ) {
        while ( waitpid( child, NULL, 0 ) < 0 && errno == EINTR ) {
        }
    }
    posix_spawnattr_destroy( &how );
}
