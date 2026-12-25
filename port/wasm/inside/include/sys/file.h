// file.h -- for the 64-bit program (port/wasm/outside/files.c)
#ifndef PORT_WASM_FILE_H
#define PORT_WASM_FILE_H

#define LOCK_EX         2

int flock( int file, int kind ) __attribute__(( import_module( "env" ), import_name( "Host_Lock" ) ));

#endif
