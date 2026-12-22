// map_087_court_seim.h -- what cdstg087's map unit defines (src/cdstg087/map_087_court_seim.c;
// invented names, R7)

#ifndef CDSTG087_MAP_087_COURT_SEIM_H
#define CDSTG087_MAP_087_COURT_SEIM_H

#include "cdstg/cdstg.h"

s32  Map_FindActor( s32 kind );
void Map_StartTiledBackdrop( s32 n );
void Map_StepTiledBackdrop( progRec_t *rec, mapOts_t *arg, s32 buf );
void Map_StartActorGlide( s32 n );
void Map_StepActorGlide( progRec_t *rec );
int  main( int argc, char **argv );

// this unit's .data
extern mapHandler_t         mapHandlers[2]; // the program's effects, by number

// this unit's .data (still asm)
extern progRec_t            mapRecs[32];    // the effects that run

// this unit's data past the program image (its bss; the modules do not model it yet)
extern DR_MODE              tiledBackdropModes[2]; // per buffer: the draw mode of tiledBackdrops
extern SPRT                 tiledBackdrops[2][4]; // per buffer: four sprites

#endif /* CDSTG087_MAP_087_COURT_SEIM_H */
