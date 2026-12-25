// setjmp.h -- back to an earlier place in the program: port/sys/context.S (in the 64-bit program port/wasm/inside/)
#ifndef PORT_SETJMP_H
#define PORT_SETJMP_H

typedef int jmp_buf[12];            // the registers that a function keeps for its caller, on the console

int     setjmp( jmp_buf env );
void    longjmp( jmp_buf env, int value );

#endif
