// crash.c -- for Windows, in place of port/wasm/outside/crash.c: what happened when the 64-bit program faults, and how it is told to end
//
// The way back through the calls is in the program itself: Windows wants a table of every function there (RtlVirtualUnwind). The names of the inside's functions are
// put in by the build (host.mk, names.inc), so nothing else has to lie beside the program.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#include "outside.h"
#include "../../../sys/windows/host.h"

#define CALLS_MOST      40
#define STACK_LEFT      0x10000                 // for the report, when the fault is that the stack is full

/* ===== Names ===== */

#define NAME( function )    extern const char at_##function[] __asm__( INSIDE_PREFIX #function );
#include "names.inc"
#undef NAME
#define NAME( function )    { at_##function, #function },
static const struct {
    const char  *place;
    const char  *name;
} functions[] = {
#include "names.inc"
};

// The last function that begins before that place. Behind the inside's come those of the outside: what Windows knows of the place shows that it is one of them.
static int PrintInside( const char *place )
{
    const RUNTIME_FUNCTION  *known;
    ULONG64                 base;
    unsigned                i, best = 0;

    for ( i = 1; i < sizeof( functions ) / sizeof( *functions ); i++ ) {
        if ( functions[i].place <= place
             && ( functions[best].place > place || functions[i].place > functions[best].place ) ) {
            best = i;
        }
    }
    known = RtlLookupFunctionEntry( (ULONG64)place, &base, NULL );
    if ( functions[best].place > place || ( known && (const char *)base + known->BeginAddress > functions[best].place ) ) {
        return 0;
    }
    fprintf( stderr, "    " );
    Crash_PrintName( functions[best].name );
    fprintf( stderr, " + 0x%llX\n", (unsigned long long)( place - functions[best].place ) );
    return 1;
}

static int InProgram( const void *place )
{
    HMODULE module;

    return GetModuleHandleExA( GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, place, &module )
           && module == GetModuleHandleA( NULL );
}

static void PrintPlace( const char *place )
{
    char                name[80];
    unsigned long long  from;

    if ( InProgram( place ) && PrintInside( place ) ) {
        return;
    }
    if ( Windows_ModuleOf( place, name, sizeof( name ), &from ) ) {
        fprintf( stderr, "    %s + 0x%llX\n", name, (unsigned long long)place - from );
    } else {
        fprintf( stderr, "    0x%llX\n", (unsigned long long)place );
    }
}

/* ===== The calls ===== */

static _Thread_local const CONTEXT *faulted;            // the registers at a fault

void Crash_PrintCalls( void )
{
    CONTEXT                     regs;
    MEMORY_BASIC_INFORMATION    info;
    int                         count;

    if ( faulted ) {
        regs = *faulted;
    } else {
        RtlCaptureContext( &regs );
    }
    for ( count = 0; count < CALLS_MOST; count++ ) {
        const RUNTIME_FUNCTION  *known;
        ULONG64                 base, frame;
        void                    *data;

        if ( regs.Rip || !count ) {
            PrintPlace( (const char *)regs.Rip );
        }
        known = RtlLookupFunctionEntry( regs.Rip, &base, NULL );
        if ( !VirtualQuery( (const void *)regs.Rsp, &info, sizeof( info ) ) || info.State != MEM_COMMIT || ( info.Protect & ( PAGE_NOACCESS | PAGE_GUARD ) ) ) {
            break;
        }
        if ( known ) {
            RtlVirtualUnwind( UNW_FLAG_NHANDLER, base, regs.Rip, (RUNTIME_FUNCTION *)known, &regs, &data, &frame, NULL );
        } else if ( count == 0 || !InProgram( (const void *)regs.Rip ) ) {      // it has no frame, or it is a jump to where no code is: the caller is on top
            regs.Rip = *(ULONG64 *)regs.Rsp;
            regs.Rsp += 8;
        } else {
            break;
        }
        if ( !regs.Rip ) {
            break;
        }
    }
    fflush( stderr );
}

void w2c_env_Host_PrintCalls( struct w2c_env *unused )
{
    Crash_PrintCalls();
}

/* ===== Faults ===== */

static void Stop( const EXCEPTION_POINTERS *fault )
{
    const EXCEPTION_RECORD  *record = fault->ExceptionRecord;
    int                     number = Windows_FaultNumber( record->ExceptionCode );
    u32                     address;

    faulted = fault->ContextRecord;
    if ( !number ) {
        Crash_Stop( "exception 0x%08lX", record->ExceptionCode );
    }
    if ( record->ExceptionCode == EXCEPTION_STACK_OVERFLOW ) {
        Crash_Stop( "the stack is full" );
    }
    if ( number == SIGSEGV && Block_Has( (void *)record->ExceptionInformation[1], &address ) ) {
        Crash_Stop( "%s at address 0x%08X", Windows_FaultName( number ), address );
    }
    Crash_Stop( "%s", Windows_FaultName( number ) );
}

// Windows calls it for every fault in the program, first of all handlers. Those inside its own libraries and the drivers are often expected there and settled by
// them, so they go on to their own handlers.
static LONG CALLBACK OnFault( EXCEPTION_POINTERS *fault )
{
    if ( Windows_FaultNumber( fault->ExceptionRecord->ExceptionCode )
         && ( InProgram( (const void *)fault->ContextRecord->Rip ) || !fault->ContextRecord->Rip ) ) {
        Stop( fault );
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

// One that nobody has settled.
static LONG WINAPI OnLostFault( EXCEPTION_POINTERS *fault )
{
    Stop( fault );
    return EXCEPTION_CONTINUE_SEARCH;
}

void Crash_InitThread( void )
{
    ULONG left = STACK_LEFT;

    SetThreadStackGuarantee( &left );
}

void Crash_Init( void )
{
    Crash_InitThread();
    AddVectoredExceptionHandler( 1, OnFault );
    SetUnhandledExceptionFilter( OnLostFault );
    SetErrorMode( SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX );
}

/* ===== Told to end: port/wasm/inside/crash.c ===== */

static HANDLE toldToEnd;

// Ctrl+C or the end of the terminal the program was started from; Windows calls it on a thread of its own, and ends the program when that comes back. The window has its
// own ways (SDL_QUIT), also for the end of the session.
static BOOL WINAPI OnConsole( DWORD what )
{
    SetEvent( toldToEnd );
    Sleep( INFINITE );
    return TRUE;
}

void w2c_env_Host_HoldSignals( struct w2c_env *unused )
{
    toldToEnd = CreateEventW( NULL, TRUE, FALSE, NULL );
    SetConsoleCtrlHandler( OnConsole, TRUE );
}

void w2c_env_Host_WaitForSignal( struct w2c_env *unused, u32 name, u32 size )
{
    WaitForSingleObject( toldToEnd, INFINITE );
    snprintf( At( name ), size, "by the terminal" );
}
