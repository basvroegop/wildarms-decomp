// stdlib.h -- what else the C library has
#ifndef PORT_STDLIB_H
#define PORT_STDLIB_H

#include <abs.h>
#include <rand.h>

void    *realloc( void *block, unsigned long size );            // the machine's own, for port/psyq/

#endif
