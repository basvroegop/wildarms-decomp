// stack.c -- for the 64-bit program: a function that runs on another stack, as port/sys/context.S does it for the 32-bit ones
//
// What is on wasm's stack are only the variables that have an address. The calls themselves are on the machine's stack, and stay there.
#include "port.h"

__asm__( ".globaltype __stack_pointer, i32" );

void Port_CallOnStack( void (*function)( void ), void *top )
{
    void *before;

    __asm__ volatile( "global.get __stack_pointer\n\tlocal.set %0" : "=r"( before ) );
    __asm__ volatile( "local.get %0\n\tglobal.set __stack_pointer" : : "r"( top ) : "memory" );
    function();
    __asm__ volatile( "local.get %0\n\tglobal.set __stack_pointer" : : "r"( before ) : "memory" );
}
