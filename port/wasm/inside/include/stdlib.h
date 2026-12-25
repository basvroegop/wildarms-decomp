// stdlib.h -- for the 64-bit program: the system's, and what WASI's lacks
#include_next <stdlib.h>
#ifndef PORT_WASM_STDLIB_H
#define PORT_WASM_STDLIB_H

char *realpath( const char *path, char *to );       // port/wasm/inside/posix.c

#endif
