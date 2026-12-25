// calls.h -- calls through pointers, and setjmp, from the inside of the 64-bit program
#ifndef PORT_CALLS_H
#define PORT_CALLS_H

#include <setjmp.h>
#include "game.h"

#define TYPE_SIZE       32              // wasm2c writes a function's type as so many bytes

wasm_rt_function_ptr_t Calls_Follow( wasm_rt_func_type_t type, u32 pointer );
void Calls_Init( void );

// The function for a pointer of the inside, called as "type" says. Mostly the pointer is a number in wasm's table and the types agree.
static inline wasm_rt_function_ptr_t Calls_Function( const wasm_rt_funcref_table_t *table, wasm_rt_func_type_t type, u32 pointer )
{
    if ( pointer < table->size && table->data[pointer].func && !memcmp( table->data[pointer].func_type, type, TYPE_SIZE ) ) {
        return table->data[pointer].func;
    }
    return Calls_Follow( type, pointer );
}

/* ===== jumps.c ===== */

#ifndef SETJMP                          // windows/before.h
#define SETJMP( jump )          _setjmp( jump )
#define LONGJMP( jump, value )  _longjmp( jump, value )
#endif

jmp_buf *Jumps_At( w2c_game *instance, u32 address );
int     Jumps_Value( void );

#endif
