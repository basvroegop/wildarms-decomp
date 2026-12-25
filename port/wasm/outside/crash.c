// crash.c -- what happened when the 64-bit program faults: the place and the calls that led to it (the end that follows: stop.c)
#include <dlfcn.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <unwind.h>
#ifdef __APPLE__
#include <sys/ucontext.h>
#else
#include <ucontext.h>
#endif
#include "outside.h"

#define CALLS_MOST      40

static void PrintPlace( void *place )
{
    Dl_info info;

    if ( dladdr( place, &info ) && info.dli_sname && !strncmp( info.dli_sname, INSIDE_PREFIX, strlen( INSIDE_PREFIX ) ) ) {
        fprintf( stderr, "    " );
        Crash_PrintName( info.dli_sname + strlen( INSIDE_PREFIX ) );
        fprintf( stderr, " + 0x%lX\n", (unsigned long)( (char *)place - (char *)info.dli_saddr ) );
    } else if ( place && dladdr( place, &info ) && info.dli_fname ) {
        const char *file = strrchr( info.dli_fname, '/' );              // ours outside, or a library of the system

        fprintf( stderr, "    %s (%s)\n", info.dli_sname ? info.dli_sname : "?", file ? file + 1 : info.dli_fname );
    }
}

static _Unwind_Reason_Code PrintCall( struct _Unwind_Context *context, void *count )
{
    PrintPlace( (void *)_Unwind_GetIP( context ) );
    return ++*(int *)count == CALLS_MOST ? _URC_END_OF_STACK : _URC_NO_REASON;
}

static _Thread_local const ucontext_t *faulted;         // the registers at a fault

// On a Mac the way back need not lead through a signal, but there every function keeps a frame: where its caller's is, and behind that the place to go back to.
static int PrintFrames( void )
{
#ifdef __APPLE__
    uintptr_t   *frame, *next;
    int         count;

    if ( !faulted ) {
        return 0;
    }
#ifdef __aarch64__
    PrintPlace( (void *)__darwin_arm_thread_state64_get_pc( faulted->uc_mcontext->__ss ) );
    frame = (uintptr_t *)__darwin_arm_thread_state64_get_fp( faulted->uc_mcontext->__ss );
#else
    PrintPlace( (void *)faulted->uc_mcontext->__ss.__rip );
    frame = (uintptr_t *)faulted->uc_mcontext->__ss.__rbp;
#endif
    for ( count = 1; count < CALLS_MOST && frame && (uintptr_t)frame % sizeof( *frame ) == 0; count++ ) {
        next = (uintptr_t *)frame[0];
        PrintPlace( (void *)frame[1] );
        if ( next <= frame ) {
            break;
        }
        frame = next;
    }
    return 1;
#else
    return 0;
#endif
}

void Crash_PrintCalls( void )
{
    int count = 0;

    if ( !PrintFrames() ) {
        _Unwind_Backtrace( PrintCall, &count );
    }
    fflush( stderr );
}

void w2c_env_Host_PrintCalls( struct w2c_env *unused )
{
    Crash_PrintCalls();
}

static void OnSignal( int number, siginfo_t *info, void *context )
{
    u32 address;

    signal( number, SIG_DFL );
    faulted = context;
    if ( number == SIGTERM ) {
        Crash_StopQuietly( "%s", strsignal( number ) );       // "timeout" ends a test that hangs: this says where
    }
    if ( ( number == SIGSEGV || number == SIGBUS ) && Block_Has( info->si_addr, &address ) ) {
        Crash_Stop( "%s at address 0x%08X", strsignal( number ), address );
    }
    Crash_Stop( "%s", strsignal( number ) );
}

// room for the handler, for a fault can be that the stack is full
void Crash_InitThread( void )
{
    stack_t alternate = { .ss_size = 65536 };

    alternate.ss_sp = malloc( alternate.ss_size );
    sigaltstack( &alternate, NULL );
}

void Crash_Init( void )
{
    struct sigaction    action = { .sa_sigaction = OnSignal, .sa_flags = SA_SIGINFO | SA_ONSTACK };
    static const int    numbers[] = { SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGTRAP, SIGABRT, SIGTERM };
    unsigned            i;

    Crash_InitThread();
    for ( i = 0; i < sizeof( numbers ) / sizeof( numbers[0] ); i++ ) {
        sigaction( numbers[i], &action, NULL );
    }
}

/* ===== Told to end: port/wasm/inside/crash.c ===== */

static void Endings( sigset_t *to )
{
    sigemptyset( to );
    sigaddset( to, SIGTERM );
    sigaddset( to, SIGINT );
    sigaddset( to, SIGHUP );
}

void w2c_env_Host_HoldSignals( struct w2c_env *unused )
{
    sigset_t wanted;

    Endings( &wanted );
    pthread_sigmask( SIG_BLOCK, &wanted, NULL );
}

void w2c_env_Host_WaitForSignal( struct w2c_env *unused, u32 name, u32 size )
{
    sigset_t    wanted;
    int         number = 0;

    Endings( &wanted );
    sigwait( &wanted, &number );
    snprintf( At( name ), size, "%s", strsignal( number ) );
}
