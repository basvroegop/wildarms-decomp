// time.h -- WASI's, and the clock that counts what this thread has worked: the outside has it, but WASI's C library gives it no name
#ifndef PORT_WASM_TIME_H
#define PORT_WASM_TIME_H

#include_next <time.h>

#ifndef CLOCK_THREAD_CPUTIME_ID
extern const struct __clockid _CLOCK_THREAD_CPUTIME_ID;        // port/wasm/inside/posix.c
#define CLOCK_THREAD_CPUTIME_ID     ( &_CLOCK_THREAD_CPUTIME_ID )
#endif

#endif
