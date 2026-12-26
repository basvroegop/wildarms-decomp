// modimage.h -- the disc images of other games that mods take music from (modimage.c)
#ifndef SYS_MODIMAGE_H
#define SYS_MODIMAGE_H

#include "othermusic.h"

int  ModImage_IsIn( const char *path );         // whether a zip has the image of a disc in it
// The image that starts this file, "SCUS_944.84": in the mod, or in the folder of the mods. 0: there is none. to: PATH_MAX
int  ModImage_Find( const char *boot, const char *mod, char *to );
unsigned ModImage_Sum( const char *path );      // of the image: another number for another one

typedef struct { const char *file; int isRaw; } imageNeed_t;       // a file of the disc, or its raw sectors (OTHER_XA)

// Opens it for the maker of the music. What is packed is not: the files that are needed are written to the folder "cache" first, which takes one way through all of
// the image, and are read from there. percent: how far that is, for the page. stop: gives up when it is not 0 any more. NULL, and why.
otherDisc_t *ModImage_Open( const char *path, const char *cache, const imageNeed_t *needs, int count, volatile int *percent, const volatile int *stop,
                            char *why, int size );
void ModImage_Close( otherDisc_t *disc );

#endif
