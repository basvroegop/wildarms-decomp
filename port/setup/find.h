// find.h -- looks for the player's disc image by itself, in a thread of its own
#ifndef SETUP_FIND_H
#define SETUP_FIND_H

#include "desktop.h"

typedef struct {
    int     runs;                               // it is still looking
    int     looked;                             // folders so far
    int     left;                               // it has left places out for which the system would ask the player (Desktop_Asks)
    char    disc[PATH_MOST];                    // what it has found; empty: nothing
} found_t;

// Near Setup itself ("download") and in an older game's folder ("game") first, then in the player's folders and on drives. mayAsk: also where the system asks the
// player first, who should know then what for. It may be started again when it has ended.
void    Find_Start( const char *download, const char *game, int mayAsk );
void    Find_Look( found_t *to );

void    Find_Join( char *to, const char *folder, const char *name );    // folder/name; to: PATH_MOST

#endif
