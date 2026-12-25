// pack.h -- making bytes fewer and bringing them back (pack.c)
#ifndef SYS_PACK_H
#define SYS_PACK_H

unsigned Pack_Most( unsigned size );            // so many it can become at worst
unsigned Pack( const unsigned char *from, unsigned size, unsigned char *to );       // how many it is now
int Pack_Undo( const unsigned char *from, unsigned packed, unsigned char *to, unsigned size );    // 0: these are not packed bytes of that size

#endif
