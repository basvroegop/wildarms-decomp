// map_100.h -- what cdstg100's map unit defines (src/cdstg100/map_100.c; invented names, R7)

#ifndef CDSTG100_MAP_100_H
#define CDSTG100_MAP_100_H

#include "cdstg/cdstg.h"

void Map_StartLayerBackdrop( s32 n );
void Map_StepLayerBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartFloaters( s32 n );
void Map_StepFloaters( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapPlace_t           floaterPlaces[6]; // the places of Map_StartFloaters' records
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number
extern DR_MODE              layerBackdropModes[2]; // per buffer: the draw mode of the sprites
extern SPRT                 layerBackdrops[2][4]; // per buffer: four sprites
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations

#endif /* CDSTG100_MAP_100_H */
