// outside.h -- what the parts of the outside of the 64-bit program give each other (port/README.md, "64 bits")
//
// The game, the libraries and port/sys/ are inside: C that wasm2c has made of wasm. It sees 4 GB of memory, from address 0 on, and that is our
// block; it calls the functions w2c_env_* and w2c_wasi_* for what only an operating system can do, and those are here. An address of the
// inside is a u32, and becomes a pointer with At. Nothing out here knows a structure of the inside: all that passes are numbers, texts and bytes.
#ifndef PORT_OUTSIDE_H
#define PORT_OUTSIDE_H

#include "game.h"

/* ===== The block (block.c) ===== */

extern uint8_t  *block;

#define At( address )           ( (void *)( block + (u32)( address ) ) )
#define Word( address )         ( *(u32 *)At( address ) )
#define DoubleWord( address )   ( *(u64 *)At( address ) )

void Block_Make( void );
int  Block_Has( const void *p, u32 *address );          // whether it lies in the block, and where

/* ===== One for each thread ===== */

// What the inside gets as "env": the memory and the functions, the same for all. The rest of an instance, such as the place of the stack, each has of its own.
struct w2c_env {
    wasm_rt_memory_t        memory;
    wasm_rt_funcref_table_t table;
};

extern struct w2c_env           env;
extern _Thread_local w2c_game   *running;               // the instance of this thread

/* ===== crash.c ===== */

void Crash_Init( void );
void Crash_InitThread( void );
void Crash_PrintCalls( void );
void Crash_Stop( const char *format, ... ) __attribute__(( noreturn, format( printf, 1, 2 ) ));

/* ===== main.c ===== */

extern int  argCount;
extern char **args;

#endif
