// inflate.h -- unpacks what a .zip has packed: "deflate", RFC 1951 (inflate.c)
#ifndef SYS_INFLATE_H
#define SYS_INFLATE_H

typedef struct inflate_s inflate_t;

// More of the packed bytes: how many, 0 at their end.
typedef int (*inflateMore_t)( void *from, unsigned char *to, int size );

inflate_t *Inflate_Open( inflateMore_t more, void *from );      // NULL: no memory
int  Inflate_Read( inflate_t *of, unsigned char *to, int size );        // the next ones: how many, less than asked for only at the end; -1: it is damaged
void Inflate_Close( inflate_t *of );

#endif
