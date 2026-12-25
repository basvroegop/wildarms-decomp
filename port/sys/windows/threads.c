// threads.c -- for Windows: threads, locks, clocks and sleep under the names of Linux (include/pthread.h, include/time.h)
#include <windows.h>
#include <errno.h>
#include <float.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 2 // newer than the compiler's headers
#endif

#define UNITS           10000000LL              // Windows counts in 100 nanoseconds
#define UNIX_EPOCH      116444736000000000LL    // 1970, from 1601

/* ===== Clocks ===== */

// Without the time the machine slept, as on Linux: the game goes on where it was. Windows has had that clock since 10.
static long long Awake( void )
{
    typedef void WINAPI preciseTime_t( ULONGLONG *time );
    static preciseTime_t    *precise;
    ULONGLONG               time;

    if ( !precise ) {
        precise = (preciseTime_t *)(void *)GetProcAddress( GetModuleHandleW( L"kernelbase.dll" ),
                                                           "QueryUnbiasedInterruptTimePrecise" );
    }
    if ( precise ) {
        precise( &time );
    } else {
        QueryUnbiasedInterruptTime( &time );
    }
    return time;
}

static long long Now( int clock )
{
    FILETIME time;

    if ( clock == CLOCK_MONOTONIC ) {
        return Awake();
    }
    GetSystemTimePreciseAsFileTime( &time );
    return ( (long long)time.dwHighDateTime << 32 | time.dwLowDateTime ) - UNIX_EPOCH;
}

static long long Units( const struct timespec *time )
{
    return time->tv_sec * UNITS + ( time->tv_nsec + 99 ) / 100;
}

int Windows_GetTime( int clock, struct timespec *now )
{
    long long units = Now( clock );

    now->tv_sec = units / UNITS;
    now->tv_nsec = units % UNITS * 100;
    return 0;
}

// Sleep() wakes up with the system's tick, up to 16 ms late. This timer does not, and asks nothing of the rest of the system.
static void SleepFor( long long units )
{
    static __thread HANDLE  timer;
    LARGE_INTEGER           time;

    if ( !timer ) {
        timer = CreateWaitableTimerExW( NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS );
        if ( !timer ) {                                     // before Windows 10 1803
            timer = CreateWaitableTimerExW( NULL, NULL, 0, TIMER_ALL_ACCESS );
        }
    }
    time.QuadPart = -units;
    if ( timer && SetWaitableTimer( timer, &time, 0, NULL, NULL, FALSE ) ) {
        WaitForSingleObject( timer, INFINITE );
    } else {
        Sleep( units / 10000 + 1 );
    }
}

int Windows_SleepUntil( int clock, int absolute, const struct timespec *until, struct timespec *rest )
{
    long long left;

    while ( ( left = Units( until ) - Now( clock ) ) > 0 ) {
        SleepFor( left );
    }
    return 0;
}

int Windows_Sleep( const struct timespec *time, struct timespec *rest )
{
    SleepFor( Units( time ) );
    return 0;
}

/* ===== Threads ===== */

typedef struct {
    void    *(*function)( void * );
    void    *argument;
} start_t;

static DWORD WINAPI Run( void *argument )
{
    start_t start = *(start_t *)argument;

    free( argument );
    _fpreset();                                 // numbers of 80 bits, as on the first thread and on Linux
    start.function( start.argument );
    return 0;
}

int pthread_create( pthread_t *thread, const void *none, void *(*function)( void * ), void *argument )
{
    start_t *start = malloc( sizeof( *start ) );

    start->function = function;
    start->argument = argument;
    *thread = CreateThread( NULL, 0, Run, start, 0, NULL );
    return *thread ? 0 : EAGAIN;
}

int pthread_mutex_lock( pthread_mutex_t *mutex )
{
    AcquireSRWLockExclusive( (SRWLOCK *)mutex );
    return 0;
}

int pthread_mutex_unlock( pthread_mutex_t *mutex )
{
    ReleaseSRWLockExclusive( (SRWLOCK *)mutex );
    return 0;
}

int pthread_mutex_timedlock( pthread_mutex_t *mutex, const struct timespec *until )
{
    while ( !TryAcquireSRWLockExclusive( (SRWLOCK *)mutex ) ) {
        if ( Now( CLOCK_REALTIME ) >= Units( until ) ) {
            return ETIMEDOUT;
        }
        Sleep( 1 );
    }
    return 0;
}

int pthread_condattr_init( pthread_condattr_t *kind )
{
    *kind = 0;
    return 0;
}

int pthread_condattr_setclock( pthread_condattr_t *kind, int clock )
{
    return clock == CLOCK_MONOTONIC ? 0 : EINVAL;
}

int pthread_cond_init( pthread_cond_t *cond, const pthread_condattr_t *kind )
{
    InitializeConditionVariable( (CONDITION_VARIABLE *)cond );
    return 0;
}

int pthread_cond_signal( pthread_cond_t *cond )
{
    WakeConditionVariable( (CONDITION_VARIABLE *)cond );
    return 0;
}

int pthread_cond_broadcast( pthread_cond_t *cond )
{
    WakeAllConditionVariable( (CONDITION_VARIABLE *)cond );
    return 0;
}

int pthread_cond_wait( pthread_cond_t *cond, pthread_mutex_t *mutex )
{
    return SleepConditionVariableSRW( (CONDITION_VARIABLE *)cond, (SRWLOCK *)mutex, INFINITE, 0 ) ? 0 : EINVAL;
}

int pthread_num_processors_np( void )
{
    SYSTEM_INFO info;

    GetSystemInfo( &info );
    return info.dwNumberOfProcessors;
}

int pthread_cond_timedwait( pthread_cond_t *cond, pthread_mutex_t *mutex, const struct timespec *until )
{
    long long left = Units( until ) - Now( CLOCK_MONOTONIC );

    if ( left <= 0 || !SleepConditionVariableSRW( (CONDITION_VARIABLE *)cond, (SRWLOCK *)mutex, ( left + 9999 ) / 10000, 0 ) ) {
        return ETIMEDOUT;
    }
    return 0;
}
