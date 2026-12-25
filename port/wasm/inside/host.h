// host.h -- what the inside of the 64-bit program asks of its outside, beside what WASI has (files, clocks, threads)
//
// Inside is everything that is compiled for wasm32: the whole port. Outside (port/wasm/outside/) is what an operating system does. A pointer is a number
// of 32 bits here; there it gets the place of the block added.
#ifndef PORT_WASM_HOST_H
#define PORT_WASM_HOST_H

#define HOST( name )    __attribute__(( import_module( "env" ), import_name( #name ) )) name

int  HOST( Host_Folder )( char *to, int size );                         // the folder the program was started in; its length, 0: none
int  HOST( Host_RealPath )( const char *path, char *to, int size );     // where links lead; 0: errno's number is not 0
int  HOST( Host_Wait )( volatile int *word, int value, long long nanoseconds );     // as wasm's memory.atomic.wait32 and .notify
int  HOST( Host_Wake )( volatile int *word, int count );
void HOST( Host_PrintCalls )( void );                                   // to stderr: the functions that are running, the last first
void HOST( Host_Say )( const char *text, int goesOn );                  // in a box; goesOn: a warning, no end

#endif
