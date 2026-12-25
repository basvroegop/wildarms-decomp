// steps.c -- runs the list of steps that steps.py has made of the makefiles, several at a time
//
// A step can begin when all that it reads is there. How many run together is for the processors and the memory to say: the number is chosen at the start, and none begins
// while there is little memory left. A step that fails is tried once more, alone, when all others have ended: too little memory, or a virus scanner that holds a file,
// are gone then.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parts.h"

#define MOST_JOBS       16
#define MOST_VARIABLES  16
#define LITTLE_MEMORY   ( 600LL << 20 )

typedef struct {
    char    **words;                            // the first says what it is: "run" or "list"; a NULL behind the last
    int     count;
} line_t;

typedef struct {
    const char  *says;
    line_t      reads, writes;
    int         firstLine, lineCount;           // of its commands
    int         *after;                         // the steps it waits for
    int         afterCount;
    enum { STEP_WAITS, STEP_RUNS, STEP_DONE } state;
    int         tries;
} step_t;

typedef struct {
    const char  *name;
    int         step;
} made_t;

typedef struct {
    char        *text;                          // of the file; everything else points into it
    line_t      *lines;
    int         lineCount;
    step_t      *steps;
    int         stepCount;
    made_t      *made;
    int         madeCount;
    line_t      *sets;
    int         setCount;
    const char  *variables[MOST_VARIABLES + 1];
    int         variableCount;
} list_t;

typedef struct {
    int         step, line;                     // which command of the step
    process_t   *process;
    double      begun;
    char        output[PATH_MOST];
} job_t;

/* ===== The list ===== */

static void Cut( char *line, line_t *to )
{
    int     count = 1;
    char    *p;

    for ( p = line; *p; p++ ) {
        count += *p == '\t';
    }
    to->words = malloc( ( count + 1 ) * sizeof( char * ) );
    to->count = count;
    to->words[count] = NULL;
    for ( count = 0; line; line = p ) {
        p = strchr( line, '\t' );
        if ( p ) {
            *p++ = 0;
        }
        to->words[count++] = line;
    }
}

static int CompareMade( const void *a, const void *b )
{
    return strcmp( ( (const made_t *)a )->name, ( (const made_t *)b )->name );
}

static void FreeList( list_t *list )
{
    int i;

    for ( i = 0; i < list->lineCount; i++ ) {
        free( list->lines[i].words );
    }
    for ( i = 0; i < list->stepCount; i++ ) {
        free( list->steps[i].after );
    }
    free( list->lines );
    free( list->steps );
    free( list->made );
    free( list->sets );
    free( list->text );
}

// The step waits for every other one that makes one of these files; "@3" stands for the files of the third set.
static void AddAfter( list_t *list, step_t *step, char **names, int count )
{
    int i, k;

    for ( i = 0; i < count; i++ ) {
        made_t  key = { .name = names[i] }, *from;
        int     set = *names[i] == '@' ? atoi( names[i] + 1 ) : 0;

        if ( set > 0 && set <= list->setCount ) {
            AddAfter( list, step, list->sets[set - 1].words + 2, list->sets[set - 1].count - 2 );
            continue;
        }
        from = bsearch( &key, list->made, list->madeCount, sizeof( made_t ), CompareMade );
        for ( k = 0; from && k < step->afterCount && step->after[k] != from->step; k++ ) {
        }
        if ( from && k == step->afterCount ) {
            step->after = realloc( step->after, ( step->afterCount + 1 ) * sizeof( int ) );
            step->after[step->afterCount++] = from->step;
        }
    }
}

static int ReadList( build_t *build, const char *path, list_t *list )
{
    char    *line, *next;
    int     i, k, count = 1;

    memset( list, 0, sizeof( *list ) );
    list->text = Build_ReadText( build, path );
    if ( !list->text ) {
        return 0;
    }
    for ( line = list->text; *line; line++ ) {
        count += *line == '\n';
    }
    list->lines = calloc( count, sizeof( line_t ) );
    list->steps = calloc( count, sizeof( step_t ) );
    list->sets = calloc( count, sizeof( line_t ) );
    for ( line = list->text; *line; line = next ) {
        line_t  *to = &list->lines[list->lineCount];
        step_t  *step = list->stepCount ? &list->steps[list->stepCount - 1] : NULL;

        next = line + strcspn( line, "\n" );
        if ( *next ) {
            *next++ = 0;
        }
        if ( !*line || *line == '#' ) {
            continue;
        }
        Cut( line, to );
        list->lineCount++;
        if ( !strcmp( to->words[0], "step" ) && to->count == 2 ) {
            list->steps[list->stepCount].says = to->words[1];
            list->steps[list->stepCount++].firstLine = list->lineCount + 2;     // behind what it reads and writes
        } else if ( !strcmp( to->words[0], "longest" ) ) {                  // parts.txt has it too, for before the archives are unpacked
        } else if ( !strcmp( to->words[0], "variable" ) && to->count == 2 && list->variableCount < MOST_VARIABLES ) {
            list->variables[list->variableCount++] = to->words[1];
        } else if ( !strcmp( to->words[0], "set" ) && atoi( to->words[1] ) == list->setCount + 1 ) {
            list->sets[list->setCount++] = *to;
        } else if ( step && !strcmp( to->words[0], "reads" ) ) {
            step->reads = *to;
        } else if ( step && !strcmp( to->words[0], "writes" ) ) {
            step->writes = *to;
            list->madeCount += to->count - 1;
        } else if ( step && ( !strcmp( to->words[0], "run" ) || !strcmp( to->words[0], "list" ) ) && to->count > 1 ) {
            step->lineCount++;
        } else {
            FreeList( list );
            return Build_Fail( build, "The download is damaged (\"%.100s\" in its list of steps). Please load it once more.", to->words[0] );
        }
    }

    list->made = malloc( ( list->madeCount + 1 ) * sizeof( made_t ) );
    list->madeCount = 0;
    for ( i = 0; i < list->stepCount; i++ ) {
        for ( k = 1; k < list->steps[i].writes.count; k++ ) {
            list->made[list->madeCount++] = (made_t){ list->steps[i].writes.words[k], i };
        }
    }
    qsort( list->made, list->madeCount, sizeof( made_t ), CompareMade );
    for ( i = 0; i < list->stepCount; i++ ) {
        step_t *step = &list->steps[i];

        AddAfter( list, step, step->reads.words + 1, step->reads.count - 1 );
    }
    return 1;
}

// Whether all of the source is there that a step reads and no other makes.
static int HasSource( build_t *build, list_t *list, const char *work )
{
    int i, k;

    for ( i = 0; i < list->stepCount + list->setCount; i++ ) {
        line_t *line = i < list->stepCount ? &list->steps[i].reads : &list->sets[i - list->stepCount];

        for ( k = 1; k < line->count; k++ ) {
            made_t  key = { .name = line->words[k] };
            char    whole[PATH_MOST];

            snprintf( whole, sizeof( whole ), "%s/%s", work, line->words[k] );
            if ( *key.name != '@' && ( i < list->stepCount || k > 1 ) && !bsearch( &key, list->made, list->madeCount, sizeof( made_t ), CompareMade )
                 && System_Look( whole, NULL ) != THERE_FILE ) {
                return Build_Fail( build, "The download is not complete: \"%s\" is missing. Please load it once more.", key.name );
            }
        }
    }
    return 1;
}

/* ===== Running it ===== */

static int CanBegin( const list_t *list, const step_t *step )
{
    int i;

    for ( i = 0; i < step->afterCount && list->steps[step->after[i]].state == STEP_DONE; i++ ) {
    }
    return i == step->afterCount;
}

static int MakeFolderOf( build_t *build, const char *work, const char *name )
{
    char whole[PATH_MOST];

    snprintf( whole, sizeof( whole ), "%s/%s", work, name );
    *strrchr( whole, '/' ) = 0;
    return System_Look( whole, NULL ) == THERE_FOLDER || System_MakeFolders( whole ) || Build_FailFile( build, "cannot be made", whole );
}

// "list FILE WORD...": a word on each line
static int WriteList( build_t *build, const char *work, const line_t *line )
{
    char        whole[PATH_MOST];
    file_t      *file;
    int         i, good = 1;

    snprintf( whole, sizeof( whole ), "%s/%s", work, line->words[1] );
    file = System_Open( whole, 1, 0 );
    for ( i = 2; file && good && i < line->count; i++ ) {
        good = System_Write( file, line->words[i], strlen( line->words[i] ) ) && System_Write( file, "\n", 1 );
    }
    return ( file && System_Close( file ) && good ) || Build_FailFile( build, "cannot be written", whole );
}

// Begins the next command of the job's step, or says that there is none any more (process is NULL then). 0: failed for good
static int Next( build_t *build, const list_t *list, const char *work, job_t *job )
{
    const step_t *step = &list->steps[job->step];

    job->process = NULL;
    while ( job->line < step->lineCount ) {
        const line_t    *line = &list->lines[step->firstLine + job->line++];
        char            program[PATH_MOST];
        const char      **words;

        if ( !strcmp( line->words[0], "list" ) ) {
            if ( !WriteList( build, work, line ) ) {
                return 0;
            }
            continue;
        }
        snprintf( program, sizeof( program ), "%s/%s", work, line->words[1] );
        words = malloc( line->count * sizeof( char * ) );
        memcpy( words, line->words + 1, line->count * sizeof( char * ) );
        words[0] = program;
        job->process = System_Start( words, work, list->variables, job->output );
        free( words );
        if ( !job->process && System_WhyKind() == WHY_DENIED ) {
            return Build_Fail( build, "The system lets no program start in this folder (%s). It may be on a card or a disk that is for files only, or a virus scanner may "
                               "have stopped it. Please choose another folder:\n%s", System_Why(), work );
        }
        return job->process || Build_FailFile( build, "cannot be started", program );
    }
    return 1;
}

static int BeginStep( build_t *build, list_t *list, const char *work, job_t *job, int number, int which )
{
    step_t  *step = &list->steps[number];
    int     i;

    job->step = number;
    job->line = 0;
    job->begun = System_Now();
    snprintf( job->output, sizeof( job->output ), "%s/said-%d.txt", work, which );
    step->state = STEP_RUNS;
    step->tries++;
    Build_Doing( build, step->says );
    for ( i = 1; i < step->writes.count; i++ ) {
        if ( ( i == 1 || strncmp( step->writes.words[i], step->writes.words[1], strrchr( step->writes.words[1], '/' ) + 1 - step->writes.words[1] ) )
             && !MakeFolderOf( build, work, step->writes.words[i] ) ) {
            return 0;
        }
    }
    return Next( build, list, work, job );
}

static int IsAllThere( const step_t *step, const char *work )
{
    int i;

    for ( i = 1; i < step->writes.count; i++ ) {
        char whole[PATH_MOST];

        snprintf( whole, sizeof( whole ), "%s/%s", work, step->writes.words[i] );
        if ( System_Look( whole, NULL ) != THERE_FILE ) {
            return 0;
        }
    }
    return 1;
}

// A command has ended and says something else than 0, twice, or has not made what it should.
static int FailStep( build_t *build, const step_t *step, int code, const char *work, const char *log )
{
    long long room = System_FreeDisk( work ), memory = System_FreeMemory();

    if ( room >= 0 && room < 64 << 20 ) {
        return Build_Fail( build, "The disk is full. Please make some room, about 1 GB, and try again. An older game is as it was." );
    }
    if ( memory >= 0 && memory < 256 << 20 ) {
        return Build_Fail( build, "There is too little memory. Please close other programs and try again. An older game is as it was." );
    }
    return Build_Fail( build, "Building the game has failed at \"%s\" (%d). An older game is as it was.\n\nThis should not happen. Please send us the file with all that was said:\n%s",
                       step->says, code, log );
}

static int ChooseJobs( build_t *build )
{
    int         processors = System_Processors(), jobs = processors - processors / 4;
    long long   memory = System_FreeMemory();

    if ( memory >= 0 && ( memory - ( 1LL << 30 ) ) / ( 350 << 20 ) < jobs ) {       // so much one takes at most, and 1 GB stays free
        jobs = ( memory - ( 1LL << 30 ) ) / ( 350 << 20 );
    }
    jobs = jobs < 1 ? 1 : jobs > MOST_JOBS ? MOST_JOBS : jobs;
    Build_Log( build, "%d processors, %lld MB of memory, %lld free: %d at a time\n", processors, System_Memory() >> 20, memory >> 20, jobs );
    return jobs;
}

int Steps_Run( build_t *build, const char *path, const char *work, int jobs )
{
    list_t      list;
    job_t       running[MOST_JOBS] = {};
    process_t   *processes[MOST_JOBS];
    int         i, k, count = 0, done = 0, again = -1, good;
    char        log[PATH_MOST];

    if ( !ReadList( build, path, &list ) ) {
        return 0;
    }
    snprintf( log, sizeof( log ), "%s/log.txt", work );
    jobs = jobs > 0 ? jobs < MOST_JOBS ? jobs : MOST_JOBS : ChooseJobs( build );
    Build_Jobs( build, jobs );
    Build_Count( build, 0, list.stepCount );
    good = HasSource( build, &list, work );
    while ( good && done < list.stepCount && !Build_IsStopped( build ) ) {
        // new ones, in the order of the list; the one that is tried again comes alone
        for ( i = 0; good && i < list.stepCount && count < jobs; i++ ) {
            int next = again >= 0 ? again : i;

            if ( ( again >= 0 && count ) || ( count && System_FreeMemory() >= 0 && System_FreeMemory() < LITTLE_MEMORY ) ) {
                break;
            }
            if ( list.steps[next].state == STEP_WAITS && CanBegin( &list, &list.steps[next] ) ) {
                for ( k = 0; running[k].process; k++ ) {
                }
                good = BeginStep( build, &list, work, &running[k], next, k );
                count += running[k].process != NULL;
                if ( good && !running[k].process ) {                // it had only a list to write
                    list.steps[next].state = STEP_DONE;
                    Build_Count( build, ++done, list.stepCount );
                }
            }
            if ( again >= 0 ) {
                break;
            }
        }
        if ( !good || !count ) {
            if ( good && done < list.stepCount && again < 0 ) {
                good = Build_Fail( build, "The download is damaged: no step can begin. Please load it once more." );
            }
            continue;
        }

        for ( i = k = 0; i < MOST_JOBS; i++ ) {
            if ( running[i].process ) {
                processes[k++] = running[i].process;
            }
        }
        System_Wait( processes, k, 100 );
        for ( i = 0; good && i < MOST_JOBS; i++ ) {
            job_t   *job = &running[i];
            step_t  *step = &list.steps[job->step];
            int     code;

            if ( !job->process || !System_Ended( job->process, &code ) ) {
                continue;
            }
            job->process = NULL;
            if ( !code ) {
                good = Next( build, &list, work, job );
                if ( !good || job->process ) {
                    count -= !good;
                    continue;
                }
            }
            count--;
            if ( !code && IsAllThere( step, work ) ) {
                step->state = STEP_DONE;
                Build_Log( build, "%7.2f s  %s\n", System_Now() - job->begun, step->says );
                Build_LogFile( build, job->output );
                Build_Count( build, ++done, list.stepCount );
                again = again == job->step ? -1 : again;
                continue;
            }
            Build_Log( build, "%s: command %d ends with %d%s\n", step->says, job->line, code, step->tries == 1 ? "; it is tried once more" : "" );
            Build_LogFile( build, job->output );
            step->state = STEP_WAITS;
            if ( again < 0 && step->tries == 1 ) {
                again = job->step;
            } else if ( step->tries > 1 ) {
                good = FailStep( build, step, code, work, log );
            }
        }
        // one more that has failed while another one waits for its second time
        for ( i = 0; again < 0 && i < list.stepCount; i++ ) {
            if ( list.steps[i].state == STEP_WAITS && list.steps[i].tries == 1 ) {
                again = i;
            }
        }
    }
    for ( i = 0; i < MOST_JOBS; i++ ) {
        if ( running[i].process ) {
            System_End( running[i].process );
        }
    }
    good = good && done == list.stepCount;
    FreeList( &list );
    return good;
}
