// say.c -- messages in a box for the 64-bit program
//
// On Android there is no other program. A warning goes into SDL2's box, and that thread waits until it has been read. For the end the text goes to the app's page, which
// comes up when the game is gone (android.c).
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
#include "places.h"

extern char **environ;

int Say_Box( const char *text )
{
    if ( Sdl_ShowBox( text ) ) {
        return 1;
    }
    unsetenv( "LD_PRELOAD" );                   // Steam's, for games; these are programs of the system
    unsetenv( "LD_LIBRARY_PATH" );
#ifdef __APPLE__
    execlp( "osascript", "osascript", "-e", "on run argv", "-e", "display alert \"" GAME_TITLE "\" message (item 1 of argv)", "-e", "end run", text, NULL );
#else
    execlp( "kdialog", "kdialog", "--title", GAME_TITLE, "--error", text, NULL );
    execlp( "zenity", "zenity", "--error", "--title", GAME_TITLE, "--text", text, NULL );
#endif
    return 1;
}

// goesOn: waits until the player has read it. If not, the caller ends right after.
#ifdef __ANDROID__
void Say_InBox( const char *text, int goesOn )
{
    if ( !goesOn && Android_IsApp() ) {
        Android_Ended( text );
    } else {
        fflush( stderr );
        Sdl_ShowBox( text );
    }
}
#else
void Say_InBox( const char *text, int goesOn )
{
    char                path[PATH_MAX];
    char *const         words[] = { "wildarms", "--message", (char *)text, NULL };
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
#endif

void w2c_env_Host_Say( struct w2c_env *unused, u32 text, u32 goesOn )
{
    Say_InBox( At( text ), goesOn );
}
