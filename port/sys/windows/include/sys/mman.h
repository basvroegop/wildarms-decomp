// mman.h -- for Windows: memory at a place the caller chooses (windows/posix.c)
#ifndef PORT_WINDOWS_MMAN_H
#define PORT_WINDOWS_MMAN_H

#include <stddef.h>

#define PROT_READ       1
#define PROT_WRITE      2
#define PROT_EXEC       4
#define MAP_PRIVATE     0
#define MAP_ANONYMOUS   0
#define MAP_FIXED_NOREPLACE 0
#define MAP_FAILED      ( (void *)-1 )

void *mmap( void *at, size_t size, int prot, int flags, int file, long offset );
int  mprotect( void *at, size_t size, int prot );

#endif
