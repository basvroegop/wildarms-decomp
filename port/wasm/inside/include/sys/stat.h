// stat.h -- for the 64-bit program: the system's, and what WASI's lacks. A file's st_mode does not say there who may read it.
#include_next <sys/stat.h>
#ifndef PORT_WASM_STAT_H
#define PORT_WASM_STAT_H

int Host_SetMode( int file, int mode ) __attribute__(( import_module( "env" ), import_name( "Host_SetMode" ) ));        // 0: as any new file

#define fchmod          Host_SetMode

#endif
