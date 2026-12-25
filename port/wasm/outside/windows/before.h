// before.h -- comes before every file of the 64-bit program for Windows (port/wasm/host.mk): what its C library calls otherwise, or lacks
#ifndef PORT_WASM_BEFORE_H
#define PORT_WASM_BEFORE_H

#include <setjmp.h>

#define SETJMP( jump )          setjmp( jump )
#define LONGJMP( jump, value )  longjmp( jump, value )

#define _SC_NPROCESSORS_ONLN    0

int     pause( void );                          // windows.c
long    sysconf( int what );

#endif
