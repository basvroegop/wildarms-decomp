// discimage.h -- the player's disc image as it is, whatever mods are on (disc.c)
#ifndef SYS_DISCIMAGE_H
#define SYS_DISCIMAGE_H

unsigned Disc_ImageSize( void );                                    // bytes, 2352 for each sector
int  Disc_ReadImage( unsigned at, void *to, unsigned size );        // from any thread; behind its end are zeros. 0 when it cannot be read

#endif
