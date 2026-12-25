// crash.c -- what happened when the 64-bit program faults: the place and the calls that led to it, by name
#include <dlfcn.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <unwind.h>
#include "outside.h"

#define CALLS_MOST      40
#define INSIDE_PREFIX   "w2c_game_"

// wasm2c's names: "w2c_game_Btl_Frame", with 0x24 for the $ of a bridge (port/tools/wasmtool.c), and what comes behind that says nothing
static _Unwind_Reason_Code PrintCall( struct _Unwind_Context *context, void *count )
{
    void    *place = (void *)_Unwind_GetIP( context );
    Dl_info info;

    if ( dladdr( place, &info ) && info.dli_sname && !strncmp( info.dli_sname, INSIDE_PREFIX, strlen( INSIDE_PREFIX ) ) ) {
        const char  *name = info.dli_sname + strlen( INSIDE_PREFIX );
        const char  *end = strstr( name, "0x24" );

        fprintf( stderr, "    %.*s + 0x%lX\n", (int)( end ? end - name : (long)strlen( name ) ), name, (unsigned long)( (char *)place - (char *)info.dli_saddr ) );
    }
    return ++*(int *)count == CALLS_MOST ? _URC_END_OF_STACK : _URC_NO_REASON;
}

void Crash_PrintCalls( void )
{
    int count = 0;

    _Unwind_Backtrace( PrintCall, &count );
    fflush( stderr );
}

void w2c_env_Host_PrintCalls( struct w2c_env *unused )
{
    Crash_PrintCalls();
}

void Crash_Stop( const char *format, ... )
{
    va_list list;

    va_start( list, format );
    fprintf( stderr, "STOP " );
    vfprintf( stderr, format, list );
    fprintf( stderr, ", in\n" );
    va_end( list );
    Crash_PrintCalls();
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
    static const int    numbers[] = { SIGSEGV, SIGBUS, SIGFPE, SIGILL, SIGTRAP, SIGABRT };
    unsigned            i;

    Crash_InitThread();
    for ( i = 0; i < sizeof( numbers ) / sizeof( numbers[0] ); i++ ) {
        sigaction( numbers[i], &action, NULL );
    }
}
