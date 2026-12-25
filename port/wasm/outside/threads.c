// threads.c -- the threads of the 64-bit program, and waiting for each other
//
// Inside, WASI's C library makes the locks and conditions of pthread.h out of two things: a new thread, and to wait until a word in memory changes. A thread gets a
// copy of the first one's instance, where the place of its stack and of its own variables is.
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "outside.h"

#ifdef __APPLE__
#include <pthread/qos.h>
#endif

#define MACHINE_STACK   0x400000        // a Mac gives a thread 512 KB when nothing is said; the game runs in one that has a window beside it

_Thread_local w2c_game  *running;

typedef struct {
    w2c_game    instance;
    u32         number, argument;
} thread_t;

static void *RunThread( void *data )
{
    thread_t *thread = data;

    running = &thread->instance;
    Crash_InitThread();
    w2c_game_wasi_thread_start( running, thread->number, thread->argument );
    free( thread );
    return NULL;
}

u32 w2c_wasi_thread0x2Dspawn( struct w2c_wasi *unused, u32 argument )
{
    static _Atomic u32  count;
    thread_t            *thread = malloc( sizeof( *thread ) );
    pthread_attr_t      how;
    pthread_t           id;
    int                 error;

    thread->instance = *running;
    thread->number = ++count;
    thread->argument = argument;
    pthread_attr_init( &how );
    pthread_attr_setstacksize( &how, MACHINE_STACK );
    pthread_attr_setdetachstate( &how, PTHREAD_CREATE_DETACHED );
#ifdef __APPLE__
    pthread_attr_set_qos_class_np( &how, QOS_CLASS_USER_INTERACTIVE, 0 );       // else a Mac may wake it some milliseconds late, to save power
#endif
    error = pthread_create( &id, &how, RunThread, thread );
    pthread_attr_destroy( &how );
    if ( error ) {
        free( thread );
        return (u32)-1;
    }
    return thread->number;
}

/* ===== Waiting ===== */

#define ROOMS           64

// Whoever waits does so in the room of his word. Others may have the same: they wake, find their word as it was, and wait again.
static struct {
    pthread_mutex_t lock;
    pthread_cond_t  changed;
} rooms[ROOMS];

#define RoomOf( address )       ( &rooms[( address ) / 4 % ROOMS] )

static __attribute__(( constructor )) void MakeRooms( void )
{
    int i;

    for ( i = 0; i < ROOMS; i++ ) {
        pthread_condattr_t clock;

        pthread_mutex_init( &rooms[i].lock, NULL );
        pthread_condattr_init( &clock );
#ifndef AS_ON_MAC
        pthread_condattr_setclock( &clock, CLOCK_MONOTONIC );
#endif
        pthread_cond_init( &rooms[i].changed, &clock );
    }
}

// nanoseconds: less than 0 means for ever. As wasm has it: 0: woken, 1: the word is not that value (any more), 2: the time is up.
u32 w2c_env_Host_Wait( struct w2c_env *unused, u32 address, u32 value, u64 nanoseconds )
{
    __typeof__( rooms[0] )  *room = RoomOf( address );
    u32                     result = 0;

    pthread_mutex_lock( &room->lock );
    if ( __atomic_load_n( &Word( address ), __ATOMIC_SEQ_CST ) != value ) {
        result = 1;
    } else if ( (s64)nanoseconds < 0 ) {
        pthread_cond_wait( &room->changed, &room->lock );
    } else {
        struct timespec until;

#ifdef __APPLE__                                        // no other clock than that of the day, but it can say how long
        until.tv_sec = nanoseconds / 1000000000;
        until.tv_nsec = nanoseconds % 1000000000;
        result = pthread_cond_timedwait_relative_np( &room->changed, &room->lock, &until ) == ETIMEDOUT ? 2 : 0;
#else
#ifndef AS_ON_MAC
        clock_gettime( CLOCK_MONOTONIC, &until );
#else
        clock_gettime( CLOCK_REALTIME, &until );        // it can be set back; nobody of ours waits longer than a second without looking again
#endif
        nanoseconds += until.tv_nsec;
        until.tv_sec += nanoseconds / 1000000000;
        until.tv_nsec = nanoseconds % 1000000000;
        result = pthread_cond_timedwait( &room->changed, &room->lock, &until ) == ETIMEDOUT ? 2 : 0;
#endif
    }
    pthread_mutex_unlock( &room->lock );
    return result;
}

u32 w2c_env_Host_Wake( struct w2c_env *unused, u32 address, u32 count )
{
    __typeof__( rooms[0] ) *room = RoomOf( address );

    if ( count ) {
        pthread_mutex_lock( &room->lock );
        pthread_cond_broadcast( &room->changed );
        pthread_mutex_unlock( &room->lock );
    }
    return count;
}

u32 w2c_wasi__snapshot__preview1_sched_yield( struct w2c_wasi__snapshot__preview1 *unused )
{
    sched_yield();
    return 0;
}

/* ===== For threads that the inside knows nothing of ===== */

// A thread of the inside comes here and stays. From now on another one, SDL2's for the sound, uses what it has: its instance.
static pthread_mutex_t  lending = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t   isLent = PTHREAD_COND_INITIALIZER;
static w2c_game         *lent;

void w2c_env_Host_LendThread( struct w2c_env *unused )
{
    pthread_mutex_lock( &lending );
    lent = running;
    pthread_cond_signal( &isLent );
    pthread_mutex_unlock( &lending );
    for ( ;; ) {
        pause();
    }
}

w2c_game *Threads_Borrow( void )
{
    pthread_mutex_lock( &lending );
    while ( !lent ) {
        pthread_cond_wait( &isLent, &lending );
    }
    pthread_mutex_unlock( &lending );
    return lent;
}

u32 w2c_env_Host_Processors( struct w2c_env *unused )
{
    long count = sysconf( _SC_NPROCESSORS_ONLN );

    return count > 0 ? count : 1;
}
