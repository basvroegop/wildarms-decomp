// crash.c -- what happened when the 64-bit program faults: the place and the calls that led to it, by name
#include <dlfcn.h>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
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
#define INSIDE_PREFIX   "w2c_game_"

// wasm2c's names: "w2c_game_Btl_Frame". What C does not allow in one is a number: 0x5F for a _ in front, 0x24 for the $ of a bridge (port/tools/wasmtool.c),
// and what comes behind that one says nothing.
static void PrintName( const char *name )
{
    unsigned    letter;
    int         length;

    while ( *name ) {
        if ( name[0] == '0' && name[1] == 'x' && sscanf( name, "0x%2X%n", &letter, &length ) == 1 && length == 4 ) {
            if ( letter == '$' ) {
                return;
            }
            name += length;
        } else {
            letter = *name++;
        }
        fputc( letter, stderr );
    }
}

static void PrintPlace( void *place )
{
    Dl_info info;

    if ( dladdr( place, &info ) && info.dli_sname && !strncmp( info.dli_sname, INSIDE_PREFIX, strlen( INSIDE_PREFIX ) ) ) {
        fprintf( stderr, "    " );
        PrintName( info.dli_sname + strlen( INSIDE_PREFIX ) );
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

static void Report( const char *format, va_list list )
{
    static _Atomic int is;

    if ( is++ ) {                                       // a fault in this very report, or another thread with the next one
        _exit( 3 );
    }
    fprintf( stderr, "[%5d] STOP ", running ? *(int *)At( *w2c_game_frameCount( running ) ) : 0 );
    vfprintf( stderr, format, list );
    fprintf( stderr, ", in\n" );
    Crash_PrintCalls();
}

void Crash_Stop( const char *format, ... )
{
    va_list list;

    va_start( list, format );
    Report( format, list );
    va_end( list );
    if ( running ) {
        w2c_game_Inside_Stopped( running );             // to the player: in a box, with a window
    }
    _exit( 3 );
}

static void StopQuietly( const char *format, ... )
{
    va_list list;

    va_start( list, format );
    Report( format, list );
    va_end( list );
    _exit( 3 );
}

// what wasm2c calls itself
void wasm_rt_trap( wasm_rt_trap_t trap )
{
    static const char *const names[] = {
        "nothing", "an access outside the memory", "a number that is too large", "a division by 0", "a number that is none", "a place that is never reached"
    };

    Crash_Stop( "%s", trap < sizeof( names ) / sizeof( *names ) ? names[trap] : "a fault" );
}

bool wasm_rt_is_initialized( void )
{
    return true;
}

static void OnSignal( int number, siginfo_t *info, void *context )
{
    u32 address;

    signal( number, SIG_DFL );
    faulted = context;
    if ( number == SIGTERM ) {
        StopQuietly( "%s", strsignal( number ) );       // "timeout" ends a test that hangs: this says where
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
