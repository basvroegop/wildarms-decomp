// map_001_elw_world.h -- what cdstg001's map unit defines (src/cdstg001/map_001_elw_world.c;
// invented names, R7)

#ifndef CDSTG001_MAP_001_ELW_WORLD_H
#define CDSTG001_MAP_001_ELW_WORLD_H

#include "cdstg/cdstg.h"

void Map_StartTileGrid( s32 n );
void Map_StepTileGrid( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[1]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern POLY_FT4             gridQuads[2][30];   // per buffer: the 5 x 6 grid's quads
extern SVECTOR              gridPoints[30];     // the grid's points
extern DR_TWIN              gridWindows[2][2];  // per buffer: the tile's and the page's texture
                                                // window

#endif /* CDSTG001_MAP_001_ELW_WORLD_H */
