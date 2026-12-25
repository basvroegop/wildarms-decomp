// rows.c -- work on the rows of a picture, shared out over the processor's cores
//
// The game runs on one thread and has 16.7 ms for a frame. At 3 or 4 times the resolution a picture is 3 or 5 MB, and only bringing it
// into the window's colours takes a Steam Deck several of those. Its rows do not depend on each other, so some helpers take their share while
// the game waits for them. Whoever is ready takes the next few rows. A helper that does not wake up in time is not waited for: then the
// others have done its part.
#include <pthread.h>
#ifndef _WIN32
#include <unistd.h>
#endif
#include "port.h"

#define HELPERS         ( ROWS_THREADS - 1 )

static pthread_mutex_t  lock = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   begins = PTHREAD_COND_INITIALIZER, ends = PTHREAD_COND_INITIALIZER;
static rowsWork_t       work;                   // NULL: there is none
static const void       *workOn;
static int              workRows, workAtOnce, nextRow;      // nextRow is taken without the lock
static unsigned         number;                 // of the work: a helper joins in once
static int              busy;                   // helpers that have joined in and not left yet

static void DoShare( rowsWork_t todo, const void *on, int who, int rows, int atOnce )
{
    int from;

    while ( ( from = __atomic_fetch_add( &nextRow, atOnce, __ATOMIC_RELAXED ) ) < rows ) {
        todo( on, who, from, from + atOnce < rows ? from + atOnce : rows );
    }
}

static void *Help( void *which )
{
    int         who = (int)which;
    unsigned    done = 0;

    pthread_mutex_lock( &lock );
    for ( ;; ) {
        rowsWork_t  todo;
        const void  *on;
        int         rows, atOnce;

        while ( !work || number == done ) {
            pthread_cond_wait( &begins, &lock );
        }
        done = number;
        todo = work;
        on = workOn;
        rows = workRows;
        atOnce = workAtOnce;
        busy++;
        pthread_mutex_unlock( &lock );
        DoShare( todo, on, who, rows, atOnce );
        pthread_mutex_lock( &lock );
        if ( --busy == 0 ) {
            pthread_cond_signal( &ends );
        }
    }
    return NULL;
}

int                     rowsThreads;            // for tests: so many, whatever the cores; 0: by the cores
static int              helpers = -1;           // not started yet

static int Cores( void )
{
    if ( rowsThreads ) {
        return rowsThreads + 1;                 // see StartHelpers
    }
#ifdef _WIN32
    return pthread_num_processors_np();
#else
    return sysconf( _SC_NPROCESSORS_ONLN );
#endif
}

// One core stays free for the window and the sound.
static int StartHelpers( void )
{
    int         wanted = Cores() - 2, count = 0;
    pthread_t   thread;

    while ( count < wanted && count < HELPERS && pthread_create( &thread, NULL, Help, (void *)( count + 1 ) ) == 0 ) {
        count++;
    }
    Log_Print( LOG_SYS, "rows: %d helpers", count );
    return count;
}

// The game's own among them.
int Rows_Threads( void )
{
    if ( helpers < 0 ) {
        helpers = StartHelpers();
    }
    return helpers + 1;
}

// Calls todo( on, who, from, to ) for all rows, atOnce at a time, on several threads at once. Only from the game's thread.
void Rows_Do( rowsWork_t todo, const void *on, int rows, int atOnce )
{
    nextRow = 0;
    if ( Rows_Threads() == 1 || rows <= atOnce ) {
        DoShare( todo, on, 0, rows, atOnce );
        return;
    }
    pthread_mutex_lock( &lock );
    work = todo;
    workOn = on;
    workRows = rows;
    workAtOnce = atOnce;
    number++;
    pthread_cond_broadcast( &begins );
    pthread_mutex_unlock( &lock );
    DoShare( todo, on, 0, rows, atOnce );
    pthread_mutex_lock( &lock );
    work = NULL;                                // who comes now is too late
    while ( busy > 0 ) {
        pthread_cond_wait( &ends, &lock );
    }
    pthread_mutex_unlock( &lock );
}
