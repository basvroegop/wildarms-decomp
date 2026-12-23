// memory.c -- the console's memory, at the console's addresses
//
// The game loads its files at fixed places and its data keeps the addresses the matching build gives it
// (port/README.md), so the 2 MB of RAM and the scratchpad have to be exactly where they were.
#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <sys/mman.h>
#include "port.h"

static void MapAt( unsigned base, unsigned size, int prot )
{
    void *at = mmap( (void *)base, size, prot, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0 );

    if ( at != (void *)base ) {
        Port_Stop( "cannot map %u KB at 0x%08X: %s", size / 1024, base, at == MAP_FAILED ? strerror( errno ) : "taken" );
    }
}

void Mem_Map( void )
{
    // executable: the jumps to the native functions are in the loaded files (modules.c)
    MapAt( RAM_BASE, RAM_SIZE, PROT_READ | PROT_WRITE | PROT_EXEC );
    MapAt( SCRATCH_BASE, 0x1000, PROT_READ | PROT_WRITE );
}

int Mem_IsRam( const void *p, unsigned size )
{
    unsigned addr = (unsigned)p;

    return addr >= RAM_BASE && size <= RAM_SIZE && addr - RAM_BASE <= RAM_SIZE - size;
}
