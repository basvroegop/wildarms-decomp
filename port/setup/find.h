// find.h -- looks for the player's disc image by itself, in a thread of its own
#ifndef SETUP_FIND_H
#define SETUP_FIND_H

#include "desktop.h"

typedef struct {
    int     runs;                               // it is still looking
    int     looked;                             // folders so far
    char    disc[PATH_MOST];                    // what it has found; empty: nothing
} found_t;

// Near Setup itself ("download") and in an older game's folder ("game") first, then in the player's folders and on drives.
void    Find_Start( const char *download, const char *game );
void    Find_Look( found_t *to );

void    Find_Join( char *to, const char *folder, const char *name );    // folder/name; to: PATH_MOST

#endif
