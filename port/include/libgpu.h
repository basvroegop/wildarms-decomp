// libgpu.h -- the SDK's own, and one thing more: every address that goes into a primitive's tag is looked at
//
// A tag has 24 bits for the address of the next primitive (port/README.md, 3). One of our own that lies above 16 MB would lose the
// others without a word, and the program would stop much later, while it draws, with an address that says nothing. All of the
// SDK's macros write the address with setaddr, and so do AddPrim and AddPrims.
#ifndef PORT_LIBGPU_H
#define PORT_LIBGPU_H

#include_next <libgpu.h>

void Port_BadTag( const void *address );        // port/sys/program.c: stops the program and says which address it was

// Good are what lies below 16 MB, the console's memory, which is known by its low bits, and the end of a list.
static __inline__ __attribute__(( always_inline )) u_long Port_TagAddress( u_long address )
{
    if ( address >= 0x1000000 && address - 0x80000000 >= 0x200000 && address != 0xFFFFFFFF ) {
        Port_BadTag( (const void *)address );
    }
    return address;
}

#undef setaddr
#define setaddr( p, _addr )     ( ( (P_TAG *)( p ) )->addr = Port_TagAddress( (u_long)( _addr ) ) )

#endif
