// trial.c -- tries out the new game: it plays without a window, and the checksums of its pictures are compared with those that the download has
//
// The file with them (port/tests/setup.py makes it, with the 32-bit program) has for each run a line "play" with the program's options, apart by tabs, and then the
// lines about pictures that the program has to write with --log=dots: "frame 300: picture 320 x 240, 01234567". They are sums of pictures and not of the program, which
// is another one on every system. What else the program says is of no matter.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parts.h"

#define MOST_RUNS       8
#define MOST_WORDS      32
#define PATIENCE        90                      // seconds without a picture

typedef struct {
    build_t     *build;
    char        *next;                          // the line that has to come next; NULL: all were there
    int         line, whole;                    // how many of the file were right, and how many it has
    char        output[PATH_MOST];              // what the program says
    long long   read;                           // so far
    char        rest[256];                      // the beginning of a line
    int         restSize;
    int         wrong;
} trial_t;

// The next line about a picture in the file, NULL when another run or the end comes. Lines end with a 0.
static char *NextWanted( char *line )
{
    line += strlen( line ) + 1;
    return !strncmp( line, "frame ", 6 ) ? line : NULL;
}

static void TakeLine( trial_t *trial, const char *line )
{
    char *said = strstr( line, "frame " );

    if ( !said || !strstr( said, ": picture " ) || !trial->next || trial->wrong || atoi( said + 6 ) < atoi( trial->next + 6 ) ) {
        return;                                 // only some of the pictures are in the file
    }
    if ( strcmp( said, trial->next ) ) {
        Build_Log( trial->build, "the program has \"%.80s\", and it should be \"%.80s\"\n", said, trial->next );
        trial->wrong = 1;
        return;
    }
    trial->next = NextWanted( trial->next );
    Build_Count( trial->build, ++trial->line, trial->whole );
}

// What the program has said since the last time
static void Read( trial_t *trial )
{
    char    bytes[4096];
    file_t  *file = System_Open( trial->output, 0, 0 );
    int     i, n;

    if ( !file ) {
        return;
    }
    System_Seek( file, trial->read );
    while ( ( n = System_Read( file, bytes, sizeof( bytes ) ) ) > 0 ) {
        trial->read += n;
        for ( i = 0; i < n; i++ ) {
            if ( bytes[i] == '\n' ) {
                trial->rest[trial->restSize] = 0;
                TakeLine( trial, trial->rest );
                trial->restSize = 0;
            } else if ( bytes[i] != '\r' && trial->restSize < (int)sizeof( trial->rest ) - 1 ) {
                trial->rest[trial->restSize++] = bytes[i];
            }
        }
    }
    System_Close( file );
}

static int Play( trial_t *trial, char *options, const char *program, const char *work, const char *disc )
{
    static const char *const names[] = { "WILDARMS_DATA", "XDG_DATA_HOME", "HOME", "TEMP", "TMP" };
    const char  *words[MOST_WORDS + 1] = { program, "--headless", "--fast", "--card1=none", "--card2=none", "--settings=none", "--no-mods", "--log=dots" }, *variables[8];
    char        lines[6][PATH_MOST + 40];
    int         i, count = 0, code, line = trial->line;
    process_t   *process;
    double      last = System_Now();

    // The player's own settings and saves are out of it: every folder that the program could look into is one of ours.
    snprintf( lines[0], sizeof( lines[0] ), "WILDARMS_DISC=%s", disc );
    variables[0] = lines[0];
    for ( i = 1; i < 6; i++ ) {
        snprintf( lines[i], sizeof( lines[i] ), "%s=%s/tmp", names[i - 1], work );
        variables[i] = lines[i];
    }
    variables[6] = NULL;
    while ( words[count] ) {
        count++;
    }
    for ( ; options && count < MOST_WORDS; count++ ) {
        words[count] = options;
        options = strchr( options, '\t' );
        if ( options ) {
            *options++ = 0;
        }
    }
    trial->read = trial->restSize = 0;
    process = System_Start( words, work, variables, trial->output );
    if ( !process ) {
        return Build_FailFile( trial->build, "cannot be started", program );
    }
    while ( !System_Ended( process, &code ) ) {
        System_Wait( &process, 1, 200 );
        Read( trial );
        if ( trial->line != line ) {
            line = trial->line;
            last = System_Now();
        }
        if ( Build_IsStopped( trial->build ) || trial->wrong || System_Now() - last > PATIENCE ) {
            System_End( process );
            code = 0;
            break;
        }
    }
    Read( trial );
    if ( Build_IsStopped( trial->build ) ) {
        return 0;
    }
    if ( trial->wrong || trial->next || code ) {
        Build_LogFile( trial->build, trial->output );
        Build_Log( trial->build, "%d of %d pictures were right; it ended with %d\n", trial->line, trial->whole, code );
        return Build_Fail( trial->build, "The game has been built, but it does not play as it should: %s after %d of %d pictures. An older game is as it was.\n\n"
                           "This should not happen. Please send us the file with all that was said:\n%s/log.txt",
                           trial->wrong ? "it looks different" : code ? "it stops" : "nothing more comes", trial->line, trial->whole, work );
    }
    System_RemoveTree( trial->output );
    return 1;
}

int Trial_Run( build_t *build, const char *program, const char *work, const char *disc, const char *pictures )
{
    trial_t trial = { .build = build };
    char    *text = Build_ReadText( build, pictures ), *p, *line, *options[MOST_RUNS], *wanted[MOST_RUNS];
    int     i, runs = 0, good = 1;

    if ( !text ) {
        return 0;
    }
    for ( line = text; *line; line = p ) {
        p = line + strcspn( line, "\n" );
        if ( *p ) {
            *p++ = 0;
        }
        if ( !strncmp( line, "play\t", 5 ) && runs < MOST_RUNS ) {
            options[runs] = line + 5;
            wanted[runs++] = p;
        }
        trial.whole += !strncmp( line, "frame ", 6 );
    }
    snprintf( trial.output, sizeof( trial.output ), "%s/said-trial.txt", work );
    Build_Count( build, 0, trial.whole );
    for ( i = 0; good && i < runs; i++ ) {
        trial.next = wanted[i];
        good = Play( &trial, options[i], program, work, disc );
    }
    free( text );
    Build_Log( build, "%d pictures are right\n", trial.line );
    return good;
}
