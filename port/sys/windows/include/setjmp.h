// setjmp.h -- for Windows: the port's own (context.S). Windows' longjmp goes through the exception handlers of the stack
// it leaves, and those of the game's stack are none it knows. In the 64-bit program there is no such stack, so there it is Windows' own.
#ifndef __i386__
#include_next <setjmp.h>
#elif !defined( PORT_WINDOWS_SETJMP_H )
#define PORT_WINDOWS_SETJMP_H

typedef unsigned jmp_buf[8];

int  psx_setjmp( jmp_buf env ) __attribute__(( returns_twice ));
void psx_longjmp( jmp_buf env, int value ) __attribute__(( noreturn ));

#define setjmp          psx_setjmp
#define longjmp         psx_longjmp

#endif
