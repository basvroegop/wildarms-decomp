// map_024_forest_mound.h -- what cdstg024's map unit defines (src/cdstg024/map_024_forest_mound.c;
// invented names, R7)

#ifndef CDSTG024_MAP_024_FOREST_MOUND_H
#define CDSTG024_MAP_024_FOREST_MOUND_H

#include "cdstg/cdstg.h"

void Map_StartTintSway( s32 n );
void Map_StepTintSway( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

#endif /* CDSTG024_MAP_024_FOREST_MOUND_H */
