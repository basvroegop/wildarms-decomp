// unistd.h -- for the outside on Windows: what the 32-bit program has (port/sys/windows/posix.c), and what only threads.c asks for (start.c)
#ifndef PORT_WASM_UNISTD_H
#define PORT_WASM_UNISTD_H

#include "../../../sys/windows/include/unistd.h"

#define _SC_NPROCESSORS_ONLN    0

int     pause( void );
long    sysconf( int what );

#endif
