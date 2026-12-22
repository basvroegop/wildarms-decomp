// map_074.h -- what cdstg074's map unit defines (src/cdstg074/map_074.c; invented names, R7)

#ifndef CDSTG074_MAP_074_H
#define CDSTG074_MAP_074_H

#include "cdstg/cdstg.h"

void Map_StartScrollBackdrop( s32 n );
void Map_StepScrollBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartFloaters( s32 n );
void Map_StepFloaters( progRec_t *rec );
void Map_StartLayerBackdrop( s32 n );
void Map_StepLayerBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
int  main( int argc, char **argv );

// this unit's .data
extern mapPlace_t           floaterPlaces[6]; // the places of Map_StartFloaters' records
extern mapHandler_t         mapHandlers[3]; // the program's effects, by number
extern DR_MODE              layerBackdropModes[2]; // per buffer: the draw mode of the sprites
extern SPRT                 layerBackdrops[2][4]; // per buffer: four sprites
extern progRec_t            mapRecs[32];    // the effects that run
extern fldAnim_t            mapRecAnims[32]; // the records' animations
extern DR_MODE              scrollBackdropModes[2]; // per buffer: the draw mode of scrollBackdrops
extern SPRT                 scrollBackdrops[2]; // per buffer: a sprite

#endif /* CDSTG074_MAP_074_H */
