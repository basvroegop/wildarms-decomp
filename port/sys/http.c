// http.c -- one question to a server, with the system's own curl
//
// This is a 32-bit program, and a system for games need not have the 32-bit libraries for a secure connection: a Steam Deck promises none. Nor
// does the port bring its own: what makes a connection safe has to be kept up to date by the system. The program curl is on
// all of them (SteamOS's own package manager needs it), with the system's list of the authorities it trusts.
//
// Every user of a machine can read the command line of a program, so nothing is on it: the address, the name of this program and what is sent
// go in through a pipe, as the lines of a curl configuration. -q: the player's own ~/.curlrc has no say in it; it could turn the look at
// the certificate off.
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <signal.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>
#include "net.h"

#define MOST_BYTES      0x1000000               // of an answer

extern char **environ;

void Http_Say( httpAnswer_t *answer, const char *why )
{
    free( answer->body );
    answer->status = HTTP_NO_ANSWER;
    answer->body = strdup( why );
    answer->size = strlen( why );
}

int Http_IsLocal( const char *url )
{
    static const char *const    local[] = { "http://127.0.0.1", "https://127.0.0.1", "http://localhost", "https://localhost" };
    int                         i;

    for ( i = 0; i < 4; i++ ) {
        int length = strlen( local[i] );

        if ( !strncmp( url, local[i], length ) && ( !url[length] || strchr( ":/", url[length] ) ) ) {
            return 1;
        }
    }
    return 0;
}

// A line of the configuration: name = "value"
static void PutLine( FILE *to, const char *name, const char *value )
{
    fprintf( to, "%s = \"", name );
    for ( ; *value; value++ ) {
        if ( *value == '"' || *value == '\\' ) {
            fputc( '\\', to );
        }
        if ( *value != '\n' && *value != '\r' ) {
            fputc( *value, to );
        }
    }
    fputs( "\"\n", to );
}

static char *Configuration( const char *agent, const char *url, const char *post, const char *type, size_t *size )
{
    char    *text = NULL, header[200];
    FILE    *to = open_memstream( &text, size );

    fputs( "silent\ngloboff\nconnect-timeout = 10\nmax-time = 30\n", to );
    fprintf( to, "max-filesize = %d\n", MOST_BYTES );
    PutLine( to, "proto", Http_IsLocal( url ) ? "=http,https" : "=https" );
    PutLine( to, "user-agent", agent );
    PutLine( to, "url", url );
    if ( post ) {
        snprintf( header, sizeof( header ), "Content-Type: %s", type ? type : "application/x-www-form-urlencoded" );
        PutLine( to, "header", header );
        PutLine( to, "data-raw", post );
    }
    fputs( "write-out = \"\\n%{http_code}\"\n", to );
    fclose( to );
    return text;
}

// This program's surroundings without what Steam puts there for games: curl is a program of the system.
static char **Surroundings( void )
{
    static const char *const    without[] = { "LD_PRELOAD=", "LD_LIBRARY_PATH=", "LD_AUDIT=", "SSLKEYLOGFILE=" };
    char                        **copy;
    int                         count = 0, i, j, n = 0;

    while ( environ[count] ) {
        count++;
    }
    copy = calloc( count + 1, sizeof( *copy ) );
    for ( i = 0; i < count; i++ ) {
        for ( j = 0; j < 4 && strncmp( environ[i], without[j], strlen( without[j] ) ); j++ ) {
        }
        if ( j == 4 ) {
            copy[n++] = environ[i];
        }
    }
    return copy;
}

// 0, or errno. in, out: this side of its input and output.
static int StartCurl( pid_t *child, int *in, int *out )
{
    static char *const          command[] = { "curl", "-q", "--config", "-", NULL };
    posix_spawn_file_actions_t  actions;
    posix_spawnattr_t           how;
    sigset_t                    signals;
    int                         input[2], output[2], wrong;
    char                        **surroundings;

    if ( socketpair( AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, input ) ) {        // and no pipe: send can do without a signal when curl is gone
        return errno;
    }
    if ( pipe2( output, O_CLOEXEC ) ) {
        wrong = errno;
        close( input[0] );
        close( input[1] );
        return wrong;
    }
    posix_spawn_file_actions_init( &actions );
    posix_spawn_file_actions_adddup2( &actions, input[1], 0 );
    posix_spawn_file_actions_adddup2( &actions, output[1], 1 );
    posix_spawn_file_actions_addopen( &actions, 2, "/dev/null", O_WRONLY, 0 );
    posix_spawnattr_init( &how );
    sigemptyset( &signals );
    posix_spawnattr_setsigmask( &how, &signals );
    sigaddset( &signals, SIGPIPE );
    posix_spawnattr_setsigdefault( &how, &signals );
    posix_spawnattr_setflags( &how, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF );
    surroundings = Surroundings();
    wrong = posix_spawnp( child, command[0], &actions, &how, command, surroundings );
    free( surroundings );
    posix_spawnattr_destroy( &how );
    posix_spawn_file_actions_destroy( &actions );
    close( input[1] );
    close( output[1] );
    *in = input[0];
    *out = output[0];
    if ( wrong ) {
        close( *in );
        close( *out );
    }
    return wrong;
}

static void SendAll( int to, const char *text, size_t size )
{
    while ( size ) {
        ssize_t n = send( to, text, size, MSG_NOSIGNAL );

        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n <= 0 ) {
            return;                                                 // it has ended, and says why by its exit code
        }
        text += n;
        size -= n;
    }
}

static void ReadAll( int from, httpAnswer_t *answer )
{
    unsigned room = 0;

    for ( ;; ) {
        ssize_t n;

        if ( answer->size + 1 >= room ) {
            room = room ? room * 2 : 4096;
            answer->body = realloc( answer->body, room );
        }
        n = read( from, answer->body + answer->size, room - 1 - answer->size );
        if ( n < 0 && errno == EINTR ) {
            continue;
        }
        if ( n <= 0 || answer->size + n > MOST_BYTES ) {
            break;
        }
        answer->size += n;
    }
    answer->body[answer->size] = 0;
}

static const char *WhyNot( int code )
{
    switch ( code ) {
    case 28:
        return "The server took too long to answer.";
    case 35: case 51: case 58: case 60: case 77: case 83: case 90: case 91:
        return "There is no secure connection to it.";
    case 126: case 127:
        return "This system's curl does not run.";
    }
    return "The server cannot be reached.";
}

void Http_Ask( const char *agent, const char *url, const char *post, const char *type, httpAnswer_t *answer )
{
    size_t  size;
    char    *text, *line;
    pid_t   child;
    int     in, out, status = 0, wrong;

    memset( answer, 0, sizeof( *answer ) );
    wrong = StartCurl( &child, &in, &out );
    if ( wrong ) {
        Http_Say( answer, wrong == ENOENT ? "This system has no curl." : "This system's curl does not run." );
        return;
    }
    text = Configuration( agent, url, post, type, &size );
    SendAll( in, text, size );
    close( in );
    Net_Wipe( text, size );
    free( text );
    ReadAll( out, answer );
    close( out );
    while ( waitpid( child, &status, 0 ) < 0 && errno == EINTR ) {
    }
    line = strrchr( answer->body, '\n' );                           // its own, with the status
    if ( memchr( answer->body, 0, answer->size ) ) {
        line = memrchr( answer->body, '\n', answer->size );
    }
    if ( !WIFEXITED( status ) || WEXITSTATUS( status ) || !line || atoi( line + 1 ) <= 0 ) {
        Net_Wipe( answer->body, answer->size );
        Http_Say( answer, WhyNot( WIFEXITED( status ) ? WEXITSTATUS( status ) : 1 ) );
        return;
    }
    answer->status = atoi( line + 1 );
    *line = 0;
    answer->size = line - answer->body;
}
