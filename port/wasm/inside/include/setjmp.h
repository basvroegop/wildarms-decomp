// setjmp.h -- for the 64-bit program: the machine's own (port/wasm/outside/jumps.h)
#ifndef PORT_WASM_SETJMP_H
#define PORT_WASM_SETJMP_H

typedef int jmp_buf[4];                 // only its address counts

int  Host_SetJump( jmp_buf env ) __attribute__(( returns_twice, import_module( "env" ), import_name( "Host_SetJump" ) ));
void Host_LongJump( jmp_buf env, int value ) __attribute__(( noreturn, import_module( "env" ), import_name( "Host_LongJump" ) ));

#define setjmp          Host_SetJump
#define longjmp         Host_LongJump

#endif
