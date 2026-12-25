// faults.c -- for Windows: what a fault of the processor is called, and in which library it was. Of the 32-bit program (crash.c) and the outside of
// the 64-bit one (port/wasm/outside/windows/crash.c) alike
#include <windows.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include "host.h"

int Windows_FaultNumber( unsigned code )
{
    switch ( code ) {
    case EXCEPTION_ACCESS_VIOLATION:
    case EXCEPTION_IN_PAGE_ERROR:
    case EXCEPTION_STACK_OVERFLOW:
        return SIGSEGV;
    case EXCEPTION_ILLEGAL_INSTRUCTION:
    case EXCEPTION_PRIV_INSTRUCTION:
        return SIGILL;
    case EXCEPTION_INT_DIVIDE_BY_ZERO:
    case EXCEPTION_INT_OVERFLOW:
        return SIGFPE;
    case EXCEPTION_BREAKPOINT:
    case EXCEPTION_SINGLE_STEP:
        return SIGTRAP;
    }
    return 0;
}

const char *Windows_FaultName( int number )
{
    return number == SIGSEGV ? "Segmentation fault" : number == SIGILL ? "Illegal instruction"
           : number == SIGFPE ? "Division by zero" : "Breakpoint";
}

int Windows_ModuleOf( const void *address, char *name, int size, unsigned long long *from )
{
    HMODULE     module;
    char        path[MAX_PATH * 3];
    const char  *file;

    if ( !GetModuleHandleExA( GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, address, &module ) ) {
        return 0;
    }
    GetModuleFileNameA( module, path, sizeof( path ) );
    file = strrchr( path, '\\' );
    snprintf( name, size, "%s", file ? file + 1 : path );
    *from = (UINT_PTR)module;
    return 1;
}
