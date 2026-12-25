// memory.c -- for the 64-bit program: the console's memory is there from the beginning (port/wasm/outside/block.c)
#include "port.h"

void Mem_Map( void )
{
    // what a read through NULL finds, for the console's memory begins at 0 as well: the BIOS's way to its interrupt handler at 0xC80
    ( (unsigned *)RAM_BASE )[0] = 1;
    ( (unsigned *)RAM_BASE )[1] = 0x275A0000 | 0xC80;           // addiu $k0, $k0, 0xC80
    ( (unsigned *)RAM_BASE )[2] = 0x03400008;                   // jr $k0
}

int Mem_IsRam( const void *p, unsigned size )
{
    unsigned addr = (unsigned)p;

    return addr >= RAM_BASE && size <= RAM_SIZE && addr - RAM_BASE <= RAM_SIZE - size;
}
