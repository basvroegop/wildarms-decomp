// seen.h -- what the player has seen of each map, and which monsters they have analyzed (seen.c)
#ifndef SEEN_H
#define SEEN_H

#include "mapdraw.h"

#define SEEN_STARTS     32

typedef struct {
    unsigned char   *tiles;                 // a bit for each tile, cols to a row; NULL: the party has not been there
    int             cols, rows;
    int             startCount;
    mapStart_t      starts[SEEN_STARTS];    // see NoteStart in minimap.c
} seenMap_t;

seenMap_t *Seen_Map( int map, int cols, int rows );     // begins one; NULL when there cannot be one of that size
int Seen_HasBeenOn( int map );                          // whether the party has
int Seen_HasSeen( int map, int col, int row );          // a tile of it
void Seen_Forget( void );                               // all of it: a new game
void Seen_NoteAnalyzed( int kind );                     // the spell Analyze has told the HP of this kind of monster
int Seen_HasAnalyzed( int kind );
unsigned Seen_Keep( unsigned char **data );             // as bytes, for a save state; the caller frees them
void Seen_TakeUp( const unsigned char *data, unsigned size );

#endif
