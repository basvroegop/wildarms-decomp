// disc.h -- the directory of the disc, with and without mods (disc.c)
#ifndef SYS_DISC_H
#define SYS_DISC_H

#include "discimage.h"
#include "layer.h"

#define MAX_FILES           128

typedef struct {
    char        name[64];                       // "\\DIR\\NAME.EXT;1"
    int         sector, size;
    unsigned    record;                         // its entry in the directory: a place in the raw image
} discFile_t;

typedef struct {
    discFile_t  files[MAX_FILES];
    int         count;
} discList_t;

const discList_t *Disc_Original( void );        // without mods
int  Disc_ReadPart( const char *file, int offset, void *to, int size );          // a file by its name in the list, through the mods that are on; 0: it has not so much
int  Disc_List( const layer_t *through, unsigned sectors, discList_t *to );     // 0: the directory makes no sense. sectors: the disc's, with added ones
void Disc_SetLayer( const layer_t *through, unsigned sectors );                 // from now on everything is read through it; NULL: the disc as it is
unsigned Disc_LayoutSum( const discList_t *of );                                // of where every file is; NULL: of the ones in force

#endif
