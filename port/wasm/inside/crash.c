// crash.c -- for the 64-bit program: a fault of the processor comes to the outside (port/wasm/outside/crash.c), which knows the calls
#include <stdio.h>
#include "host.h"
#include "port.h"

void Crash_PrintPlace( unsigned addr )
{
    const char *name = Module_FunctionAt( addr );

    fprintf( stderr, "    0x%08X  %s\n", addr, name ? name : "" );
}

void Crash_PrintCalls( void )
{
    fflush( stderr );
    Host_PrintCalls();
}

void Crash_InitThread( void )
{
}

void Crash_EndOnSignal( void )
{
}

void Crash_Init( void )
{
}
